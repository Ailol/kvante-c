#ifndef NANO_SUPERCELL_H
#define NANO_SUPERCELL_H
#include <stdint.h>

static inline uint64_t supercell(uint64_t w, uint64_t v, uint64_t f) { return w ^ ((w ^ v) & f); }

#endif
