#include <lockfree/queue/spsc.h>
#include <lockfree/queue/mpmc.h>
#include "bench.h"

int main()
{
    bench<lockfree::queue::spsc_queue<uint64_t>>();
    return 0;
}
