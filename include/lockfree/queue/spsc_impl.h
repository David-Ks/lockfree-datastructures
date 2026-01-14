// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include "spsc.h"

#include <cassert>
#include <utility> // std::forward
#include <bit> // std::bit_ceil

namespace lockfree
{

namespace queue
{

template<typename T, typename Allocator>
spsc_queue<T, Allocator>::spsc_queue(std::size_t capacity, Allocator allocator)
    : read_id_(0)
    , cached_read_id_(0)
    , write_id_(0)
    , cached_write_id_(0)
    , capacity_(std::bit_ceil(capacity))
    , mask_(capacity_ - 1)
    , allocator_(allocator)
{
    // Due to the algorithm used, buffer_size must be a power of two.
    assert(capacity_ > 1 && ((capacity_ & mask_) == 0));

    buffer_ = allocator_.allocate(capacity);
    for(int i = 0; i < capacity; ++i)
    {
        new (&buffer_[i]) detail::slot<T>();
    }
}

template<typename T, typename Allocator>
spsc_queue<T, Allocator>::~spsc_queue()
{
    for(int i = 0; i < capacity_; ++i)
    {
        buffer_[i].~slot();
    }
    allocator_.deallocate(buffer_, capacity_);
}

template<typename T, typename Allocator>
template<typename... Args>
bool spsc_queue<T, Allocator>::emplace(Args&&... args) noexcept
{
    static_assert(std::is_nothrow_constructible_v<T, Args&&...>, "T must be nothrow constructible");
    const auto write_pos = write_id_.load(std::memory_order_relaxed);
    const auto next_write_pos = write_pos + 1;

    if(next_write_pos == cached_read_id_)
    {
        cached_read_id_ = read_id_.load(std::memory_order_acquire);
        if(next_write_pos == cached_read_id_)
        {
            return false;
        }
    }

    buffer_[write_pos & mask_].construct(std::forward<Args>(args)...);
    write_id_.store(next_write_pos, std::memory_order_release);
    return true;
}

template<typename T, typename Allocator>
bool spsc_queue<T, Allocator>::push(const T& value) noexcept
{
    return emplace(value);
}

template<typename T, typename Allocator>
bool spsc_queue<T, Allocator>::push(T&& value) noexcept
{
    return emplace(std::forward<T>(value));
}

template<typename T, typename Allocator>
bool spsc_queue<T, Allocator>::pop(T& value) noexcept
{
    static_assert(std::is_nothrow_move_assignable_v<T>, "T must be nothrow move assignable");
    const auto read_pos = read_id_.load(std::memory_order_relaxed);

    if(read_pos == cached_write_id_)
    {
        cached_write_id_ = write_id_.load(std::memory_order_acquire);
        if(read_pos == cached_write_id_)
        {
            return false;
        }
    }

    value = buffer_[read_pos & mask_].move();
    buffer_[read_pos & mask_].destroy();
    read_id_.store(read_pos + 1, std::memory_order_release);
    return true;
}

} // namespace queue

} // namespace lockfree
