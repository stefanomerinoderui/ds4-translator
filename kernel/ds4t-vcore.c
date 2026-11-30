// SPDX-License-Identifier: GPL-2.0-only
/*
 * The core of the virtual controller (the "kernel" and "kernel-usb" emulation
 * backends), whatever frontend shows it to the host (ds4t-vcore.h).
 *
 * The claimed pad's input reports are translated here (ds4t-translate.c) and
 * handed to the frontend; what the host sends back (rumble, LED) is relayed to
 * the pad, and feature reports are answered from the tables below, with the
 * pad's own IMU calibration when there is one, or from a cache of what a USB
 * pad answers itself. An emulated Xbox pad (360, One S, Series X|S) has no
 * feature reports and no light bar: only its input and rumble go through
 * here, and for the GIP pads the Guide button as a packet of its own.
 */

#include <linux/delay.h>
#include <linux/hid.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/rcupdate.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/workqueue.h>

#include "ds4t-internal.h"
#include "ds4t-translate.h"
#include "ds4t-vcore.h"

/*
 * Over Bluetooth the pad's own link cannot take output at input-report rate:
 * bluetoothd drops the whole HID session when its socket fills up. So output
 * is sent at most once per interval there, always the newest state.
 */
#define BT_OUTPUT_INTERVAL	msecs_to_jiffies(25)

static struct ds4t_virtual __rcu *ds4t_virt;
static DEFINE_MUTEX(ds4t_virt_mutex);	/* create/destroy */

/* ---------------------------------------------------------------- features */

/*
 * Fills buf with a feature report the core builds; returns its size, -ENOENT
 * for a DS4 one left to the pad (ds4t_virt_cached_feature()), or -EPIPE for
 * one a DualSense or an Xbox pad does not have. len is the room.
 */
static int ds4t_virt_feature(struct ds4t_virtual *v, u8 reportnum, u8 *buf,
			     size_t len)
{
	const bool dualsense = v->type == DS4T_VIRTUAL_DUALSENSE;
	u8 cal[DS4T_CALIBRATION_SIZE];
	bool have_cal = false;
	u8 report[DS4T_FEATURE_MAX];
	struct ds4t_pad *pad;
	unsigned long flags;
	size_t size;

	if (ds4t_virtual_type_is_xbox(v->type))
		return -EPIPE;	/* an Xbox pad has no feature reports */

	if (!dualsense && (reportnum == 0x02 || reportnum == 0x25)) {
		spin_lock_irqsave(&v->lock, flags);
		pad = v->src;
		if (pad && pad->calib_len)
			have_cal = !ds4t_calibration_to_usb_layout(pad->calib,
								   pad->calib_len,
								   cal);
		spin_unlock_irqrestore(&v->lock, flags);
	}

	size = ds4t_build_feature(dualsense, reportnum, v->mac_le,
				  have_cal ? cal : NULL, report);
	if (!size)
		return dualsense ? -EPIPE : -ENOENT;

	size = min(size, len);
	memcpy(buf, report, size);
	return size;
}

/* Feature 0x81: the pad's MAC (USB only), replaced like the one in 0x12. */
#define DS4_FEATURE_MAC		0x81

/*
 * The feature reports a real USB DualShock 4 declares beyond those the core
 * builds itself. Sony's own pad library (Unreal's WinDualShock, for one) reads
 * more of them than hid-playstation does, and takes a pad that fails them for
 * something else, so the emulated DS4 answers them with what the followed pad
 * does. Only a pad on USB has them in the layout a USB DS4 is asked for.
 */
static const u8 ds4_forwarded_features[] = {
	0x04, 0x08, 0x11, 0x13, 0x14, 0x15, 0x80, 0x81, 0x82, 0x83, 0x84,
	0x85, 0x86, 0x87, 0x88, 0x89, 0x90, 0x91, 0x92, 0x93, 0xa0, 0xa1,
	0xa2, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad,
	0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xf0, 0xf1, 0xf2,
};

static_assert(ARRAY_SIZE(ds4_forwarded_features) <= DS4T_FCACHE_MAX);

/* The followed pad with a reference taken, or NULL. */
static struct ds4t_pad *ds4t_virt_get_src(struct ds4t_virtual *v)
{
	struct ds4t_pad *pad;
	unsigned long flags;

