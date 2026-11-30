// Component tests for the FunctionFS data endpoints (src/functionfs-backend.c):
// the kernel-AIO submissions, the IN staging between completions and the OUT
// read that is kept queued. Packet-mode pipes stand in for ep1 and ep2 -- AIO
// on them completes inside io_submit() and still signals the eventfd, so the
// logic runs exactly as on the gadget, one packet per read(). Unlike the
// gadget, an empty pipe fails the read with EAGAIN at once, which exercises
// the error path. Bringing up a real gadget needs root and dummy_hcd;
// tests/kernel/test-hotswap.sh covers that.
#include <gtest/gtest.h>

#include <cstring>
#include <vector>

#include <fcntl.h>
#include <linux/aio_abi.h>
#include <sys/eventfd.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "functionfs-backend.h"
#include "../kernel/ds4t-translate.h"

namespace {

// Every host OUT report the backend handed to the daemon.
struct AppliedOutput {
    unsigned int found;
    ds4t_output req;
};
std::vector<AppliedOutput> g_applied;

} // namespace

// The daemon's side of the OUT endpoint: records the call, reports every
// field it was given as changed.
extern "C" unsigned int apply_virtual_output(unsigned int found, const struct ds4t_output *req) {
    g_applied.push_back({ found, *req });
    return found;
}

namespace {

using Packet = std::vector<uint8_t>;

class FunctionFsAioTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_applied.clear();
        ASSERT_EQ(0, pipe2(pipe_, O_DIRECT | O_NONBLOCK));
        ASSERT_EQ(0, pipe2(out_pipe_, O_DIRECT | O_NONBLOCK));
        std::memset(&dev_, 0, sizeof(dev_));
        dev_.ep0_fd = -1;
        dev_.ep_out_fd = out_pipe_[0];
        dev_.ep_in_fd = pipe_[1];
        dev_.device_open = true;
        dev_.configured = true;
        dev_.target_type = FFS_TARGET_DS4;
        dev_.out_parked = true; // as functionfs_init leaves it: wait for an enable
        ASSERT_EQ(0, syscall(SYS_io_setup, 2, &dev_.aio_ctx));
        dev_.aio_eventfd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
        ASSERT_GE(dev_.aio_eventfd, 0);
    }

    void TearDown() override {
        syscall(SYS_io_destroy, dev_.aio_ctx);
        close(dev_.aio_eventfd);
        for (int fd : { pipe_[0], pipe_[1], out_pipe_[0], out_pipe_[1] }) close(fd);
    }

    // Everything the "host" has received so far, one packet per entry.
    std::vector<Packet> received() {
        std::vector<Packet> out;
        uint8_t buf[FFS_PACKET_MAX];
        ssize_t n;
        while ((n = read(pipe_[0], buf, sizeof(buf))) > 0) out.emplace_back(buf, buf + n);
        return out;
    }

    // Completes in-flight transfers until nothing more is staged.
    void drain() {
        for (int i = 0; i < 32 && dev_.in_flight; ++i) functionfs_handle_aio(&dev_);
    }

    // What the ep0 thread does on FUNCTIONFS_ENABLE.
    void host_enables() { dev_.enable_gen++; }

    // A host->device OUT report: DS4 report 0x05 with rumble and light bar.
    void host_writes_ds4_output(uint8_t left, uint8_t right) {
        uint8_t r[32] = { 0x05, 0x03, 0, 0, right, left, 10, 20, 30 };
        ASSERT_EQ(ssize_t(sizeof(r)), write(out_pipe_[1], r, sizeof(r)));
    }

    bool send_report(uint8_t tag) {
        const uint8_t r[3] = { 0x01, tag, tag };
        return functionfs_send_input_report(&dev_, r, sizeof(r));
    }
    bool send_event(uint8_t tag) {
        const uint8_t e[2] = { 0x07, tag };
        return functionfs_send_event_packet(&dev_, e, sizeof(e));
    }

    int pipe_[2] = { -1, -1 };
    int out_pipe_[2] = { -1, -1 };
    FunctionFSDevice dev_;
};

} // namespace

TEST_F(FunctionFsAioTest, IdleEndpointSubmitsAtOnce) {
    ASSERT_TRUE(send_report(1));
    EXPECT_TRUE(dev_.in_flight);
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 1, 1 } }));
    drain();
    EXPECT_FALSE(dev_.in_flight);
    // Nothing staged: the next report goes straight out too.
    ASSERT_TRUE(send_report(2));
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 2, 2 } }));
}

