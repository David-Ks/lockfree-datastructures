#pragma once

constexpr std::size_t WARMUP_ITERS = 1'000'000;
constexpr std::size_t ITERS        = 5'000'000;
constexpr std::size_t QUEUE_SIZE   = 1'024;

namespace
{

template<typename T>
void producer(T& queue)
{
    pin_to_core(2);
    typename T::value_type msg;

#ifdef USE_WARMAP
    for(std::size_t i = 0; i < WARMUP_ITERS; ++i)
    {
        while(!queue.push(msg)) {}
    }
#endif
    for(std::size_t i = 0; i < ITERS; ++i)
    {
        msg = rdtscp();
        while(!queue.push(msg)) {}
    }
}

template<typename T>
void consumer(T& queue, std::vector<uint64_t>& latencies)
{
    pin_to_core(3);
    typename T::value_type msg = 0;

#ifdef USE_WARMAP
    for(std::size_t i = 0; i < WARMUP_ITERS; ++i)
    {
        while(!queue.pop(msg)) {}
    }
#endif

    for(std::size_t i = 0; i < ITERS; ++i)
    {
        while(!queue.pop(msg)) {}
        latencies[i] = rdtscp() - msg;
    }
}

} // namespace

template<typename T>
void bench()
{
    T queue(QUEUE_SIZE);
    std::vector<uint64_t> latencies(ITERS);

    std::thread producer_thread(producer<T>, std::ref(queue));
    consumer(queue, latencies);
    producer_thread.join();

    std::sort(latencies.begin(), latencies.end());

    const auto cpu_freq = get_cpu_freq();
    const auto p50 = latencies[ITERS * 50 / 100];
    const auto p99 = latencies[ITERS * 99 / 100];
    const auto p999 = latencies[ITERS * 999 / 1000];
    const auto max = latencies.back();

    std::cout << "p50  : " << p50  << " cycles,\ttime : " << p50 * 1e6 / cpu_freq << " µs\n"
              << "p99  : " << p99  << " cycles,\ttime : " << p99 * 1e6 / cpu_freq << " µs\n"
              << "p99.9: " << p999 << " cycles,\ttime : " << p999 * 1e6 / cpu_freq << " µs\n"
              << "max  : " << max  << " cycles,\ttime : " << max * 1e6 / cpu_freq << " µs\n";
}
