// NOLINTNEXTLINE(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp) -- glibc feature-test macro (pthread_timedjoin_np), not user code
#define _GNU_SOURCE
#include "functionfs-backend.h"
#include "descriptors.h"
#include "../kernel/ds4t-translate.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mount.h>
#include <dirent.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <sys/eventfd.h>
#include <sys/syscall.h>
#include <linux/usb/ch9.h>
#include <linux/usb/functionfs.h>

/* Debug logging — compile with -DDS4_DEBUG to enable */
#ifdef DS4_DEBUG
#  define DBG(fmt, ...) fprintf(stderr, "[ds4-debug] " fmt "\n", ##__VA_ARGS__)
#else
#  define DBG(fmt, ...) ((void)0)
#endif

static void dummy_signal_handler(int sig) {
    (void)sig; // Just to interrupt a blocking read()/write()
}


#define GADGET_DIR "/sys/kernel/config/usb_gadget/ds4translatorffs"
#define FUNCTION_NAME "ds4emu0"
#define MOUNT_POINT "/dev/ffs-" FUNCTION_NAME

// xpad-bound vendor-class targets: no HID descriptors, no feature reports.
static bool is_vendor_target(int target_type) {
    return target_type == FFS_TARGET_XBOX360 || target_type == FFS_TARGET_XBOXONE ||
           target_type == FFS_TARGET_XBOXSERIES;
}

static bool is_gip_target(int target_type) {
    return target_type == FFS_TARGET_XBOXONE || target_type == FFS_TARGET_XBOXSERIES;
}

static void* ep0_loop(void *arg);

/* MAC the emulated device advertises: uhid's uniq and the gadget's
 * serialnumber want the string form, DS4/DualSense feature reports 0x10/0x12
 * and 0x09 carry the same address byte-reversed. Defaults to the historical
 * constant so a caller that never sets it behaves exactly as before; main.cpp
 * overrides it from create_virtual_device() when the MAC squat is armed (see
 * select_virtual_mac()). */
static uint8_t virtual_mac_le[6] = { 0xe8, 0x47, 0x3a, 0xd6, 0xe7, 0x74 };
static char virtual_mac_str[32] = "74:e7:d6:3a:47:e8";

void functionfs_set_mac(const uint8_t mac_le[6], const char *mac_str) {
    if (!mac_le || !mac_str) return;
    memcpy(virtual_mac_le, mac_le, sizeof(virtual_mac_le));
    (void)snprintf(virtual_mac_str, sizeof(virtual_mac_str), "%s", mac_str);
}

static pthread_mutex_t firmware_mutex /* guards the real firmware report */ = PTHREAD_MUTEX_INITIALIZER;
static uint8_t real_firmware[49];
static bool have_real_firmware = false;

void functionfs_set_ds4_firmware(const uint8_t report[49]) {
    pthread_mutex_lock(&firmware_mutex);
    have_real_firmware = (report != NULL);
    if (report) memcpy(real_firmware, report, sizeof(real_firmware));
    pthread_mutex_unlock(&firmware_mutex);
}

static pthread_mutex_t calibration_mutex = PTHREAD_MUTEX_INITIALIZER;
static uint8_t physical_calibration[DS4T_CALIBRATION_SIZE];
static bool physical_calibration_valid;

void functionfs_set_calibration(const uint8_t cal[36]) {
    pthread_mutex_lock(&calibration_mutex);
    physical_calibration_valid = (cal != NULL);
    if (cal) memcpy(physical_calibration, cal, sizeof(physical_calibration));
    pthread_mutex_unlock(&calibration_mutex);
}

// Feature reports the emulated pad answers itself, from the tables the
// kernel module and the uhid path share (kernel/ds4t-translate.c).
static size_t build_feature_report(int target_type, uint8_t rnum, uint8_t out[DS4T_FEATURE_MAX]) {
    if (is_vendor_target(target_type)) return 0; // no HID feature reports
    if (target_type == FFS_TARGET_DS4 && (rnum == 0x31 || rnum == 0xa3)) {
        // The physical pad's own version report, when it has given one.
        pthread_mutex_lock(&firmware_mutex);
        const bool have_fw = have_real_firmware;
        if (have_fw) {
            memset(out, 0, DS4T_FEATURE_MAX);
            memcpy(out, real_firmware, sizeof(real_firmware));
            out[0] = rnum;
        }
        pthread_mutex_unlock(&firmware_mutex);
        if (have_fw) return sizeof(real_firmware);
    }
    uint8_t cal[DS4T_CALIBRATION_SIZE];
    pthread_mutex_lock(&calibration_mutex);
    const bool have_cal = physical_calibration_valid;
    if (have_cal) memcpy(cal, physical_calibration, sizeof(cal));
    pthread_mutex_unlock(&calibration_mutex);
    return ds4t_build_feature(target_type != FFS_TARGET_DS4, rnum, virtual_mac_le,
                              have_cal ? cal : NULL, out);
}

// configured/device_open are written by ep0_loop and functionfs_close and
// read by every other thread: atomic loads/stores keep that well-defined
// without changing the struct the C++ side initialises.
static bool flag_get(const bool *flag) { return __atomic_load_n(flag, __ATOMIC_ACQUIRE); }
static void flag_set(bool *flag, bool value) { __atomic_store_n(flag, value, __ATOMIC_RELEASE); }

