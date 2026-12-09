#include "../supercell.h"
#include <inttypes.h>
#include <stdio.h>

static uint64_t next(uint64_t *s) {
    *s ^= *s << 13;
    *s ^= *s >> 7;
    *s ^= *s << 17;
    return *s;
}

static int verify(uint64_t w, uint64_t v, uint64_t f) {
    uint64_t p = supercell(w, v, f), e = (w ^ v) & f;
    return p == ((w & ~f) | (v & f)) &&
           ((p ^ w) & ~f) == 0 && ((p ^ v) & f) == 0 &&
           (p ^ e) == w && supercell(p, v, f) == p;
}

int main(void) {
    unsigned count = 0, mismatches = 0;
    for (uint64_t w = 0; w < 16; ++w)
        for (uint64_t v = 0; v < 16; ++v)
            for (uint64_t f = 0; f < 16; ++f) {
                if (!verify(w, v, f)) return 1;
                ++count;
                if (w < 2 && v < 2 && f < 2 &&
                    supercell(w, v, f) != (w ^ (v & f))) ++mismatches;
            }
    uint64_t s = UINT64_C(0x9E3779B97F4A7C15);
    for (unsigned i = 0; i < 65536; ++i) {
        uint64_t w = next(&s), v = next(&s), f = next(&s);
        if (!verify(w, v, f) || !verify(w, v, 0) || !verify(w, v, UINT64_MAX)) return 1;
        count += 3;
    }
    if (mismatches != 2) return 1;
    printf("PASS %u cases; removing XOR fails %u/8 Boolean inputs\n", count, mismatches);
    return 0;
}
