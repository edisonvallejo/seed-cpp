#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>

namespace seed {

// Fixed-capacity FIFO circular buffer (zero heap allocation).
// @req REQ-001
template <typename T, std::size_t Capacity>
  requires(Capacity > 0)
class RingBuffer {
 public:
  // @req REQ-001, REQ-002
  [[nodiscard]] bool push(T value) noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (full()) {
      return false;
    }
    slot(tail_).emplace(std::move(value));
    tail_ = (tail_ + 1) % Capacity;
    ++size_;
    return true;
  }

  // @req REQ-001, REQ-003
  std::optional<T> pop() noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (empty()) {
      return std::nullopt;
    }
    auto& entry = slot(head_);
    std::optional<T> item = std::move(entry);
    entry.reset();
    head_ = (head_ + 1) % Capacity;
    --size_;
    return item;
  }

  [[nodiscard]] std::size_t size() const noexcept { return size_; }
  [[nodiscard]] constexpr std::size_t capacity() const noexcept { return Capacity; }
  [[nodiscard]] bool empty() const noexcept { return size_ == 0; }
  [[nodiscard]] bool full() const noexcept { return size_ == Capacity; }

 private:
  // Single audited bounds boundary: head_ and tail_ are always < Capacity (modulo Capacity).
  std::optional<T>& slot(std::size_t index) noexcept {
    assert(index < Capacity);
    return storage_[index];  // NOLINT(cppcoreguidelines-pro-bounds-*)
  }

  std::array<std::optional<T>, Capacity> storage_{};
  std::size_t head_{0};
  std::size_t tail_{0};
  std::size_t size_{0};
};

}  // namespace seed
