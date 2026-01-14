// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include <lockfree/config.h>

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

} // namespace detail

} // namespace lockfree
