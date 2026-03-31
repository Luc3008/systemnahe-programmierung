#ifndef RNG_H
#define RNG_H

#include <stdint.h>

void rng_init(uint32_t seed);
uint32_t rng_get(void);
uint32_t rng_range(uint32_t min, uint32_t max);

#endif
