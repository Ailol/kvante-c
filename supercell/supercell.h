#ifndef KV_SUPERCELL_H
#define KV_SUPERCELL_H
#include "../kvante.h"
KVI Kv1024 DtermSupercell1024(KvHot3 w,KvHot3 v,KvHot3 f){return ***w^((***w^***v)&***f);}
KVI Kv1024 DtermSupercellDark7(KvDark7 w,KvDark7 v,KvDark7 f){return DtermSupercell1024(DtermAsk3(w),DtermAsk3(v),DtermAsk3(f));}
#endif
