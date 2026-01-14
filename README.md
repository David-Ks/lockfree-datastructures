# Lock-Free Queues

Header-only C++ implementation of wait-free **SPSC** (single-producer, single-consumer) and **MPMC** (multi-producer, multi-consumer) queues.

- **SPSCQueue**: single producer, single consumer wait-free queue using a fixed-size ring buffer.
- **MPMCQueue**: multi-producer, multi-consumer lock-free queue based on Vyukov's bounded MPMC algorithm.

## Installation

Simply include the `include/` folder in your project:

```cpp
#include <lockfree/queue/spsc.h>
#include <lockfree/queue/mpmc.h>
