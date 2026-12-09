#include "../supercell.h"
#include <inttypes.h>
#include <stdio.h>

int main(void) {
    uint64_t w[16], v[16], f[16];
    for (unsigned i = 0; i < 16; ++i) {
        w[i] = UINT64_C(0xAAAAAAAAAAAAAAAA);
        v[i] = UINT64_C(0x5555555555555555);
        f[i] = i % 2 ? UINT64_C(0) : UINT64_C(0x00FF00FF00FF00FF);
    }
    for (unsigned i = 0; i < 16; ++i) {
        uint64_t p = supercell(w[i], v[i], f[i]);
        printf("%02u  %016" PRIX64 " -> %016" PRIX64 "\n", i, w[i], p);
        w[i] = p;
    }
    return 0;
}
