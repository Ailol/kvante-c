#ifndef KV_PROJECTION_H
#define KV_PROJECTION_H
#include "jam.h"
typedef struct { Kv1024 x,y; } KvProjection1024;
KVI KvProjection1024 DtermProject1024(KvHot3 x,KvHot3 y,KvHot3 c,KvHot3 s){KvSignal1024 a=(KvSignal1024)***x,b=(KvSignal1024)***y,k=(KvSignal1024)***c,l=(KvSignal1024)***s;return (KvProjection1024){(Kv1024)(k*a-l*b),(Kv1024)(k*b+l*a)};}
KVI KvProjection1024 DtermProjectField(KvDark7 x,KvDark7 y,KvDark7 c,KvDark7 s){return DtermProject1024(DtermAsk3(x),DtermAsk3(y),DtermAsk3(c),DtermAsk3(s));}
#endif
