/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef DS4T_VCORE_H
#define DS4T_VCORE_H

/*
 * The virtual controller's core (ds4t-vcore.c) and the frontends that present
 * it to the host: a bare hid_device (ds4t-vhid.c, the "kernel" backend) or a
 * USB gadget (the "kernel-usb" backend, a module of its own).
 *
 * The core owns everything that does not depend on how the pad reaches the
 * host: the followed pad, translation, rumble and LED state and their trip
 * back to the pad, and the feature reports. A frontend only creates and
 * removes the device and carries reports both ways.
 */

#include <linux/hid.h>
#include <linux/module.h>
#include <linux/spinlock.h>
#include <linux/workqueue.h>

#include "ds4t.h"
#include "ds4t-translate.h"

struct ds4t_pad;
struct ds4t_virtual;

/* Forwarded feature reports, read from a USB pad ahead of time. */
#define DS4T_FCACHE_MAX		48
#define DS4T_FEATURE_MAX	64

struct ds4t_fcache {
	unsigned int count;
	struct {
		u8 id;
		u8 len;
		u8 data[DS4T_FEATURE_MAX];
	} e[DS4T_FCACHE_MAX];
};

struct ds4t_vfront_ops {
	/* Sleeps. Creates the device the host sees; 0 or a negative errno. */
	int (*start)(struct ds4t_virtual *v, const struct ds4t_virtual_cfg *cfg);
	/*
	 * Sleeps. Removes it; no op may run once this returns, and no
	 * ds4t_vcore_*() call may be in flight from this frontend.
	 */
	void (*stop)(struct ds4t_virtual *v);
	/*
	 * Atomic, v->input_lock held: hand one input report to the host. Only
	 * the newest one counts: one not sent yet may be replaced.
	 */
	void (*input)(struct ds4t_virtual *v, u8 *report, size_t len);
	/*
	 * Atomic, v->input_lock held; the GIP pads only, so only the USB
	 * gadget has it. One packet that must reach the host, never replaced:
	 * it goes ahead of any input report still waiting. Returns false when
	 * it was not taken (the host has not configured the device, or is not
	 * reading fast enough).
	 */
	bool (*event)(struct ds4t_virtual *v, const u8 *packet, size_t len);
	struct module *owner;
};

struct ds4t_virtual {
	const struct ds4t_vfront_ops *ops;
	void *front;		/* the frontend's own state */
	u32 type;		/* DS4T_VIRTUAL_* */
	u8 mac_le[6];		/* the pad's address, byte-reversed as on the wire */

	/* Set once ops->start() has returned; input is dropped before. */
	bool live;

	/*
	 * Serialises input delivery: building a report and ops->input(), which
	 * for a hid_device runs the whole hid-playstation and evdev path. Kept
	 * apart from lock so that rumble, LED and feature requests from the
	 * host never wait behind it. Lock order: input_lock, then lock.
	 */
	spinlock_t input_lock;
	u8 seq;			/* DualSense/GIP report counter; input_lock */
	u8 gip_key_seq;		/* GIP Guide packet counter; input_lock */
	bool gip_guide;		/* Guide last sent as pressed; input_lock */
	u8 inbuf[DS4T_VIRT_REPORT_SIZE];	/* input_lock */

	spinlock_t lock;	/* everything below */
	/*
	 * Followed pad, holds a reference; or NULL. While v is published it
	 * is written under both locks, so either one is enough to read it.
	 */
	struct ds4t_pad *src;
	struct ds4t_fcache *fcache;	/* NULL until read, or for a BT pad */

	struct ds4t_output out;
	/* hid-playstation pushes a default LED colour at probe; drop that one. */
	bool skip_next_led;
	unsigned long last_sent;
	struct delayed_work output_work;
	struct work_struct fcache_work;
	/*
	 * The report output_work sends, which only it touches. Not on the
	 * stack: usbhid hands it to the host controller for DMA, which
	 * refuses stack memory (a WARN, and the report is dropped; uhid,
	 * every pad in the VM tests, copies it instead). Aligned so it
	 * shares no cache line with the fields above.
	 */
	u8 pad_out[DS4T_PAD_OUTPUT_MAX] __aligned(ARCH_DMA_MINALIGN);
};

/* The Xbox pads: vendor-class USB devices that xpad binds, not HID. */
static inline bool ds4t_virtual_type_is_xbox(u32 type)
{
	return type == DS4T_VIRTUAL_XBOX360 || type == DS4T_VIRTUAL_XBOXONE ||
	       type == DS4T_VIRTUAL_XBOXSERIES;
}

/* The Xbox One S and Series X|S, which speak GIP. */
static inline bool ds4t_virtual_type_is_gip(u32 type)
{
	return type == DS4T_VIRTUAL_XBOXONE || type == DS4T_VIRTUAL_XBOXSERIES;
}

/* For frontends; all safe in atomic context unless noted. */

/*
 * A feature report the core builds (calibration, MAC, firmware, ...), or one
 * from the cache. Returns its size, or -EPIPE for one to stall on.
 */
int ds4t_vcore_get_feature(struct ds4t_virtual *v, u8 reportnum, u8 *buf,
			   size_t len);
/*
 * Sleeps. The same, but a forwarded report not cached yet is read from the
 * pad there and then.
 */
int ds4t_vcore_get_feature_sync(struct ds4t_virtual *v, u8 reportnum, u8 *buf,
				size_t len);
/* An output report from the host: rumble and LED, relayed to the pad. */
void ds4t_vcore_output(struct ds4t_virtual *v, const u8 *data, size_t len);

/* The USB gadget frontend registers itself here (ds4t-gadget.ko). */
int ds4t_register_usb_frontend(const struct ds4t_vfront_ops *ops);
void ds4t_unregister_usb_frontend(const struct ds4t_vfront_ops *ops);

/* The hid_device frontend (ds4t-vhid.c). */
extern const struct ds4t_vfront_ops ds4t_vhid_ops;

#endif /* DS4T_VCORE_H */
