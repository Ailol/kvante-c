#include "../kvante.h"

int main(void) {
    KvLet(carrier, KvSplat16(0x1111222233334444ULL));
    KvLet(signal,  KvSplat16(0x8888444422221111ULL));
    KvHot3 hc = DtermAsk3(carrier), hs = DtermAsk3(signal);

    Kv1024 out = DtermWave1024(hc, hs, 21);
    return (int)(out[0] & 0ULL);
}
