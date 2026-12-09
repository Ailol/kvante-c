#ifndef KV_JAM_H
#define KV_JAM_H
#include "../../../kvante.h"
typedef double KvSignal1024 __attribute__((vector_size(128),may_alias));
KVI Kv1024 DtermJam1024(KvHot3 w,KvHot3 ap,KvHot3 am,KvHot3 bp,KvHot3 bm,KvHot3 k){return (Kv1024)((KvSignal1024)***w+(KvSignal1024)***k*(((KvSignal1024)***ap-(KvSignal1024)***am)-((KvSignal1024)***bp-(KvSignal1024)***bm)));}
KVI Kv1024 DtermJamField(KvDark7 w,KvDark7 ap,KvDark7 am,KvDark7 bp,KvDark7 bm,KvDark7 k){return DtermJam1024(DtermAsk3(w),DtermAsk3(ap),DtermAsk3(am),DtermAsk3(bp),DtermAsk3(bm),DtermAsk3(k));}
#endif
