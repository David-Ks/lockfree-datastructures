#pragma once

#include "include/lockfree/config.h"

#include <type_traits>
#include <utility> // std::forward

namespace lockfree
{

namespace detail
{

template<bool IsAligned>
class slot_base;

template<>
class slot_base<false> {};

template<>
class alignas(config::CACHE_LINE_SIZE) slot_base<true> {};

// Use this to manage lifetime, with vector we can't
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
