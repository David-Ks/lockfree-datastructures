// Copyright (c) 2026, David Kostandyan. All rights reserved.

#pragma once

#include <cstddef>

namespace lockfree
{

namespace config
{

#if defined(__cpp_lib_hardware_interference_size)
inline const std::size_t CACHE_LINE_SIZE = std::hardware_destructive_interference_size;
#else
inline constexpr std::size_t CACHE_LINE_SIZE = 64;
#endif

// Align to avoid false sharing between adjacent slots
inline const bool IS_ALIGN_BUFFER_BY_CACHE_LINE = false;

} // namespace config

} // namespace lockfree