	spin_lock_irqsave(&v->lock, flags);
	pad = v->src;
	if (pad)
		ds4t_pad_get(pad);
	spin_unlock_irqrestore(&v->lock, flags);
	return pad;
}

/* Sleeps. Reads one feature report from pad; its size or a negative errno. */
static int ds4t_virt_read_pad_feature(struct ds4t_virtual *v,
				      struct ds4t_pad *pad, u8 reportnum,
				      u8 *buf, size_t len)
{
	int ret;

	might_sleep();
	down_read(&pad->exist_lock);
	if (!pad->exist || pad->hdev->bus != BUS_USB)
		ret = -EPIPE;
	else
		ret = hid_hw_raw_request(pad->hdev, reportnum, buf, len,
					 HID_FEATURE_REPORT, HID_REQ_GET_REPORT);
	up_read(&pad->exist_lock);

	if (ret > 0 && reportnum == DS4_FEATURE_MAC)
		memcpy(buf + 1, v->mac_le,
		       min_t(size_t, sizeof(v->mac_le), ret - 1));
	return ret;
}

/*
 * Fills the cache from the followed pad. Runs on the system workqueue, so a
 * frontend answering a request in interrupt context never has to wait for the
 * pad; a pad that changed meanwhile gets a fresh run of its own.
 */
static void ds4t_virt_fcache_workfn(struct work_struct *work)
{
	struct ds4t_virtual *v = container_of(work, struct ds4t_virtual,
					      fcache_work);
	struct ds4t_fcache *cache, *old = NULL;
	struct ds4t_pad *pad;
	unsigned long flags;
	unsigned int i;
	int ret;

	pad = ds4t_virt_get_src(v);
	if (!pad)
		return;

	cache = kzalloc(sizeof(*cache), GFP_KERNEL);
	if (!cache)
		goto out;
	for (i = 0; i < ARRAY_SIZE(ds4_forwarded_features); i++) {
		u8 *data = cache->e[cache->count].data;

		data[0] = ds4_forwarded_features[i];
		ret = ds4t_virt_read_pad_feature(v, pad, data[0], data,
						 DS4T_FEATURE_MAX);
		if (ret <= 0)
			continue;
		cache->e[cache->count].id = data[0];
		cache->e[cache->count].len = ret;
		cache->count++;
	}

	spin_lock_irqsave(&v->lock, flags);
	if (v->src == pad) {
		old = v->fcache;
		v->fcache = cache;
		cache = NULL;
	}
	spin_unlock_irqrestore(&v->lock, flags);
	kfree(old);
	kfree(cache);
out:
	ds4t_pad_put(pad);
}

/*
 * The followed pad changed (v->lock held): the old cache is no longer its
 * answers. Returns the cache for the caller to free once the lock is dropped.
 */
static struct ds4t_fcache *ds4t_virt_fcache_reset(struct ds4t_virtual *v)
{
	struct ds4t_fcache *old = v->fcache;

	lockdep_assert_held(&v->lock);
	v->fcache = NULL;
	if (v->type == DS4T_VIRTUAL_DS4 && v->src &&
	    v->src->hdev->bus == BUS_USB)
		schedule_work(&v->fcache_work);
	return old;
}

/* A forwarded report from the cache; its size, or -EPIPE when not there. */
static int ds4t_virt_cached_feature(struct ds4t_virtual *v, u8 reportnum,
				    u8 *buf, size_t len)
{
	const struct ds4t_fcache *cache;
	unsigned long flags;
	unsigned int i;
	int ret = -EPIPE;

	spin_lock_irqsave(&v->lock, flags);
	cache = v->fcache;
	for (i = 0; cache && i < cache->count; i++) {
		if (cache->e[i].id != reportnum)
			continue;
		ret = min_t(size_t, cache->e[i].len, len);
		memcpy(buf, cache->e[i].data, ret);
		break;
	}
	spin_unlock_irqrestore(&v->lock, flags);
	return ret;
}

int ds4t_vcore_get_feature(struct ds4t_virtual *v, u8 reportnum, u8 *buf,
			   size_t len)
{
	int ret = ds4t_virt_feature(v, reportnum, buf, len);

	if (ret != -ENOENT)
		return ret;
	return ds4t_virt_cached_feature(v, reportnum, buf, len);
}
EXPORT_SYMBOL_GPL(ds4t_vcore_get_feature);

