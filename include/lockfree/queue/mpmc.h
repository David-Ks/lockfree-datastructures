// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include <lockfree/detail/sequenced_slot.h>

#include <memory> // std::allocator

namespace lockfree
{

namespace queue
{

// Bounded multi-producer multi-consumer lock-free queue
// The implementation is based on Vyukov's bounded MPMC queue algorithm
template<typename T, typename Allocator = std::allocator<detail::sequenced_slot<T>>>
class mpmc_queue
{
public:
    using value_type = T;

    mpmc_queue(std::size_t capacity_, Allocator allocator = Allocator());
    ~mpmc_queue();

    mpmc_queue(const mpmc_queue&) = delete;
    mpmc_queue &operator=(const mpmc_queue&) = delete;

    template<typename... Args>
    bool emplace(Args&&... args) noexcept;
    bool push(const T& value) noexcept;
    bool push(T&& value) noexcept;
    bool pop(T& value) noexcept;

private:
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> read_id_;
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> write_id_;

    detail::sequenced_slot<T>* buffer_;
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

#include "mpmc_impl.h"
