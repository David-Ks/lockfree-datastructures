#include "../include/bench.h"
#include "../../queue/include/spsc.h"

#include <boost/lockfree/spsc_queue.hpp>

int main()
{
    std::cout << "Custom queue: " << std::endl;
    bench<spsc_queue<uint64_t>>();

    // std::cout << "boost lockfree spsc_queue: " << std::endl;
    // bench<boost::lockfree::spsc_queue<uint64_t>>();
    return 0;
}