// Run by the ep0 thread on FUNCTIONFS_ENABLE: lets the main loop's
// functionfs_handle_aio() queue the OUT read now that the endpoint is up.
static void note_enabled(struct FunctionFSDevice *dev) {
    __atomic_add_fetch(&dev->enable_gen, 1, __ATOMIC_RELEASE);
    const uint64_t one = 1;
    if (write(dev->aio_eventfd, &one, sizeof(one)) < 0) perror("eventfd write (FunctionFS enable)");
}

static bool write_file_str(const char *path, const char *content) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror(path);
        return false;
    }
    size_t len = strlen(content);
    ssize_t written = write(fd, content, len);
    int write_errno = errno;
    close(fd);
    if (written != (ssize_t)len) {
        errno = write_errno;
        if (written < 0) perror(path);
        else (void)fprintf(stderr, "Short write to %s\n", path);
        return false;
    }
    return true;
}

// mkdir() that treats "already exists" as success -- see hidg-backend.c's
// make_dir() doc comment (same rationale: leftover configfs dirs from an
// uncleanly-terminated previous run).
static bool make_dir(const char *path) {
    if (mkdir(path, 0755) == 0) return true;
    if (errno == EEXIST) return true;
    perror(path);
    return false;
}

// Takes the gadget off its UDC, if it is on one. FunctionFS unbinds it by
// itself once ep0 is closed, and a leftover gadget directory may never have
// been bound: writing "" then fails (ENODEV), so an unbound or missing
// gadget is left alone rather than reported.
static void unbind_udc(void) {
    char bound[64] = {0};
    int fd = open(GADGET_DIR "/UDC", O_RDONLY);
    if (fd < 0) {
        if (errno != ENOENT) perror(GADGET_DIR "/UDC");
        return;
    }
    ssize_t n = read(fd, bound, sizeof(bound) - 1);
    close(fd);
    if (n <= 0 || bound[0] == '\n') return;
    fd = open(GADGET_DIR "/UDC", O_WRONLY);
    if (fd < 0 || write(fd, "\n", 1) != 1) perror("unbind " GADGET_DIR "/UDC");
    if (fd >= 0) close(fd);
}

static void teardown_gadget_dir(void) {
    unbind_udc();
    umount(MOUNT_POINT);
    rmdir(MOUNT_POINT);
    unlink(GADGET_DIR "/configs/c.1/" FUNCTION_NAME);
    rmdir(GADGET_DIR "/functions/ffs." FUNCTION_NAME);
    rmdir(GADGET_DIR "/configs/c.1/strings/0x409");
    rmdir(GADGET_DIR "/configs/c.1");
    rmdir(GADGET_DIR "/strings/0x409");
    rmdir(GADGET_DIR);
}

// Same rationale as hidg-backend.c's ensure_configfs_mounted() -- FunctionFS
// gadgets are also assembled through configfs's usb_gadget subsystem
// (libcomposite), the "ffs" function type is just a different function
// backend within the same framework.
static bool ensure_configfs_mounted(void) {
    struct stat st;
    if (stat("/sys/kernel/config", &st) != 0) {
        (void)fprintf(stderr, "/sys/kernel/config does not exist -- is CONFIG_CONFIGFS_FS enabled?\n");
        return false;
    }
    if (stat("/sys/kernel/config/usb_gadget", &st) == 0) {
        return true;
    }
    if (mount("none", "/sys/kernel/config", "configfs", 0, NULL) != 0 && errno != EBUSY) {
        perror("mount configfs");
        return false;
    }
    if (stat("/sys/kernel/config/usb_gadget", &st) == 0) {
        return true;
    }
    (void)fprintf(stderr, "/sys/kernel/config/usb_gadget does not exist -- is the libcomposite kernel module loaded? (modprobe libcomposite)\n");
    return false;
}