int ds4t_vcore_get_feature_sync(struct ds4t_virtual *v, u8 reportnum, u8 *buf,
				size_t len)
{
	struct ds4t_pad *pad;
	int ret;

	might_sleep();
	ret = ds4t_vcore_get_feature(v, reportnum, buf, len);
	if (ret != -EPIPE || v->type != DS4T_VIRTUAL_DS4)
		return ret;

	/* Not read into the cache yet: ask the pad itself. */
	pad = ds4t_virt_get_src(v);
	if (!pad)
		return -EPIPE;
	ret = ds4t_virt_read_pad_feature(v, pad, reportnum, buf, len);
	ds4t_pad_put(pad);
	return ret;
}

/* ------------------------------------------------------------------ output */

/*
 * Updates the rumble and LED state from an output report the host's driver
 * (hid-playstation, or xpad) built. The LED colour hid-playstation pushes
 * right after probe is its own default (a player-slot colour), not something
 * a game asked for: skip_next_led drops that one. Returns whether anything
 * the pad shows changed.
 */
static bool ds4t_virt_parse_output(struct ds4t_virtual *v, const u8 *data,
				   size_t len)
{
	struct ds4t_output req = v->out;
	unsigned int found;

	if (v->type == DS4T_VIRTUAL_XBOX360)
		found = ds4t_parse_xbox360_output(data, len, &req);
	else if (ds4t_virtual_type_is_gip(v->type))
		found = ds4t_parse_gip_output(data, len, &req);
	else
		found = ds4t_parse_output(v->type == DS4T_VIRTUAL_DUALSENSE,
					  data, len, &req);
	return ds4t_merge_output(found, &req, &v->skip_next_led, &v->out);
}

static void ds4t_virt_output_workfn(struct work_struct *work)
{
	struct ds4t_virtual *v = container_of(to_delayed_work(work),
					      struct ds4t_virtual, output_work);
	struct ds4t_pad *pad;
	struct ds4t_output out;
	u8 buf[DS4T_PAD_OUTPUT_MAX];
	size_t len;

	spin_lock_irq(&v->lock);
	pad = v->src;
	if (pad)
		ds4t_pad_get(pad);
	out = v->out;
	v->last_sent = jiffies;
	spin_unlock_irq(&v->lock);
	if (!pad)
		return;

	down_read(&pad->exist_lock);
	if (pad->exist) {
		len = ds4t_build_pad_output(pad->hdev->bus == BUS_BLUETOOTH,
					    &out, buf);
		hid_hw_output_report(pad->hdev, buf, len);
	}
	up_read(&pad->exist_lock);
	ds4t_pad_put(pad);
}

/* Schedules the trip to the pad; v->lock held. */
static void ds4t_virt_queue_output(struct ds4t_virtual *v)
{
	unsigned long delay = 0;
	struct ds4t_pad *pad = v->src;

	lockdep_assert_held(&v->lock);
	if (pad && pad->hdev->bus == BUS_BLUETOOTH &&
	    time_before(jiffies, v->last_sent + BT_OUTPUT_INTERVAL))
		delay = v->last_sent + BT_OUTPUT_INTERVAL - jiffies;

	/* A pending run already sends the newest state. */
	if (!delayed_work_pending(&v->output_work))
		schedule_delayed_work(&v->output_work, delay);
}

void ds4t_vcore_output(struct ds4t_virtual *v, const u8 *data, size_t len)
{
	unsigned long flags;

	spin_lock_irqsave(&v->lock, flags);
	if (ds4t_virt_parse_output(v, data, len))
		ds4t_virt_queue_output(v);
	spin_unlock_irqrestore(&v->lock, flags);
}
EXPORT_SYMBOL_GPL(ds4t_vcore_output);

/* ------------------------------------------------------------------- input */

/*
 * GIP sends Guide in a packet of its own, only when it changes. It is an
 * event, not input: a press and release in quick succession must both reach
 * xpad, where a newer input report may replace one still waiting. Until the
 * host takes one (it may not have configured the device yet, or have fallen
 * behind) the change is tried again with the next input.
 */
static void ds4t_virt_gip_guide(struct ds4t_virtual *v, bool pressed)
{
	u8 packet[DS4T_GIP_GUIDE_SIZE];

	lockdep_assert_held(&v->input_lock);
	if (pressed == v->gip_guide)
		return;
	ds4t_build_gip_guide(pressed, v->gip_key_seq, packet);
	if (!v->ops->event(v, packet, sizeof(packet)))
		return;
	v->gip_key_seq++;
	v->gip_guide = pressed;
}

