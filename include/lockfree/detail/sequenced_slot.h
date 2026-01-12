#pragma once

#include "include/lockfree/config.h"
#include "slot.h"

#include <atomic>

namespace lockfree
{

namespace detail
{

// Use this to manage lifetime, with vector we can't
template<typename T>
class sequenced_slot : public slot_impl<T, true>
{
public:
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> sequence_ = {0};
};

} // namespace detail

} // namespace lockfree

#include "slot_impl.h"
