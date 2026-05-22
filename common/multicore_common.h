#ifndef MULTICORE_COMMON_H
#define MULTICORE_COMMON_H

#include <stdint.h>

void multicore_release_cpu(uint8_t cpu_id, uint32_t start_addr);

#endif