/* Translates and delivers one input; v->input_lock held, interrupts off. */
static void ds4t_virt_emit(struct ds4t_virtual *v, const struct ds4t_input *in)
{
	const bool real_battery = v->src;
	size_t len = DS4T_VIRT_REPORT_SIZE;

	lockdep_assert_held(&v->input_lock);
	switch (v->type) {
	case DS4T_VIRTUAL_DS4:
		ds4t_build_ds4(in, real_battery, v->inbuf);
		break;
	case DS4T_VIRTUAL_DUALSENSE:
		ds4t_build_dualsense(in, v->seq++, real_battery, v->inbuf);
		break;
	case DS4T_VIRTUAL_XBOX360:	/* no battery, no touchpad */
		ds4t_build_xbox360(in, v->inbuf);
		len = DS4T_XBOX360_REPORT_SIZE;
		break;
	default:	/* the GIP pads */
		ds4t_virt_gip_guide(v, ds4t_input_guide(in));
		len = ds4t_build_gip(in, v->type == DS4T_VIRTUAL_XBOXSERIES,
				     v->seq++, v->inbuf);
		break;
	}

	v->ops->input(v, v->inbuf, len);
}

void ds4t_virtual_input(struct ds4t_pad *pad, const u8 *data, int size)
{
	struct ds4t_virtual *v;
	struct ds4t_input in;
	unsigned long flags;

	rcu_read_lock();
	v = rcu_dereference(ds4t_virt);
	if (v && READ_ONCE(v->live) && READ_ONCE(v->src) == pad &&
	    !ds4t_parse_input(data, size, &in)) {
		spin_lock_irqsave(&v->input_lock, flags);
		/*
		 * Again under the lock: once ds4t_virt_follow() has moved on
		 * (and sent neutral input), nothing from this pad may follow.
		 */
		if (v->src == pad)
			ds4t_virt_emit(v, &in);
		spin_unlock_irqrestore(&v->input_lock, flags);
	}
	rcu_read_unlock();
}

/* Sticks centred, nothing pressed, no finger down. */
static void ds4t_virt_neutral(struct ds4t_input *in)
{
	memset(in, 0, sizeof(*in));
	in->common[0] = 128;
	in->common[1] = 128;
	in->common[2] = 128;
	in->common[3] = 128;
	in->common[4] = 0x08;	/* d-pad released */
}

/*
 * Follows pad instead (NULL: none; its reference moves to v) and returns the
 * pad followed before, whose reference the caller drops. With expect set,
 * only when that is the pad followed now (else NULL, nothing done). Without a new pad
 * the game sees neutral input: nothing is held down on a pad that is gone.
 * Straight from one pad to another (a Bluetooth/USB switch) it does not: the
 * next report comes from the new pad, with no neutral input in between for a
 * game to see as every button let go. input_lock is held throughout, so no
 * report from the old pad is delivered after the switch.
 */
static struct ds4t_pad *ds4t_virt_follow(struct ds4t_virtual *v,
					 struct ds4t_pad *pad,
					 const struct ds4t_pad *expect)
{
	struct ds4t_fcache *old_cache;
	struct ds4t_pad *old;
	struct ds4t_input in;

	spin_lock_irq(&v->input_lock);
	spin_lock(&v->lock);
	old = v->src;
	if ((expect && old != expect) || (!pad && !old)) {
		spin_unlock(&v->lock);
		spin_unlock_irq(&v->input_lock);
		return NULL;
	}
	WRITE_ONCE(v->src, pad);
	old_cache = old != pad ? ds4t_virt_fcache_reset(v) : NULL;
	spin_unlock(&v->lock);

	if (!pad && READ_ONCE(v->live)) {
		ds4t_virt_neutral(&in);
		ds4t_virt_emit(v, &in);
	}
	spin_unlock_irq(&v->input_lock);
	kfree(old_cache);
	return old;
}

void ds4t_virtual_pad_gone(struct ds4t_pad *pad)
{
	struct ds4t_virtual *v;
	struct ds4t_pad *old = NULL;

	/* Not under ds4t_virt_mutex: destroy may be waiting for this pad. */
	rcu_read_lock();
	v = rcu_dereference(ds4t_virt);
	if (v)
		old = ds4t_virt_follow(v, NULL, pad);
	rcu_read_unlock();

	if (old)
		ds4t_pad_put(old);
}

