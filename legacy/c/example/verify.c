#include "../supercell.h"
KVI Kv1024 DtermFieldResidual(KvDark7 w,KvDark7 v,KvDark7 f){KvHot3 a=DtermAsk3(w),b=DtermAsk3(v),m=DtermAsk3(f);return DtermSupercell1024(a,b,m)^((***a&~***m)|(***b&***m));}
