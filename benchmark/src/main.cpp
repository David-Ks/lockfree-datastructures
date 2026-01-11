#include "include/lockfree/queue/spsc.h"
#include "benchmark/include/bench.h"

#include <boost/lockfree/spsc_queue.hpp>

int main()
{
    bench<lockfree::queue::spsc_queue<uint64_t>>();

    // std::cout << "boost lockfree spsc_queue: " << std::endl;
    // bench<boost::lockfree::spsc_queue<uint64_t>>();
    return 0;
}
