#include <gtest/gtest.h>

#include "seed/ring_buffer.hpp"

namespace {

template <std::size_t Capacity>
concept ValidRingBuffer = requires { typename seed::RingBuffer<int, Capacity>; };

static_assert(!ValidRingBuffer<0>);
static_assert(ValidRingBuffer<1>);
static_assert(noexcept(std::declval<seed::RingBuffer<int, 1>&>().push(1)));
static_assert(noexcept(std::declval<seed::RingBuffer<int, 1>&>().pop()));

// @verifies REQ-001
TEST(RingBufferTest, PreservesFifoOrderAndWrapAround) {
  seed::RingBuffer<int, 3> buffer;

  EXPECT_EQ(buffer.capacity(), 3U);
  EXPECT_TRUE(buffer.empty());
  EXPECT_FALSE(buffer.full());

  EXPECT_TRUE(buffer.push(10));
  EXPECT_TRUE(buffer.push(20));
  EXPECT_TRUE(buffer.push(30));
  EXPECT_EQ(buffer.size(), 3U);
  EXPECT_TRUE(buffer.full());

  EXPECT_EQ(buffer.pop(), 10);
  EXPECT_EQ(buffer.pop(), 20);
  EXPECT_EQ(buffer.size(), 1U);

  EXPECT_TRUE(buffer.push(40));
  EXPECT_TRUE(buffer.push(50));
  EXPECT_EQ(buffer.size(), 3U);

  EXPECT_EQ(buffer.pop(), 30);
  EXPECT_EQ(buffer.pop(), 40);
  EXPECT_EQ(buffer.pop(), 50);
  EXPECT_TRUE(buffer.empty());
}

// @verifies REQ-002
TEST(RingBufferTest, RejectsPushWhenFullWithoutDataLoss) {
  seed::RingBuffer<int, 2> buffer;

  EXPECT_TRUE(buffer.push(1));
  EXPECT_TRUE(buffer.push(2));
  EXPECT_FALSE(buffer.push(3));
  EXPECT_EQ(buffer.size(), 2U);

  EXPECT_EQ(buffer.pop(), 1);
  EXPECT_EQ(buffer.pop(), 2);
}

// @verifies REQ-003
TEST(RingBufferTest, PopOnEmptyReturnsNulloptSafely) {
  seed::RingBuffer<int, 2> buffer;

  EXPECT_EQ(buffer.pop(), std::nullopt);

  EXPECT_TRUE(buffer.push(42));
  EXPECT_EQ(buffer.pop(), 42);
  EXPECT_EQ(buffer.pop(), std::nullopt);

  EXPECT_TRUE(buffer.push(7));
  EXPECT_EQ(buffer.pop(), 7);
}

}  // namespace
