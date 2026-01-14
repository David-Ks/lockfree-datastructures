// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include "mpmc.h"

#include <cassert>

namespace lockfree
{

namespace queue
{

template<typename T, typename Allocator>
mpmc_queue<T, Allocator>::mpmc_queue(std::size_t capacity, Allocator allocator)
    : read_id_(0)
    , write_id_(0)
    , capacity_(capacity)
    , mask_(capacity_ - 1)
    , allocator_(allocator)
{
    // Due to the algorithm used, buffer_size must be a power of two.
    assert(capacity_ > 1 && ((capacity_ & mask_) == 0));

    buffer_ = allocator_.allocate(capacity_);

    for(int i = 0; i < capacity_; ++i)
    {
        new (&buffer_[i]) detail::sequenced_slot<T>();
        buffer_[i].sequence_.store(i, std::memory_order_relaxed);
    }
}

template<typename T, typename Allocator>
mpmc_queue<T, Allocator>::~mpmc_queue()
{
    for(int i = 0; i < capacity_; ++i)
    {
        buffer_[i].~sequenced_slot();
    }
    allocator_.deallocate(buffer_, capacity_);
}

template<typename T, typename Allocator>
template<typename... Args>
bool mpmc_queue<T, Allocator>::emplace(Args&&... args) noexcept
{
    static_assert(std::is_nothrow_constructible_v<T, Args&&...>, "T must be nothrow constructible");
    
    detail::sequenced_slot<T>* slot;
    auto write_pos = write_id_.load(std::memory_order_relaxed);
    while(true)
    {
        slot = &buffer_[write_pos & mask_];
        const auto seq = slot->sequence_.load(std::memory_order_acquire);
        const auto diff = (intptr_t)seq - (intptr_t)write_pos;
        if(diff == 0)
        {
            if(write_id_.compare_exchange_weak(write_pos, write_pos + 1, std::memory_order_relaxed))
            {
                break;
            }
        }
        else if(diff < 0)
        {
            return false;
        }
        else
        {
            write_pos = write_id_.load(std::memory_order_relaxed);
        }
    }
    slot->construct(std::forward<Args>(args)...);
    slot->sequence_.store(write_pos + 1, std::memory_order_release);
    return true;
}

template<typename T, typename Allocator>
bool mpmc_queue<T, Allocator>::push(const T& value) noexcept
{
    return emplace(value);
}

template<typename T, typename Allocator>
bool mpmc_queue<T, Allocator>::push(T&& value) noexcept
{
    return emplace(value);
}

template<typename T, typename Allocator>
bool mpmc_queue<T, Allocator>::pop(T& value) noexcept
{
    static_assert(std::is_nothrow_move_assignable_v<T>, "T must be nothrow move assignable");
    
    detail::sequenced_slot<T>* slot;
    auto read_pos = read_id_.load(std::memory_order_relaxed);
    while(true)
    {
        slot = &buffer_[read_pos & mask_];
        const auto seq = slot->sequence_.load(std::memory_order_acquire);
        const auto diff = (intptr_t)seq - (intptr_t)(read_pos + 1);
        if(diff == 0)
        {
            if(read_id_.compare_exchange_weak(read_pos, read_pos + 1, std::memory_order_relaxed))
            {
                break;
            }
        }
        else if(diff < 0)
        {
            return false;
        }
        else
        {
            read_pos = read_id_.load(std::memory_order_relaxed);
        }
    }
    value = slot->move();
    slot->destroy();
    slot->sequence_.store(read_pos + mask_ + 1, std::memory_order_release);
    return true;
}

} // namespace queue

} // namespace lockfree
