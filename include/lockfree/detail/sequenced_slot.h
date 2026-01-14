// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include <lockfree/config.h>
#include "slot.h"

#include <atomic>

namespace lockfree
{

namespace detail
{

template<typename T>
class sequenced_slot : public slot_impl<T, true>
{
public:
    alignas(config::CACHE_LINE_SIZE) std::atomic<std::size_t> sequence_ = {0};
};

} // namespace detail

} // namespace lockfree

#include "slot_impl.h"
