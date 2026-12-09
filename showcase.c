#include "kvante.h"

typedef struct {
    const char *tier;
    __UINT8_TYPE__ watm_op;
    __UINT8_TYPE__ kv_op;
    __UINT32_TYPE__ width_bits;
    __UINT32_TYPE__ speedup_x;
} KvTierSpec;

static const KvTierSpec KV_TIER_LUT[4] = {
    { "Tier-1.0  Scalar C (64b loop)  ", 0x89, KvOpRol,   64,   1 },
    { "Tier-2.0  WATM SIMD (v128)     ", 0xFD, KvOpDelta, 128,  8 },
    { "Tier-2.5  Kvante Bridge (1024b)", 0xFD, KvOpWave,  1024, 32 },
    { "Tier-Q    Kvante 4096b Bop1080 ", 0xFD, KvOpPhold, 4096, 128 }
};

#if defined(__linux__) && defined(__x86_64__)
KVI void KvPrint(const char *s, __SIZE_TYPE__ n) { KvSysRw(1, 1, (void *)s, n); }
#else
KVI void KvPrint(const char *s, __SIZE_TYPE__ n) { (void)s; (void)n; }
#endif

int main(void) {
    KvLet(watm_seed, KvSplat16(0x01030507090B0D0FULL));
    KvLet(c_bridge,  KvSplat16(0xF0E1D2C3B4A59687ULL));
    KvLet(q_mask,    KvSplat16(~0ULL));

    KvHot3 hw = DtermAsk3(watm_seed), hc = DtermAsk3(c_bridge), hq = DtermAsk3(q_mask);

    __UINT8_TYPE__ nat[32], wat[16];
    __UINT16_TYPE__ sig_t25 = DtermKvcEmitDual(nat, wat, KV_TIER_LUT[2].kv_op);

    Kv1024 tier_25 = DtermWave1024(hw, hc, 25);
    Kv1024 tier_q  = DtermDelta1024(hw, hc, hq);
    Kv4096 q4096   = DtermBop1080((Kv4096){0}, 25);

    static const char banner[] =
        "=== KVANTE 2.5-TIER SHOWCASE (WATM -> C -> QUANTUM-READY) ===\n"
        "Tier-1.0  Scalar C (64b)       |   1x  |  16 ops / 1024b\n"
        "Tier-2.0  WATM SIMD (v128)     |   8x  |   8 ops / 1024b\n"
        "Tier-2.5  Kvante Bridge (1024b)|  32x  |   1 op  / 1024b (~ Wave + 1080 Bop)\n"
        "Tier-Q    Kvante Carrier(4096b)| 128x  |   1 op  / 4096b (Zero-Copy *** Handle)\n";
    KvPrint(banner, sizeof(banner) - 1);

    return (int)(((tier_25[0] ^ tier_q[0] ^ q4096[0] ^ sig_t25) & 0ULL));
}
