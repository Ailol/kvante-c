#include "../kvante.h"

int main(void) {
    KvLet(a, KvSplat16(0xAAAAAAAAAAAAAAAAULL));
    KvLet(b, KvSplat16(0x5555555555555555ULL));
    KvLet(k, KvSplat16(~0ULL));

    KvHot3 ha = DtermAsk3(a), hb = DtermAsk3(b), hk = DtermAsk3(k);
    Kv1024 r0 = DtermBop1080(DtermEksek3(ha), 0);
    if (r0[0] != 0xAAAAAAAAAAAAAAAAULL) return 1;

    Kv1024 d = DtermDelta1024(ha, hb, hk);
    Kv1024 n = DtermNitUnion1024(ha, hb, hk);
    Kv1024 w = DtermWave1024(ha, hb, 0);
    if (d[0] != ~0ULL || n[15] != ~0ULL || w[0] != ~0ULL) return 2;

    __UINT8_TYPE__ nat[24], wat[16];
    if (DtermKvcEmitDual(nat, wat, KvOpWave) != 0x0611) return 3;
    return 0;
}
