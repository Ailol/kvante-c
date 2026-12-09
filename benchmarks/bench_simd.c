#include "../kvante.h"

#if defined(__x86_64__)
KVI __UINT64_TYPE__ KvTsc(void) {
    __UINT32_TYPE__ lo, hi;
    __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
    return ((__UINT64_TYPE__)hi << 32) | lo;
}
#else
KVI __UINT64_TYPE__ KvTsc(void) { return 0; }
#endif

int main(void) {
    KvLet(a, KvSplat16(0x0123456789ABCDEFULL));
    KvLet(b, KvSplat16(0xFEDCBA9876543210ULL));
    KvLet(k, KvSplat16(~0ULL));
    KvHot3 ha = DtermAsk3(a), hb = DtermAsk3(b), hk = DtermAsk3(k);

    Kv4096 carrier = {0};
    __UINT64_TYPE__ t0 = KvTsc();
    for (__UINT64_TYPE__ i = 0; i < 1000000ULL; ++i) {
        Kv1024 x = DtermWave1024(ha, hb, (__UINT8_TYPE__)(i & 63));
        Kv1024 y = DtermDelta1024(ha, hb, hk);
        carrier = DtermBop1080(carrier, 13);
        (*ha)[0] ^= (x[0] ^ y[0] ^ carrier[0]);
    }
    __UINT64_TYPE__ cycles = KvTsc() - t0;
    return (int)((cycles ^ (*ha)[0]) & 0ULL);
}
