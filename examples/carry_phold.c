#include "../kvante.h"

int main(void) {
    KvVektor n1 = { .v = KvSplat16(0xA5A5A5A5A5A5A5A5ULL), .n = 0 };
    KvVektor n0 = { .v = KvSplat16(0x5A5A5A5A5A5A5A5AULL), .n = &n1 };
    DtermCarryWalk1024(&n0, 7, 1ULL);

    Kv1024 acc = DtermPhold2Stream1024(&n0.v, &n0.v + 1, n1.v, KvSplat16(~0ULL));
    return (int)(acc[0] & 0ULL);
}
