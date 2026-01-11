g++-12 -O3 -march=native -DNDEBUG -pthread -std=c++20 -I. ./benchmark/src/main.cpp -o bench
# taskset -c 2,3 ./bench
perf stat -e cache-misses,cache-references ./bench