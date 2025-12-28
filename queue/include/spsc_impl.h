#pragma once

template<typename T>
spsc_queue<T>::spsc_queue(std::size_t size)
    : read_id_(0)
    , cached_read_id_(0)
    , write_id_(0)
    , cached_write_id_(0)
    , buffer_(std::bit_ceil(size))
    , mask_(buffer_.size() - 1)
{
}

template<typename T>
bool spsc_queue<T>::push(const T& value)
{
    const auto write_id = write_id_.load(std::memory_order_relaxed);
    const auto next_write_id = write_id + 1;

    if(next_write_id == cached_read_id_)
    {
        cached_read_id_ = read_id_.load(std::memory_order_acquire);
        if(next_write_id == cached_read_id_)
        {
            return false;
        }
    }

    buffer_[write_id & mask_] = value;
    write_id_.store(next_write_id, std::memory_order_release);
    return true;
}

template<typename T>
bool spsc_queue<T>::pop(T& value)
{
    const auto read_id = read_id_.load(std::memory_order_relaxed);

    if(read_id == cached_write_id_)
    {
        cached_write_id_ = write_id_.load(std::memory_order_acquire);
        if(read_id == cached_write_id_)
        {
            return false;
        }
    }

    value = buffer_[read_id & mask_];
    read_id_.store(read_id + 1, std::memory_order_release);
    return true;
}