TEST_F(FunctionFsAioTest, EventsGoFirstAndOnlyTheNewestReportIsKept) {
    ASSERT_TRUE(send_report(1)); // in flight
    ASSERT_TRUE(send_report(2));
    ASSERT_TRUE(send_event(0xA));
    ASSERT_TRUE(send_report(3));
    ASSERT_TRUE(send_event(0xB));
    drain();
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 1, 1 }, { 0x07, 0xA }, { 0x07, 0xB }, { 0x01, 3, 3 } }));
}

TEST_F(FunctionFsAioTest, NothingIsSentWhileTheHostHasNotEnabledTheFunction) {
    dev_.configured = false;
    EXPECT_FALSE(send_report(1));
    EXPECT_FALSE(send_event(1));
    EXPECT_TRUE(received().empty());
}

TEST_F(FunctionFsAioTest, FullEventQueueDropsTheOldest) {
    ASSERT_TRUE(send_report(0)); // in flight, so every event is staged
    for (uint8_t i = 0; i < FFS_EVENT_QUEUE_SIZE + 1; ++i) ASSERT_TRUE(send_event(i));
    drain();
    const auto got = received();
    ASSERT_EQ(got.size(), size_t(FFS_EVENT_QUEUE_SIZE) + 1);
    EXPECT_EQ(got[1], (Packet{ 0x07, 1 })); // event 0 was dropped
    EXPECT_EQ(got.back(), (Packet{ 0x07, FFS_EVENT_QUEUE_SIZE }));
}

TEST_F(FunctionFsAioTest, NothingIsReadBeforeTheHostEnablesTheFunction) {
    host_writes_ds4_output(1, 2);
    EXPECT_EQ(0u, functionfs_handle_aio(&dev_));
    EXPECT_FALSE(dev_.out_flight);
    EXPECT_TRUE(g_applied.empty());
}

TEST_F(FunctionFsAioTest, HostOutReportIsAppliedOnTheCallersThread) {
    host_writes_ds4_output(200, 100);
    host_enables();
    // Submitted here; the pipe completes the read at once.
    EXPECT_EQ(0u, functionfs_handle_aio(&dev_));
    ASSERT_TRUE(dev_.out_flight);
    const unsigned int changed = functionfs_handle_aio(&dev_);
    EXPECT_EQ(changed, unsigned(DS4T_OUT_RUMBLE | DS4T_OUT_LED));
    ASSERT_EQ(1u, g_applied.size());
    EXPECT_EQ(200, g_applied[0].req.motor_left);
    EXPECT_EQ(100, g_applied[0].req.motor_right);
    EXPECT_EQ(10, g_applied[0].req.red);
    EXPECT_EQ(30, g_applied[0].req.blue);
}

TEST_F(FunctionFsAioTest, FailedReadWaitsForTheNextEnable) {
    host_enables();
    functionfs_handle_aio(&dev_); // empty pipe: the read fails with EAGAIN
    functionfs_handle_aio(&dev_); // reaped; not resubmitted
    EXPECT_FALSE(dev_.out_flight);
    EXPECT_TRUE(dev_.out_parked);

    host_writes_ds4_output(1, 2);
    functionfs_handle_aio(&dev_);
    EXPECT_FALSE(dev_.out_flight);
    EXPECT_TRUE(g_applied.empty());

    host_enables();
    functionfs_handle_aio(&dev_);
    functionfs_handle_aio(&dev_);
    ASSERT_EQ(1u, g_applied.size());
    EXPECT_EQ(1, g_applied[0].req.motor_left);
}

TEST_F(FunctionFsAioTest, XboxRumbleIsDecoded) {
    dev_.target_type = FFS_TARGET_XBOX360;
    const uint8_t r[8] = { 0x00, 0x08, 0x00, 0xC0, 0x40, 0, 0, 0 };
    ASSERT_EQ(ssize_t(sizeof(r)), write(out_pipe_[1], r, sizeof(r)));
    host_enables();
    functionfs_handle_aio(&dev_);
    EXPECT_EQ(unsigned(DS4T_OUT_RUMBLE), functionfs_handle_aio(&dev_));
    ASSERT_EQ(1u, g_applied.size());
    EXPECT_EQ(0xC0, g_applied[0].req.motor_left);
    EXPECT_EQ(0x40, g_applied[0].req.motor_right);
}
