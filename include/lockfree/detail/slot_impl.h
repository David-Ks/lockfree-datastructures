// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include "slot.h"

#include <type_traits>
#include <utility> // std::forward

namespace lockfree
{

namespace detail
{

template<typename T, bool IsAligned>
slot_impl<T, IsAligned>::slot_impl() noexcept
{
    if constexpr (IsAligned)
    {
        static_assert(alignof(slot_impl<T, IsAligned>) == config::CACHE_LINE_SIZE, 
                      "Alignment of slot<T> must be equal to cache line size to prevent false sharing");
        static_assert(sizeof(slot_impl<T, IsAligned>) % config::CACHE_LINE_SIZE == 0,
                      "Size of slot<T> must be a multiple of cache line size to prevent false sharing between adjacent slots");
    }
}

template<typename T, bool IsAligned>
slot_impl<T, IsAligned>::~slot_impl() noexcept
{
    destroy();
}

template<typename T, bool IsAligned>
template<typename... Args>
void slot_impl<T, IsAligned>::construct(Args&&... args) noexcept
{
    static_assert(std::is_nothrow_constructible_v<T, Args&&...>, "T must be nothrow constructible");
    new (&storage_) T(std::forward<Args>(args)...);    
}

template<typename T, bool IsAligned>
void slot_impl<T, IsAligned>::destroy() noexcept
{
    static_assert(std::is_nothrow_destructible_v<T>, "T must be nothrow destructible");
    reinterpret_cast<T*>(&storage_)->~T();
}

template<typename T, bool IsAligned>
T&& slot_impl<T, IsAligned>::move() noexcept
{
    return reinterpret_cast<T&&>(storage_);
}

} // namespace detail

} // namespace lockfree