int ds4t_virtual_link(const char *hid_id)
{
	struct ds4t_virtual *v;
	struct ds4t_pad *pad = NULL, *old;
	int ret = 0;

	mutex_lock(&ds4t_virt_mutex);
	v = rcu_dereference_protected(ds4t_virt,
				      lockdep_is_held(&ds4t_virt_mutex));
	if (!v) {
		ret = -ENODEV;
		goto out;
	}
	if (hid_id[0]) {
		pad = ds4t_pad_find(hid_id);
		if (!pad) {
			ret = -ENODEV;
			goto out;
		}
	}

	old = ds4t_virt_follow(v, pad, NULL);
	if (old)
		ds4t_pad_put(old);
out:
	mutex_unlock(&ds4t_virt_mutex);
	return ret;
}

int ds4t_virtual_inject(const u8 *report, size_t len)
{
	struct ds4t_virtual *v;
	struct ds4t_input in;
	unsigned long flags;
	int ret = -ENODEV;

	if (ds4t_parse_input(report, len, &in))
		return -EINVAL;

	rcu_read_lock();
	v = rcu_dereference(ds4t_virt);
	if (v && READ_ONCE(v->live)) {
		spin_lock_irqsave(&v->input_lock, flags);
		ds4t_virt_emit(v, &in);
		spin_unlock_irqrestore(&v->input_lock, flags);
		ret = 0;
	}
	rcu_read_unlock();
	return ret;
}

/* ------------------------------------------------------ create and destroy */

/* "AA:BB:CC:DD:EE:FF" to its six bytes; false for anything else. */
static bool ds4t_parse_mac(const char *str, u8 mac[6])
{
	int n = 0;

	return sscanf(str, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx%n", &mac[0], &mac[1],
		      &mac[2], &mac[3], &mac[4], &mac[5], &n) == 6 &&
	       n == 17 && !str[n];
}

static struct ds4t_virtual *ds4t_virt_alloc(const struct ds4t_virtual_cfg *cfg)
{
	struct ds4t_virtual *v;
	u8 mac[6];
	int i;

	if (!ds4t_parse_mac(cfg->mac, mac))
		return ERR_PTR(-EINVAL);

	v = kzalloc(sizeof(*v), GFP_KERNEL);
	if (!v)
		return ERR_PTR(-ENOMEM);

	v->type = cfg->type;
	for (i = 0; i < 6; i++)
		v->mac_le[i] = mac[5 - i];
	v->out.blue = 255;
	v->skip_next_led = true;
	spin_lock_init(&v->input_lock);
	spin_lock_init(&v->lock);
	INIT_DELAYED_WORK(&v->output_work, ds4t_virt_output_workfn);
	INIT_WORK(&v->fcache_work, ds4t_virt_fcache_workfn);
	return v;
}

/*
 * Once nothing reaches v any more (unpublished, frontend stopped): waits for
 * the workers, drops the followed pad and frees it all.
 */
static void ds4t_virt_free(struct ds4t_virtual *v)
{
	struct ds4t_pad *pad;

	/* Neither queues the other, and nothing else can queue them now. */
	cancel_work_sync(&v->fcache_work);
	cancel_delayed_work_sync(&v->output_work);

	spin_lock_irq(&v->lock);
	pad = v->src;
	v->src = NULL;
	spin_unlock_irq(&v->lock);
	if (pad)
		ds4t_pad_put(pad);
	kfree(v->fcache);
	kfree(v);
}

/* The USB gadget frontend, while ds4t-gadget is loaded. */
static const struct ds4t_vfront_ops *ds4t_usb_front;	/* ds4t_virt_mutex */

int ds4t_register_usb_frontend(const struct ds4t_vfront_ops *ops)
{
	int ret = 0;

	mutex_lock(&ds4t_virt_mutex);
	if (ds4t_usb_front)
		ret = -EBUSY;
	else
		ds4t_usb_front = ops;
	mutex_unlock(&ds4t_virt_mutex);
	return ret;
}
EXPORT_SYMBOL_GPL(ds4t_register_usb_frontend);

