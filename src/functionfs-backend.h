#ifndef FUNCTIONFS_BACKEND_H
#define FUNCTIONFS_BACKEND_H

#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>
#include <stddef.h>
#include <linux/aio_abi.h>

#ifdef __cplusplus
extern "C" {
#endif

// Values for FunctionFSDevice::target_type / functionfs_init()'s target_type.
enum {
    FFS_TARGET_DS4 = 1,
    FFS_TARGET_DUALSENSE = 2,
    // Vendor-class (non-HID) gadget bound by the kernel's xpad driver.
    FFS_TARGET_XBOX360 = 3,
    // Xbox One family: same vendor-class USB device bound by xpad, speaking
    // GIP instead of the 360's fixed packet format.
    FFS_TARGET_XBOXONE = 4,
    FFS_TARGET_XBOXSERIES = 5
};

// Queued, never-dropped packets (e.g. a GIP Guide press/release) wait here,
// unlike the single-slot input report mailbox where the newest report wins.
#define FFS_EVENT_QUEUE_SIZE 8
#define FFS_PACKET_MAX 64

struct FunctionFSDevice {
    int ep0_fd;
    int ep_in_fd;
    int ep_out_fd;
    bool device_open;
    bool configured; // true between FUNCTIONFS_ENABLE and FUNCTIONFS_DISABLE
    int target_type;

    // Unlike hidg (kernel's f_hid handles enumeration/SET_CONFIGURATION
    // in-kernel), FunctionFS delivers control events to userspace on ep0
    // the same way raw-gadget does -- but only the subset the kernel's
    // gadget/UDC core doesn't already answer itself (GET_DESCRIPTOR for
    // DEVICE/CONFIG/STRING, SET_CONFIGURATION, SET_INTERFACE all happen
    // below FunctionFS entirely). What's left to handle here is just the
    // HID-specific class requests and the HID report descriptor fetch.
    pthread_t ep0_thread;
    bool ep0_thread_spawned;

    // Both data endpoints go through kernel AIO from the daemon's main
    // thread, with one context and one completion eventfd. Main thread only,
    // except enable_gen (ep0 thread bumps it, atomically).
    aio_context_t aio_ctx;
    int aio_eventfd;
    // Incremented on every FUNCTIONFS_ENABLE: a failed OUT read waits for
    // the next one instead of being retried at once.
    unsigned int enable_gen;

    // OUT endpoint (ep2): one read always queued while the host has the
    // function enabled; host packets land in out_buf.
    struct iocb out_iocb;
    bool out_flight;
    bool out_parked;           // last read failed: wait for enable_gen to move
    unsigned int out_gen;      // enable_gen the last read was submitted under
    int out_last_errno;
    uint8_t out_buf[FFS_PACKET_MAX];

    // IN endpoint (ep1): at most one packet in flight (in_buf), the rest
    // staged below until its completion is reaped.
    struct iocb in_iocb;
    bool in_flight;
    int in_last_errno;
    uint8_t in_buf[FFS_PACKET_MAX];
    // Newest input report not yet submitted: a newer one replaces it.
    uint8_t pending_report[FFS_PACKET_MAX];
    size_t pending_report_len;
    bool report_pending;

    uint8_t event_queue[FFS_EVENT_QUEUE_SIZE][FFS_PACKET_MAX];
    size_t event_queue_len[FFS_EVENT_QUEUE_SIZE];
    size_t event_head;  // oldest queued packet
    size_t event_count;
};

// Sets the MAC the emulated device advertises: the serialnumber string, plus
// the byte-reversed form the DS4/DualSense pairing feature reports carry. Must
// be called before functionfs_init(); left unset, the built-in default MAC is
// used, exactly as before this existed.
void functionfs_set_mac(const uint8_t mac_le[6], const char *mac_str);

// Real DS4 firmware report (feature 0xA3, 49 bytes with the report ID) to
// answer GET_REPORT with instead of the built-in canned one. NULL restores
// the canned report. Safe to call while a device is running.
void functionfs_set_ds4_firmware(const uint8_t report[49]);

// Implemented by the daemon (main.cpp): sends rumble and light bar values to the
// physical controller, which the emulated device's output reports are mapped
// onto. Declared here so both sides see one prototype.
void send_physical_output_report(int fd, bool bluetooth, uint8_t motor_left, uint8_t motor_right,
                                 uint8_t r, uint8_t g, uint8_t b, uint8_t flash_on,
                                 uint8_t flash_off);

struct ds4t_output;
// Implemented by the daemon (main.cpp): folds a rumble/light-bar request the
// emulated device received (`found`: DS4T_OUT_* bits for which fields of req
// are set) into the current state and, if that changed, sends it to the
// physical controller. Returns the DS4T_OUT_* bits that changed. Called from
// the daemon's main loop only (uhid output events, FunctionFS OUT reads).
unsigned int apply_virtual_output(unsigned int found, const struct ds4t_output *req);

// Sets the IMU calibration (36 bytes, the payload of DS4 feature report 0x02)
// that the emulated DS4 serves, taken from the physical pad; NULL goes back to
// the built-in fixed values. Safe to call while the device is running: the
// ep0 thread reads it under a lock.
void functionfs_set_calibration(const uint8_t cal[36]);

// product_name: custom USB product string override, or NULL/empty to use the
// built-in per-type default ("Wireless Controller" / "DualSense Wireless
// Controller"). Ignored for the Xbox targets: xpad names the device itself.
bool functionfs_init(struct FunctionFSDevice *dev, int target_type, const char *product_name);
void functionfs_close(struct FunctionFSDevice *dev);
// Sends (or, while a packet is in flight, stages) the newest input report.
// This and functionfs_send_event_packet()/functionfs_handle_aio() must all
// be called from the same thread (the daemon's main loop).
bool functionfs_send_input_report(struct FunctionFSDevice *dev, const uint8_t *data, size_t size);
// The eventfd that becomes readable when an endpoint transfer completes or
// the host enables the function; poll it and call functionfs_handle_aio() on
// POLLIN. -1 when not open.
int functionfs_aio_fd(const struct FunctionFSDevice *dev);
// Reaps completed transfers: submits the next staged IN packet, applies any
// host OUT report through apply_virtual_output() and queues the next read.
// Returns the DS4T_OUT_* bits that changed.
unsigned int functionfs_handle_aio(struct FunctionFSDevice *dev);
// Whether the host has enabled the function (FUNCTIONFS_ENABLE seen, no
// DISABLE since), and whether the gadget is up at all; safe from any thread.
bool functionfs_is_configured(const struct FunctionFSDevice *dev);
bool functionfs_is_open(const struct FunctionFSDevice *dev);
// Queues a packet that must reach the host in order and not be superseded by
// a newer report. It goes out before the pending input report. If the queue is
// full the oldest packet is dropped.
bool functionfs_send_event_packet(struct FunctionFSDevice *dev, const uint8_t *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif // FUNCTIONFS_BACKEND_H
