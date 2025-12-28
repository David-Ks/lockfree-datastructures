#pragma once

#include <cstddef>
#include <vector>
#include <atomic>
#include <new>
#include <bit>

constexpr std::size_t CACHE_LINE_SIZE = std::hardware_destructive_interference_size;

template<typename T>
class spsc_queue
{
public:
    using value_type = T;

    spsc_queue(std::size_t size);
    bool push(const T& value);
    bool pop(T& value);

private:
    alignas(CACHE_LINE_SIZE) std::atomic<std::size_t> read_id_;
    alignas(CACHE_LINE_SIZE) std::size_t cached_read_id_;
    alignas(CACHE_LINE_SIZE) std::atomic<std::size_t> write_id_;
    alignas(CACHE_LINE_SIZE) std::size_t cached_write_id_;
    std::vector<T> buffer_;
    std::size_t mask_;
};

#include "spsc_impl.h"
