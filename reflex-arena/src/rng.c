#include "rng.h"

// Simple Linear Congruential Generator
static uint32_t rng_state = 12345;

void rng_init(uint32_t seed) {
rng_state = seed;
}

uint32_t rng_get(void) {
// LCG: Xn+1 = (a * Xn + c) mod m
rng_state = (1103515245 * rng_state + 12345) & 0x7FFFFFFF;
return rng_state;
}

uint32_t rng_range(uint32_t min, uint32_t max) {
return min + (rng_get() % (max - min + 1));
}
