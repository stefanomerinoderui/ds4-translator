// Component tests for the FunctionFS IN path (src/functionfs-backend.c): the
// kernel-AIO submission and the staging between completions. A packet-mode
// pipe stands in for ep1 -- AIO on it completes inside io_submit() and still
// signals the eventfd, so the ordering logic runs exactly as on the gadget,
// one packet per read(). Bringing up a real gadget needs root and dummy_hcd;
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

// functionfs-backend.c calls back into the daemon for the OUT endpoint,
// which these tests never exercise.
extern "C" unsigned int apply_virtual_output(unsigned int, const struct ds4t_output *) { return 0; }

namespace {

using Packet = std::vector<uint8_t>;

class FunctionFsInTest : public ::testing::Test {
protected:
    void SetUp() override {
        ASSERT_EQ(0, pipe2(pipe_, O_DIRECT | O_NONBLOCK));
        std::memset(&dev_, 0, sizeof(dev_));
        dev_.ep0_fd = -1;
        dev_.ep_out_fd = -1;
        dev_.ep_in_fd = pipe_[1];
        dev_.device_open = true;
        dev_.configured = true;
        ASSERT_EQ(0, syscall(SYS_io_setup, 1, &dev_.in_ctx));
        dev_.in_eventfd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
        ASSERT_GE(dev_.in_eventfd, 0);
    }

    void TearDown() override {
        syscall(SYS_io_destroy, dev_.in_ctx);
        close(dev_.in_eventfd);
        close(pipe_[0]);
        close(pipe_[1]);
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
        for (int i = 0; i < 32 && dev_.in_flight; ++i) functionfs_handle_in_completion(&dev_);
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
    FunctionFSDevice dev_;
};

} // namespace

TEST_F(FunctionFsInTest, IdleEndpointSubmitsAtOnce) {
    ASSERT_TRUE(send_report(1));
    EXPECT_TRUE(dev_.in_flight);
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 1, 1 } }));
    drain();
    EXPECT_FALSE(dev_.in_flight);
    // Nothing staged: the next report goes straight out too.
    ASSERT_TRUE(send_report(2));
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 2, 2 } }));
}

TEST_F(FunctionFsInTest, EventsGoFirstAndOnlyTheNewestReportIsKept) {
    ASSERT_TRUE(send_report(1)); // in flight
    ASSERT_TRUE(send_report(2));
    ASSERT_TRUE(send_event(0xA));
    ASSERT_TRUE(send_report(3));
    ASSERT_TRUE(send_event(0xB));
    drain();
    EXPECT_EQ(received(), (std::vector<Packet>{ { 0x01, 1, 1 }, { 0x07, 0xA }, { 0x07, 0xB }, { 0x01, 3, 3 } }));
}

TEST_F(FunctionFsInTest, NothingIsSentWhileTheHostHasNotEnabledTheFunction) {
    dev_.configured = false;
    EXPECT_FALSE(send_report(1));
    EXPECT_FALSE(send_event(1));
    EXPECT_TRUE(received().empty());
}

TEST_F(FunctionFsInTest, FullEventQueueDropsTheOldest) {
    ASSERT_TRUE(send_report(0)); // in flight, so every event is staged
    for (uint8_t i = 0; i < FFS_EVENT_QUEUE_SIZE + 1; ++i) ASSERT_TRUE(send_event(i));
    drain();
    const auto got = received();
    ASSERT_EQ(got.size(), size_t(FFS_EVENT_QUEUE_SIZE) + 1);
    EXPECT_EQ(got[1], (Packet{ 0x07, 1 })); // event 0 was dropped
    EXPECT_EQ(got.back(), (Packet{ 0x07, FFS_EVENT_QUEUE_SIZE }));
}
