typedef __UINT64_TYPE__ Kv1024 __attribute__((vector_size(128),may_alias));typedef __UINT64_TYPE__ Kv2048 __attribute__((vector_size(256),may_alias));typedef __UINT64_TYPE__ Kv4096 __attribute__((vector_size(512),may_alias));
typedef Kv1024 ***KvHot3,*****KvCell5,*******KvDark7;typedef struct __attribute__((aligned(128))) KvVektorNode{union{Kv1024 v;__UINT64_TYPE__ w[16];KvHot3 h;KvCell5 c;KvDark7 d;};struct KvVektorNode *n;}KvVektor;
#define KVI static inline __attribute__((always_inline))
enum{KvOpEnd=0,KvOpAsk3,KvOpDark7,KvOpDelta,KvOpFbit,KvOpNit,KvOpRol,KvOpRor,KvOpPhold,KvOpWave};
#define KvSplat16(x) (Kv1024){x,x,x,x,x,x,x,x,x,x,x,x,x,x,x,x}
#define DtermBop1080(v,p) ({__typeof__(v) _x=(v);__UINT64_TYPE__ _s=(192ULL+(__UINT64_TYPE__)(p))&63ULL;_s?((_x<<_s)|(_x>>(64ULL-_s))):_x;})
KVI KvHot3 DtermAsk3(KvDark7 d){return ****d;}KVI KvCell5 DtermCell5(KvDark7 d){return **d;}KVI KvDark7 DtermDark7(KvDark7 d){return d;}KVI Kv1024 DtermEksek3(KvHot3 h){return ***h;}
KVI void DtermRotStep(__UINT64_TYPE__ *v,__UINT8_TYPE__ n){*v=__builtin_rotateleft64(*v,n);}KVI void DtermRotInv(__UINT64_TYPE__ *v,__UINT8_TYPE__ n){*v=__builtin_rotateright64(*v,n);}
KVI Kv1024 DtermDelta1024(KvHot3 a,KvHot3 b,KvHot3 k){return(DtermEksek3(a)^DtermEksek3(b))&DtermEksek3(k);}
KVI Kv1024 DtermFbit1024(KvHot3 v,KvHot3 e,KvHot3 m){return(DtermEksek3(v)^DtermEksek3(e))&DtermEksek3(m);}
KVI Kv1024 DtermNitUnion1024(KvHot3 a,KvHot3 b,KvHot3 c){return(DtermEksek3(a)|DtermEksek3(b))&DtermEksek3(c);}
KVI Kv1024 DtermWave1024(KvHot3 a,KvHot3 b,__UINT8_TYPE__ ph){Kv1024 x=DtermEksek3(a),y=DtermBop1080(DtermEksek3(b),ph);return(x^y)^((x&y)<<1);}
KVI void DtermCarryWalk1024(KvVektor *p,__UINT8_TYPE__ n,__UINT64_TYPE__ c){w:if(!p)return;for(__UINT64_TYPE__ *l=p->w;l<p->w+16;++l){__UINT64_TYPE__ pv=*l;*l=__builtin_rotateleft64(pv,n)^c;c=((*l^pv)&c)?((*l^pv)&c):(*l>>63);}p=p->n;goto w;}
KVI Kv1024 DtermPhold2Stream1024(const Kv1024 *p,const Kv1024 *e,Kv1024 a,Kv1024 m){s:if(p==e)return a;Kv1024 w=*p++;a^=(w^__builtin_shufflevector(w,w,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0))&m;goto s;}
KVI __UINT16_TYPE__ DtermKvcEmitDual(__UINT8_TYPE__ *n,__UINT8_TYPE__ *w,__UINT8_TYPE__ o){if(o==6){*n++=0x48;*n++=0xD3;*n++=7;*w++=0x89;return 0x103;}if(o==7){*n++=0x48;*n++=0xD3;*n++=15;*w++=0x8A;return 0x103;}if(o==3||o==4){*n++=0xC5;*n++=0xF5;*n++=0xEF;*n++=0xC2;*n++=0xC5;*n++=0xFD;*n++=0xDB;*n++=0xC3;*w++=0xFD;*w++=0x51;*w++=0xFD;*w++=0x4E;return 0x408;}if(o==5){*n++=0xC5;*n++=0xF5;*n++=0xEB;*n++=0xC2;*n++=0xC5;*n++=0xFD;*n++=0xDB;*n++=0xC3;*w++=0xFD;*w++=0x50;*w++=0xFD;*w++=0x4E;return 0x408;}if(o==9){*n++=0xC5;*n++=0xF5;*n++=0xEF;*n++=0xC2;*n++=0xC5;*n++=0xF5;*n++=0xDB;*n++=0xCA;*n++=0xC5;*n++=0xF5;*n++=0x73;*n++=0xF1;*n++=0x01;*n++=0xC5;*n++=0xFD;*n++=0xEF;*n++=0xC1;*w++=0xFD;*w++=0x51;*w++=0xFD;*w++=0x4E;*w++=0xFD;*w++=0x51;return 0x0611;}*n++=0xC3;*w++=11;return 0x101;}
#if defined(__linux__)&&defined(__x86_64__)
KVI __PTRDIFF_TYPE__ KvSysRw(__UINT64_TYPE__ nr,int fd,void *b,__SIZE_TYPE__ l){__PTRDIFF_TYPE__ r;__asm__ __volatile__("syscall":"=a"(r):"a"(nr),"D"((__UINT64_TYPE__)fd),"S"(b),"d"(l):"rcx","r11","memory");return r;}
KVI __PTRDIFF_TYPE__ DtermPosixWriteOp1024(int fd,__UINT8_TYPE__ o,KvVektor *b,Kv1024 m){__PTRDIFF_TYPE__ r=KvSysRw(0,fd,&b->v,128);if(r==128){__UINT8_TYPE__ n[24],w[16];__UINT16_TYPE__ z=DtermKvcEmitDual(n,w,o);b->v=DtermPhold2Stream1024(&b->v,&b->v+1,b->v,m);return KvSysRw(1,fd,n,z&255)<0?-1:KvSysRw(1,fd,&b->v,128);}return r;}
#endif
KVI Kv1024 DtermExecOp(__UINT8_TYPE__ o,KvHot3 a,KvHot3 b,KvHot3 k,__UINT8_TYPE__ ph){return o==3?DtermDelta1024(a,b,k):o==4?DtermFbit1024(a,b,k):o==5?DtermNitUnion1024(a,b,k):o==9?DtermWave1024(a,b,ph):DtermEksek3(a);}
#define KvLet(x,v) Kv1024 _v_##x=(v),*_1_##x=&_v_##x,**_2_##x=&_1_##x,***_3_##x=&_2_##x,****_4_##x=&_3_##x,*****_5_##x=&_4_##x,******_6_##x=&_5_##x;KvDark7 x=&_6_##x
