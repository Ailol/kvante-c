#include "kvante.h"

int main(void) {
    KvLet(a, KvSplat16(0xAAAAAAAAAAAAAAAAULL));
    KvLet(b, KvSplat16(0x0F0F0F0F0F0F0F0FULL));
    KvLet(k, KvSplat16(~0ULL));

    KvHot3 ha = DtermAsk3(a), hb = DtermAsk3(b), hk = DtermAsk3(k);
    Kv1024 w = DtermWave1024(ha, hb, 7);
    Kv1024 d = DtermDelta1024(ha, hb, hk);
    return (int)((w[0] ^ d[0]) & 1ULL);
}
