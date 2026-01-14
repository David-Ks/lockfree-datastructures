// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include <lockfree/config.h>
#include "slot_base.h"

namespace lockfree
{

namespace detail
{

// Slot is used to manage the lifetime of elements
// Align to avoid false sharing between adjacent slots
template<typename T, bool IsAligned>
class slot_impl : public slot_base<IsAligned>
{
public:
    slot_impl() noexcept;
    ~slot_impl() noexcept;
    
    template<typename... Args>
    void construct(Args&&... args) noexcept;
    void destroy() noexcept;
    T&& move() noexcept;
    
private:
    alignas(T) std::byte storage_[sizeof(T)];
};

template<typename T>
class slot : public slot_impl<T, config::IS_ALIGN_BUFFER_BY_CACHE_LINE> {};

} // namespace detail

} // namespace lockfree

#include "slot_impl.h"
