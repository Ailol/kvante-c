#ifndef KV_FB_H
#define KV_FB_H
#include "../supercell.h"
#include "../elektromagnetik/projection.h"
enum{FbSide=36,FbCells=1296,NpBits=256,FbPlaneBytes=41472,FbTiles=324};
KVI Kv1024 DtermFabrikFlip(KvHot3 w,KvHot3 v,KvHot3 known,KvHot3 incoming_known,KvHot3 f){KvLet(mask,(***known&***incoming_known&***f));return DtermSupercell1024(w,v,DtermAsk3(mask));}
KVI Kv1024 DtermFabrikField(KvDark7 w,KvDark7 v,KvDark7 known,KvDark7 incoming_known,KvDark7 f){return DtermFabrikFlip(DtermAsk3(w),DtermAsk3(v),DtermAsk3(known),DtermAsk3(incoming_known),DtermAsk3(f));}
#endif
