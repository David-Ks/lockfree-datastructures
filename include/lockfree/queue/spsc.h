#pragma once

#include "include/lockfree/detail/slot.h"
#include "include/lockfree/config.h"

#include <type_traits>
#include <cstddef>
#include <atomic>
#include <memory> // std::allocator
#include <utility> // std::forward
#include <new> // std::hardware_destructive_interference_size
#include <bit> // std::bit_ceil

namespace lockfree
{

namespace queue
{

template<typename T, typename Allocator = std::allocator<detail::slot<T>>>
class spsc_queue
{
public:
    using value_type = T;

    spsc_queue(std::size_t size, Allocator allocator = Allocator());
    ~spsc_queue();

    template<typename... Args>
    bool emplace(Args&&... args) noexcept;
    bool push(const T& value) noexcept;
    bool push(T&& value) noexcept;
    bool pop(T& value) noexcept;

private:
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> read_id_;
    alignas(config::CACHE_LINE_SIZE) std::size_t cached_read_id_;
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> write_id_;
    alignas(config::CACHE_LINE_SIZE) std::size_t cached_write_id_;
    detail::slot<T> *buffer_;
    std::size_t capacity_;
    std::size_t mask_;

#if defined(__has_cpp_attribute) && __has_cpp_attribute(no_unique_address)
    Allocator allocator_ [[no_unique_address]];
#else
    Allocator allocator_;
#endif
};

} // namespace queue

} // namespace lockfree

#include "spsc_impl.h"