// Same rationale as hidg-backend.c's find_udc() -- prefers dummy_udc.0.
static bool find_udc(char *out, size_t out_size) {
    DIR *d = opendir("/sys/class/udc");
    if (!d) {
        perror("opendir(/sys/class/udc)");
        return false;
    }
    struct dirent *entry;
    bool found = false;
    char first[256] = {0};
    while ((entry = readdir(d)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        if (!found) {
            (void)snprintf(first, sizeof(first), "%s", entry->d_name);
        }
        if (strncmp(entry->d_name, "dummy_udc", 9) == 0) {
            (void)snprintf(out, out_size, "%s", entry->d_name);
            found = true;
            break;
        }
    }
    closedir(d);
    if (found) return true;
    if (first[0] != '\0') {
        (void)snprintf(out, out_size, "%s", first);
        return true;
    }
    (void)fprintf(stderr, "No UDC found under /sys/class/udc -- is dummy_hcd loaded?\n");
    return false;
}

#define STR_INTERFACE_ "DS4 Emulation"

// Builds the V2-format descriptors blob FunctionFS expects written to ep0:
// header + fs_count + hs_count, then one HID interface (interface + HID
// class descriptor + 2 interrupt endpoints) per speed. Unlike raw-gadget,
// there's no separate DEVICE/CONFIG descriptor to build here -- the gadget
// core answers those itself from the configfs attributes/strings written in
// functionfs_init(), using this blob only to learn the function's own
// interface/endpoints.
static size_t build_ffs_descriptors(int target_type, uint8_t *buf) {
    const bool xbox = is_vendor_target(target_type);
    const bool gip = is_gip_target(target_type);
    uint16_t rdesc_len = (target_type == FFS_TARGET_DS4) ? (uint16_t)sizeof(ds4_usb_rdesc) : (uint16_t)sizeof(dualsense_usb_rdesc);

    uint8_t *p = buf;

    // Header (filled in after we know the total length)
    uint8_t *header = p;
    p += 20; // magic(4) + length(4) + flags(4) + fs_count(4) + hs_count(4)

    for (int speed = 0; speed < 2; speed++) {
        // Interface
        p[0] = 9; p[1] = USB_DT_INTERFACE;
        p[2] = 0; p[3] = 0; // bInterfaceNumber, bAlternateSetting
        p[4] = 2; // bNumEndpoints
        if (xbox) {
            // Vendor class: 0xFF/0x5D/0x01 is what xpad matches an Xbox 360
            // pad on, 0xFF/0x47/0xD0 an Xbox One (GIP) one.
            p[5] = 0xFF; p[6] = gip ? 0x47 : 0x5D; p[7] = gip ? 0xD0 : 0x01;
        } else {
            p[5] = 3; // bInterfaceClass: HID
            p[6] = 0; p[7] = 0; // bInterfaceSubClass, bInterfaceProtocol
        }
        p[8] = 1; // iInterface -> string index 1
        p += 9;

        if (!xbox) {
            // HID class descriptor
            p[0] = 9; p[1] = 0x21; // HID
            p[2] = 0x11; p[3] = 0x01; // bcdHID 1.11
            p[4] = 0; // bCountryCode
            p[5] = 1; // bNumDescriptors
            p[6] = 0x22; // Report
            p[7] = (uint8_t)(rdesc_len & 0xFF); p[8] = (uint8_t)(rdesc_len >> 8);
            p += 9;
        }

        // Endpoint IN (1)
        p[0] = 7; p[1] = USB_DT_ENDPOINT;
        p[2] = USB_DIR_IN | 1;
        p[3] = 3; // Interrupt
        p[4] = (xbox && !gip) ? 32 : 64; p[5] = 0; // wMaxPacketSize
        p[6] = 4; // bInterval
        p += 7;

        // Endpoint OUT (2)
        p[0] = 7; p[1] = USB_DT_ENDPOINT;
        p[2] = USB_DIR_OUT | 2;
        p[3] = 3; // Interrupt
        p[4] = (xbox && !gip) ? 32 : 64; p[5] = 0;
        p[6] = (xbox && !gip) ? 8 : 4;
        p += 7;
    }
    size_t total_len = (size_t)(p - buf);

    uint32_t magic = FUNCTIONFS_DESCRIPTORS_MAGIC_V2;
    uint32_t flags = FUNCTIONFS_HAS_FS_DESC | FUNCTIONFS_HAS_HS_DESC;
    uint32_t desc_count = xbox ? 3 : 4; // per speed: interface [+ HID] + 2 endpoints
    uint32_t total_len32 = (uint32_t)total_len;
    memcpy(header, &magic, 4);
    memcpy(header + 4, &total_len32, 4);
    memcpy(header + 8, &flags, 4);
    memcpy(header + 12, &desc_count, 4); // NOLINT(bugprone-not-null-terminated-result) -- fixed-size uint32 field, not a string
    memcpy(header + 16, &desc_count, 4); // NOLINT(bugprone-not-null-terminated-result) -- fixed-size uint32 field, not a string

    return total_len;
}

static size_t build_ffs_strings(uint8_t *buf) {
    uint8_t *p = buf;
    uint8_t *header = p;
    p += 16; // magic(4) + length(4) + str_count(4) + lang_count(4)

    uint16_t lang = 0x0409; // en-us
    memcpy(p, &lang, 2);
    p += 2;
    size_t str_len = strlen(STR_INTERFACE_) + 1;
    memcpy(p, STR_INTERFACE_, str_len);
    p += str_len;

    size_t total_len = (size_t)(p - buf);
    uint32_t magic = FUNCTIONFS_STRINGS_MAGIC;
    uint32_t total_len32 = (uint32_t)total_len;
    uint32_t str_count = 1, lang_count = 1;
    memcpy(header, &magic, 4);
    memcpy(header + 4, &total_len32, 4);
    memcpy(header + 8, &str_count, 4);
    memcpy(header + 12, &lang_count, 4);

    return total_len;
}

// Answers a single FUNCTIONFS_SETUP event on ep0. Only class (HID) requests
// and the interface's own GET_DESCRIPTOR(HID_REPORT) reach here -- standard
// device/config/string GET_DESCRIPTOR, SET_CONFIGURATION and SET_INTERFACE
// are all answered by the gadget core below FunctionFS before userspace
// ever sees them (see the header's doc comment on ep0_thread).
static void handle_setup(struct FunctionFSDevice *dev, const struct usb_ctrlrequest *setup) {
    uint8_t buf[64];
    DBG("FFS SETUP: reqType=0x%02x req=0x%02x val=0x%04x idx=0x%04x len=%d",
        setup->bRequestType, setup->bRequest, setup->wValue, setup->wIndex, setup->wLength);

    uint8_t req_type = setup->bRequestType & USB_TYPE_MASK;
    uint8_t recip = setup->bRequestType & USB_RECIP_MASK;
    bool dir_in = (setup->bRequestType & USB_DIR_IN) != 0;

    if (is_vendor_target(dev->target_type)) {
        // xpad only talks over the interrupt endpoints; vendor control
        // requests (e.g. from probing tools) just get a zeroed reply or are
        // drained, so they don't sit out a control-transfer timeout.
        if (req_type == USB_TYPE_VENDOR && dir_in) {
            memset(buf, 0, sizeof(buf));
            size_t len = setup->wLength < sizeof(buf) ? setup->wLength : sizeof(buf);
            if (write(dev->ep0_fd, buf, len) < 0) perror("ep0 write (vendor request)");
        } else if (req_type == USB_TYPE_VENDOR && setup->wLength > 0) {
            ssize_t rv = read(dev->ep0_fd, buf, setup->wLength < sizeof(buf) ? setup->wLength : sizeof(buf));
            (void)rv;
        }
        return;
    }

    if (req_type == USB_TYPE_STANDARD && recip == USB_RECIP_INTERFACE &&
        setup->bRequest == USB_REQ_GET_DESCRIPTOR && (setup->wValue >> 8) == 0x22 /* HID Report */) {
        const uint8_t *rdesc = (dev->target_type == FFS_TARGET_DS4) ? ds4_usb_rdesc : dualsense_usb_rdesc;
        size_t rdesc_len = (dev->target_type == FFS_TARGET_DS4) ? sizeof(ds4_usb_rdesc) : sizeof(dualsense_usb_rdesc);
        size_t len = setup->wLength < rdesc_len ? setup->wLength : rdesc_len;
        if (write(dev->ep0_fd, rdesc, len) < 0) perror("ep0 write (report descriptor)");
        return;
    }

    if (req_type == USB_TYPE_CLASS && recip == USB_RECIP_INTERFACE) {
        if (setup->bRequest == 0x01 && dir_in) { // GET_REPORT
            uint8_t rtype = (uint8_t)(setup->wValue >> 8);
            uint8_t rnum = (uint8_t)(setup->wValue & 0xFF);
            size_t len = 0;
            if (rtype == 3) { // Feature
                len = build_feature_report(dev->target_type, rnum, buf);
            }
            if (len == 0) {
                buf[0] = rnum;
                len = 1;
            }
            if (len > setup->wLength) len = setup->wLength;
            if (write(dev->ep0_fd, buf, len) < 0) perror("ep0 write (GET_REPORT)");
            return;
        } else if (setup->bRequest == 0x09) { // SET_REPORT
            // No rumble/LED parsing here: the interrupt OUT endpoint (read in
            // functionfs_handle_aio) is the path actually used for that; this
            // just drains and acks the control transfer's data stage so it
            // doesn't stall.
            if (setup->wLength > 0) {
                ssize_t rv = read(dev->ep0_fd, buf, setup->wLength < sizeof(buf) ? setup->wLength : sizeof(buf));
                (void)rv;
            }
            return;
        } else if (setup->bRequest == 0x0a) { // SET_IDLE
            uint8_t ack = 0;
            if (write(dev->ep0_fd, &ack, dir_in ? 1 : 0) < 0 && dir_in) {
                // Some UDC/FunctionFS combinations expect a 1-byte ack here
                // even though SET_IDLE carries no host-visible data; matches
                // the equivalent case in senseshock's handle_setup_request().
                perror("ep0 write (SET_IDLE ack)");
            }
            return;
        }
    }
    // Unhandled: leave the control transfer unanswered. FunctionFS/the UDC
    // times it out on its own; this only happens for requests no title
    // exercised during development (matches senseshock's own fallthrough
    // behavior for the same class of request).
}

static void* ep0_loop(void *arg) {
    struct FunctionFSDevice *dev = (struct FunctionFSDevice *)arg;

    while (flag_get(&dev->device_open)) {
        struct usb_functionfs_event event;
        ssize_t rv = read(dev->ep0_fd, &event, sizeof(event));
        if (rv < 0) {
            if (errno == EINTR) {
                if (!flag_get(&dev->device_open)) break;
                continue;
            }
            if (!flag_get(&dev->device_open)) break;
            usleep(10000);
            continue;
        }
        if (rv != (ssize_t)sizeof(event)) continue;

        switch (event.type) {
            case FUNCTIONFS_ENABLE:
                DBG("FFS event: ENABLE");
                flag_set(&dev->configured, true);
                note_enabled(dev);
                break;
            case FUNCTIONFS_DISABLE:
                DBG("FFS event: DISABLE");
                flag_set(&dev->configured, false);
                break;
            case FUNCTIONFS_SETUP:
                handle_setup(dev, &event.u.setup);
                break;
            default:
                break;
        }
    }
    return NULL;
}

// Decodes a host->device OUT report (rumble/LED) into req; returns the
// DS4T_OUT_* bits it carries.
static unsigned int decode_output(int target_type, const uint8_t *data, size_t len, struct ds4t_output *req) {
    // Rumble only: an Xbox pad's LED and init packets have nothing the DS4
    // can show, so the parsers ignore them.
    if (target_type == FFS_TARGET_XBOX360) return ds4t_parse_xbox360_output(data, len, req);
    if (is_gip_target(target_type)) return ds4t_parse_gip_output(data, len, req);
    return ds4t_parse_output(target_type == FFS_TARGET_DUALSENSE, data, len, req);
}

// Both data endpoints use kernel AIO rather than blocking I/O on helper
// threads, and their completions are reaped on the main loop through one
// eventfd. IN: the caller's thread submits the packet straight to the UDC
// when nothing is in flight; anything sent meanwhile is staged (queued
// events, then the newest input report) and goes out from
// functionfs_handle_aio(). OUT: one read stays queued, and the host's report
// is applied on the main loop like a uhid output event. No thread hops.
static long sys_io_setup(unsigned int nr, aio_context_t *ctx) { return syscall(SYS_io_setup, nr, ctx); }
static long sys_io_destroy(aio_context_t ctx) { return syscall(SYS_io_destroy, ctx); }
static long sys_io_submit(aio_context_t ctx, long n, struct iocb **iocbs) {
    return syscall(SYS_io_submit, ctx, n, iocbs);
}
static long sys_io_getevents(aio_context_t ctx, long min_nr, long nr, struct io_event *events,
                             struct timespec *timeout) {
    return syscall(SYS_io_getevents, ctx, min_nr, nr, events, timeout);
}

// Logs each distinct endpoint error once rather than once per packet.
// ESHUTDOWN (the host disabled the function) and EAGAIN (an I/O submitted
// while it was disabled) are the normal unplug/reset path, not errors.
static void note_result(int *last_errno, int err, const char *what) {
    if (err == ESHUTDOWN || err == EAGAIN) err = 0;
    if (err == 0) {
        *last_errno = 0;
    } else if (err != *last_errno) {
        (void)fprintf(stderr, "functionfs: %s: %s\n", what, strerror(err));
        *last_errno = err;
    }
}

// Submits the next staged packet if the endpoint is idle. Queued event
// packets go first, one at a time, so they reach the host ahead of (and are
// never replaced by) the newest input report. A packet that cannot be
// submitted is dropped, not retried here: the next report or completion
// tries again, so a persistent error can never become a busy loop.
static void in_submit_next(struct FunctionFSDevice *dev) {
    if (dev->in_flight || dev->aio_eventfd < 0) return;

    size_t len;
    if (dev->event_count > 0) {
        len = dev->event_queue_len[dev->event_head];
        memcpy(dev->in_buf, dev->event_queue[dev->event_head], len);
        dev->event_head = (dev->event_head + 1) % FFS_EVENT_QUEUE_SIZE;
        dev->event_count--;
    } else if (dev->report_pending) {
        len = dev->pending_report_len;
        memcpy(dev->in_buf, dev->pending_report, len);
        dev->report_pending = false;
    } else {
        return;
    }
    if (!flag_get(&dev->configured)) return;

    memset(&dev->in_iocb, 0, sizeof(dev->in_iocb));
    dev->in_iocb.aio_lio_opcode = IOCB_CMD_PWRITE;
    dev->in_iocb.aio_fildes = (uint32_t)dev->ep_in_fd;
    dev->in_iocb.aio_buf = (uint64_t)(uintptr_t)dev->in_buf;
    dev->in_iocb.aio_nbytes = len;
    dev->in_iocb.aio_flags = IOCB_FLAG_RESFD;
    dev->in_iocb.aio_resfd = (uint32_t)dev->aio_eventfd;
    struct iocb *list[1] = { &dev->in_iocb };
    // ep1 is O_NONBLOCK, so a submit racing FUNCTIONFS_DISABLE completes
    // with EAGAIN instead of sleeping until the host enables it again.
    if (sys_io_submit(dev->aio_ctx, 1, list) == 1) {
        dev->in_flight = true;
    } else {
        note_result(&dev->in_last_errno, errno, "io_submit(ep1)");
    }
}

// Keeps one OUT read queued while the host has the function enabled. After a
// failed read (the host disabled the function, or anything else) it waits
// for the next FUNCTIONFS_ENABLE rather than resubmitting, so an endpoint
// that keeps failing can never turn into a busy loop.
static void out_submit(struct FunctionFSDevice *dev) {
    if (dev->out_flight || dev->aio_eventfd < 0 || dev->ep_out_fd < 0) return;
    const unsigned int gen = __atomic_load_n(&dev->enable_gen, __ATOMIC_ACQUIRE);
    if (dev->out_parked && gen == dev->out_gen) return;
    if (!flag_get(&dev->configured)) return;

    memset(&dev->out_iocb, 0, sizeof(dev->out_iocb));
    dev->out_iocb.aio_lio_opcode = IOCB_CMD_PREAD;
    dev->out_iocb.aio_fildes = (uint32_t)dev->ep_out_fd;
    dev->out_iocb.aio_buf = (uint64_t)(uintptr_t)dev->out_buf;
    dev->out_iocb.aio_nbytes = sizeof(dev->out_buf);
    dev->out_iocb.aio_flags = IOCB_FLAG_RESFD;
    dev->out_iocb.aio_resfd = (uint32_t)dev->aio_eventfd;
    struct iocb *list[1] = { &dev->out_iocb };
    dev->out_gen = gen;
    dev->out_parked = false;
    if (sys_io_submit(dev->aio_ctx, 1, list) == 1) {
        dev->out_flight = true;
    } else {
        dev->out_parked = true;
        note_result(&dev->out_last_errno, errno, "io_submit(ep2)");
    }
}

int functionfs_aio_fd(const struct FunctionFSDevice *dev) {
    return dev->aio_eventfd;
}

static unsigned int out_completed(struct FunctionFSDevice *dev, int64_t res) {
    dev->out_flight = false;
    if (res < 0) {
        dev->out_parked = true;
        note_result(&dev->out_last_errno, (int)-res, "read(ep2)");
        return 0;
    }
    note_result(&dev->out_last_errno, 0, "read(ep2)");
    struct ds4t_output req = { 0 };
    const unsigned int found = decode_output(dev->target_type, dev->out_buf, (size_t)res, &req);
    return found ? apply_virtual_output(found, &req) : 0;
}

unsigned int functionfs_handle_aio(struct FunctionFSDevice *dev) {
    // The count itself is not needed: completions are reaped below until
    // none is left, and an enable only has to wake this up.
    uint64_t ready;
    const ssize_t drained = read(dev->aio_eventfd, &ready, sizeof(ready));
    (void)drained;

    unsigned int changed = 0;
    struct io_event ev;
    struct timespec no_wait = { 0, 0 };
    while (sys_io_getevents(dev->aio_ctx, 0, 1, &ev, &no_wait) == 1) {
        if (ev.obj == (uint64_t)(uintptr_t)&dev->out_iocb) {
            changed |= out_completed(dev, ev.res);
        } else {
            dev->in_flight = false;
            note_result(&dev->in_last_errno, ev.res < 0 ? (int)-ev.res : 0, "write(ep1)");
        }
    }
    in_submit_next(dev);
    out_submit(dev);
    return changed;
}

bool functionfs_send_input_report(struct FunctionFSDevice *dev, const uint8_t *data, size_t size) {
    if (!flag_get(&dev->configured) || dev->ep_in_fd < 0) return false;
    if (size > sizeof(dev->pending_report)) return false;

    memcpy(dev->pending_report, data, size);
    dev->pending_report_len = size;
    dev->report_pending = true;
    in_submit_next(dev);
    return true;
}

bool functionfs_is_configured(const struct FunctionFSDevice *dev) {
    return flag_get(&dev->configured);
}

bool functionfs_is_open(const struct FunctionFSDevice *dev) {
    return flag_get(&dev->device_open);
}

bool functionfs_send_event_packet(struct FunctionFSDevice *dev, const uint8_t *data, size_t size) {
    if (!flag_get(&dev->configured) || dev->ep_in_fd < 0) return false;
    if (size == 0 || size > FFS_PACKET_MAX) return false;

    if (dev->event_count == FFS_EVENT_QUEUE_SIZE) {
        (void)fprintf(stderr, "functionfs: event queue full, dropping oldest packet\n");
        dev->event_head = (dev->event_head + 1) % FFS_EVENT_QUEUE_SIZE;
        dev->event_count--;
    }
    size_t slot = (dev->event_head + dev->event_count) % FFS_EVENT_QUEUE_SIZE;
    memcpy(dev->event_queue[slot], data, size);
    dev->event_queue_len[slot] = size;
    dev->event_count++;
    in_submit_next(dev);
    return true;
}

// Per-target USB identity. Real Sony DS4/DualSense descriptors use different
// product strings ("Wireless Controller" vs "DualSense Wireless Controller");
// the Xbox pads are vendor-class devices whose name xpad takes from its own
// VID/PID table, so a name override would have no visible effect there.
struct GadgetIdentity {
    const char *vendor;
    const char *product;
    const char *bcd_device;
    const char *manufacturer;
    const char *default_product;
    bool name_overridable;
    // Device-level class/subclass/protocol as configfs strings, or NULL to
    // leave them at 0 (class defined per-interface, as HID pads do).
    const char *device_class;
    const char *device_subclass;
    const char *device_protocol;
};

static const struct GadgetIdentity *gadget_identity(int target_type) {
    // bcdDevice 0x0100, as on the real pads. (0x8111 is not theirs: it is
    // what hid-playstation turns their version into on the input device.)
    // Sony's own pad library -- Unreal's WinDualShock, behind Proton --
    // looks at the version and skips a pad that has any other.
    static const struct GadgetIdentity ds4 = {
        "0x054c\n", "0x05c4\n", "0x0100\n", "Sony Computer Entertainment\n",
        "Wireless Controller", true, NULL, NULL, NULL
    };
    static const struct GadgetIdentity dualsense = {
        "0x054c\n", "0x0ce6\n", "0x0100\n", "Sony Interactive Entertainment\n",
        "DualSense Wireless Controller", true, NULL, NULL, NULL
    };
    static const struct GadgetIdentity xbox360 = {
        "0x045e\n", "0x028e\n", "0x0114\n", "\xc2\xa9Microsoft Corporation\n",
        "Controller", false, "0xff\n", "0xff\n", "0xff\n"
    };
    // GIP pads: the real devices use class/subclass/protocol 0xFF/0x47/0xD0
    // at the interface level and leave the device class at 0, so these
    // identities do not set one.
    static const struct GadgetIdentity xboxone = {
        "0x045e\n", "0x02ea\n", "0x0408\n", "Microsoft\n",
        "Controller", false, NULL, NULL, NULL
    };
    static const struct GadgetIdentity xboxseries = {
        "0x045e\n", "0x0b12\n", "0x0508\n", "Microsoft\n",
        "Controller", false, NULL, NULL, NULL
    };
    switch (target_type) {
        case FFS_TARGET_XBOX360: return &xbox360;
        case FFS_TARGET_XBOXONE: return &xboxone;
        case FFS_TARGET_XBOXSERIES: return &xboxseries;
        case FFS_TARGET_DUALSENSE: return &dualsense;
        default: return &ds4;
    }
}

// Cancels and waits for the in-flight transfers, if any (so the kernel is
// done with in_buf and out_buf), then closes every endpoint file.
static void release_endpoints(struct FunctionFSDevice *dev) {
    if (dev->aio_ctx) { sys_io_destroy(dev->aio_ctx); dev->aio_ctx = 0; }
    dev->in_flight = false;
    dev->out_flight = false;
    if (dev->aio_eventfd >= 0) { close(dev->aio_eventfd); dev->aio_eventfd = -1; }
    if (dev->ep0_fd >= 0) { close(dev->ep0_fd); dev->ep0_fd = -1; }
    if (dev->ep_in_fd >= 0) { close(dev->ep_in_fd); dev->ep_in_fd = -1; }
    if (dev->ep_out_fd >= 0) { close(dev->ep_out_fd); dev->ep_out_fd = -1; }
}

static bool init_failed(struct FunctionFSDevice *dev) {
    release_endpoints(dev);
    teardown_gadget_dir();
    return false;
}

bool functionfs_init(struct FunctionFSDevice *dev, int target_type, const char *product_name) {
    dev->ep0_fd = -1;
    dev->ep_in_fd = -1;
    dev->ep_out_fd = -1;
    flag_set(&dev->device_open, false);
    flag_set(&dev->configured, false);
    dev->target_type = target_type;
    dev->ep0_thread_spawned = false;
    dev->aio_ctx = 0;
    dev->aio_eventfd = -1;
    dev->enable_gen = 0;
    dev->out_flight = false;
    // Nothing to read until the host enables the function (enable_gen 1).
    dev->out_parked = true;
    dev->out_gen = 0;
    dev->out_last_errno = 0;
    dev->in_flight = false;
    dev->in_last_errno = 0;
    dev->pending_report_len = 0;
    dev->report_pending = false;
    dev->event_head = 0;
    dev->event_count = 0;

    if (!ensure_configfs_mounted()) return false;

    teardown_gadget_dir();
    if (!make_dir(GADGET_DIR)) return false;

    const struct GadgetIdentity *id = gadget_identity(target_type);

    bool ok = true;
    ok = ok && write_file_str(GADGET_DIR "/idVendor", id->vendor);
    ok = ok && write_file_str(GADGET_DIR "/idProduct", id->product);
    ok = ok && write_file_str(GADGET_DIR "/bcdDevice", id->bcd_device);
    ok = ok && write_file_str(GADGET_DIR "/bcdUSB", "0x0200\n");
    if (id->device_class) {
        ok = ok && write_file_str(GADGET_DIR "/bDeviceClass", id->device_class);
        ok = ok && write_file_str(GADGET_DIR "/bDeviceSubClass", id->device_subclass);
        ok = ok && write_file_str(GADGET_DIR "/bDeviceProtocol", id->device_protocol);
    }

    ok = ok && make_dir(GADGET_DIR "/strings/0x409");
    ok = ok && write_file_str(GADGET_DIR "/strings/0x409/manufacturer", id->manufacturer);
    {
        // Caller passes a custom override (from ds4-ctl set-name) or
        // NULL/empty to keep the per-type default.
        const char *product = (id->name_overridable && product_name && product_name[0])
                                  ? product_name : id->default_product;
        char product_line[80];
        (void)snprintf(product_line, sizeof(product_line), "%s\n", product);
        ok = ok && write_file_str(GADGET_DIR "/strings/0x409/product", product_line);
    }
    char serial_line[40];
    (void)snprintf(serial_line, sizeof(serial_line), "%s\n", virtual_mac_str);
    ok = ok && write_file_str(GADGET_DIR "/strings/0x409/serialnumber", serial_line);

    ok = ok && make_dir(GADGET_DIR "/configs/c.1");
    ok = ok && make_dir(GADGET_DIR "/configs/c.1/strings/0x409");
    ok = ok && write_file_str(GADGET_DIR "/configs/c.1/strings/0x409/configuration", "Default Configuration\n");
    ok = ok && write_file_str(GADGET_DIR "/configs/c.1/MaxPower", "500\n");
    ok = ok && write_file_str(GADGET_DIR "/configs/c.1/bmAttributes", "0x80\n"); // bus-powered

    ok = ok && make_dir(GADGET_DIR "/functions/ffs." FUNCTION_NAME);

    if (!ok) {
        return init_failed(dev);
    }

    if (symlink(GADGET_DIR "/functions/ffs." FUNCTION_NAME, GADGET_DIR "/configs/c.1/" FUNCTION_NAME) != 0 && errno != EEXIST) {
        perror("symlink ffs function into config");
        return init_failed(dev);
    }

    if (!make_dir(MOUNT_POINT)) {
        return init_failed(dev);
    }
    if (mount(FUNCTION_NAME, MOUNT_POINT, "functionfs", 0, NULL) != 0) {
        perror("mount functionfs");
        return init_failed(dev);
    }

    dev->ep0_fd = open(MOUNT_POINT "/ep0", O_RDWR);
    if (dev->ep0_fd < 0) {
        perror(MOUNT_POINT "/ep0");
        return init_failed(dev);
    }

    uint8_t descs_buf[256];
    size_t descs_len = build_ffs_descriptors(target_type, descs_buf);
    if (write(dev->ep0_fd, descs_buf, descs_len) < 0) {
        perror("write ep0 (descriptors)");
        return init_failed(dev);
    }

    uint8_t strings_buf[64];
    size_t strings_len = build_ffs_strings(strings_buf);
    if (write(dev->ep0_fd, strings_buf, strings_len) < 0) {
        perror("write ep0 (strings)");
        return init_failed(dev);
    }

    // O_NONBLOCK on both: an AIO submit while the host has the function
    // disabled then completes with EAGAIN instead of sleeping in io_submit().
    dev->ep_in_fd = open(MOUNT_POINT "/ep1", O_RDWR | O_NONBLOCK);
    dev->ep_out_fd = open(MOUNT_POINT "/ep2", O_RDWR | O_NONBLOCK);
    if (dev->ep_in_fd < 0 || dev->ep_out_fd < 0) {
        perror(MOUNT_POINT "/ep1 or ep2");
        return init_failed(dev);
    }

    if (sys_io_setup(2, &dev->aio_ctx) < 0) {
        perror("io_setup (FunctionFS endpoints)");
        dev->aio_ctx = 0;
        return init_failed(dev);
    }
    dev->aio_eventfd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    if (dev->aio_eventfd < 0) {
        perror("eventfd (FunctionFS endpoints)");
        return init_failed(dev);
    }

    char udc_name[256];
    if (!find_udc(udc_name, sizeof(udc_name))) {
        return init_failed(dev);
    }
    char udc_line[300];
    (void)snprintf(udc_line, sizeof(udc_line), "%s\n", udc_name);
    if (!write_file_str(GADGET_DIR "/UDC", udc_line)) {
        return init_failed(dev);
    }

    flag_set(&dev->device_open, true);

    printf("FunctionFS emulation running on %s (UDC %s)\n", MOUNT_POINT, udc_name);
    DBG("functionfs_init: ep0=%d ep1=%d ep2=%d", dev->ep0_fd, dev->ep_in_fd, dev->ep_out_fd);

    // sigaction, not signal(): glibc's signal() defaults to SA_RESTART,
    // which would swallow the SIGUSR1 used to break the ep0 thread out of
    // its blocking read().
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = dummy_signal_handler;
    sigaction(SIGUSR1, &sa, NULL);

    if (pthread_create(&dev->ep0_thread, NULL, ep0_loop, dev) == 0) {
        dev->ep0_thread_spawned = true;
    } else {
        perror("Failed to spawn functionfs ep0_loop thread");
    }

    return true;
}

// Joins a thread parked in a blocking read(). One SIGUSR1 is not enough: if
// it lands after the thread's device_open check but before it enters read(),
// the read never sees it. So keep signalling until the thread is gone.
static void interrupt_and_join(pthread_t thread) {
    for (;;) {
        pthread_kill(thread, SIGUSR1);
        struct timespec deadline;
        clock_gettime(CLOCK_REALTIME, &deadline);
        deadline.tv_nsec += 10L * 1000 * 1000;
        if (deadline.tv_nsec >= 1000000000L) {
            deadline.tv_sec++;
            deadline.tv_nsec -= 1000000000L;
        }
        if (pthread_timedjoin_np(thread, NULL, &deadline) != ETIMEDOUT) return;
    }
}

void functionfs_close(struct FunctionFSDevice *dev) {
    flag_set(&dev->configured, false);
    flag_set(&dev->device_open, false);
    if (dev->ep0_thread_spawned) {
        interrupt_and_join(dev->ep0_thread);
        dev->ep0_thread_spawned = false;
    }
    // Off the UDC while the function is still there, so the host sees the
    // device unplugged before its endpoints go.
    unbind_udc();
    release_endpoints(dev);
    teardown_gadget_dir();
}