/* Only reached with no virtual using it: that one holds the module. */
void ds4t_unregister_usb_frontend(const struct ds4t_vfront_ops *ops)
{
	mutex_lock(&ds4t_virt_mutex);
	if (ds4t_usb_front == ops)
		ds4t_usb_front = NULL;
	mutex_unlock(&ds4t_virt_mutex);
}
EXPORT_SYMBOL_GPL(ds4t_unregister_usb_frontend);

/*
 * The frontend cfg asks for, with a reference on its module; NULL when the
 * gadget module is not there. ds4t_virt_mutex held.
 */
static const struct ds4t_vfront_ops *ds4t_virt_get_front(u32 flags)
{
	const struct ds4t_vfront_ops *ops;

	lockdep_assert_held(&ds4t_virt_mutex);
	ops = flags & DS4T_VIRTUAL_F_USB ? ds4t_usb_front : &ds4t_vhid_ops;
	if (!ops || !try_module_get(ops->owner))
		return NULL;
	return ops;
}

int ds4t_virtual_create(const struct ds4t_virtual_cfg *cfg)
{
	const struct ds4t_vfront_ops *ops;
	struct ds4t_virtual *v;
	struct ds4t_pad *pad = NULL;
	int ret;

	might_sleep();
	if (cfg->type != DS4T_VIRTUAL_DS4 &&
	    cfg->type != DS4T_VIRTUAL_DUALSENSE &&
	    !ds4t_virtual_type_is_xbox(cfg->type))
		return -EINVAL;
	if (cfg->flags & ~DS4T_VIRTUAL_F_USB)
		return -EINVAL;
	/* Not a HID device: only the USB gadget can present it. */
	if (ds4t_virtual_type_is_xbox(cfg->type) &&
	    !(cfg->flags & DS4T_VIRTUAL_F_USB))
		return -EINVAL;
	/* Outside the mutex: the gadget module's init registers under it. */
	if ((cfg->flags & DS4T_VIRTUAL_F_USB) && !READ_ONCE(ds4t_usb_front))
		request_module("ds4t_gadget");

	mutex_lock(&ds4t_virt_mutex);
	if (rcu_access_pointer(ds4t_virt)) {
		ret = -EEXIST;
		goto out;
	}
	ops = ds4t_virt_get_front(cfg->flags);
	if (!ops) {
		ret = -EOPNOTSUPP;
		goto out;
	}

	if (cfg->hid_id[0]) {
		pad = ds4t_pad_find(cfg->hid_id);
		if (!pad) {
			ret = -ENODEV;
			goto err_ops;
		}
	}

	v = ds4t_virt_alloc(cfg);
	if (IS_ERR(v)) {
		ret = PTR_ERR(v);
		if (pad)
			ds4t_pad_put(pad);
		goto err_ops;
	}
	v->ops = ops;
	/* The reference moves to the virtual pad; the cache is read meanwhile. */
	spin_lock_irq(&v->lock);
	v->src = pad;
	ds4t_virt_fcache_reset(v);
	spin_unlock_irq(&v->lock);

	/* Published first: a frontend's probe may already ask for features. */
	rcu_assign_pointer(ds4t_virt, v);
	ret = ops->start(v, cfg);
	if (ret) {
		RCU_INIT_POINTER(ds4t_virt, NULL);
		synchronize_rcu();
		ds4t_virt_free(v);
		goto err_ops;
	}
	WRITE_ONCE(v->live, true);
	mutex_unlock(&ds4t_virt_mutex);
	return 0;

err_ops:
	module_put(ops->owner);
out:
	mutex_unlock(&ds4t_virt_mutex);
	return ret;
}

void ds4t_virtual_destroy(void)
{
	struct ds4t_virtual *v;

	might_sleep();
	mutex_lock(&ds4t_virt_mutex);
	v = rcu_dereference_protected(ds4t_virt,
				      lockdep_is_held(&ds4t_virt_mutex));
	if (v) {
		WRITE_ONCE(v->live, false);
		RCU_INIT_POINTER(ds4t_virt, NULL);
		synchronize_rcu();	/* no input path is inside it any more */
		const struct ds4t_vfront_ops *ops = v->ops;

		v->ops->stop(v);	/* the host lets go of it */
		ds4t_virt_free(v);
		module_put(ops->owner);
	}
	mutex_unlock(&ds4t_virt_mutex);
}
