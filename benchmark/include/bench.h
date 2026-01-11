#pragma once

#include <x86intrin.h>
#include <algorithm>
#include <iostream>
#include <sched.h>
#include <vector>
#include <thread>

// #define USE_WARMAP

namespace
{

void pin_to_core(int core_id)
{
    cpu_set_t cpu_set;
    CPU_ZERO(&cpu_set);
    CPU_SET(core_id, &cpu_set);
    pthread_setaffinity_np(pthread_self(), sizeof(cpu_set), &cpu_set);
}

inline uint64_t rdtscp()
{
    unsigned aux;
    return __rdtscp(&aux);
}

double get_cpu_freq()
{
    uint64_t t1 = rdtscp();
    struct timespec ts = {1, 0}; // 1 секунда
    nanosleep(&ts, NULL);
    return rdtscp() - t1;
}

template<typename T>
void producer(T& queue);

template<typename T>
void consumer(T& queue, std::vector<uint64_t>& latencies);

} // namespace

template<typename T>
void bench();

#include "bench_impl.h"
