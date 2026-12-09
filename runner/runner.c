#ifdef _WIN32
typedef unsigned short Char;
typedef unsigned long U32;
typedef unsigned long long Size;
typedef void *Handle;
#define API __declspec(dllimport)
API Char *GetCommandLineW(void);
API Handle CreateFileW(const Char *, U32, U32, void *, U32, U32, Handle);
API int ReadFile(Handle, void *, U32, U32 *, void *);
API int WriteFile(Handle, const void *, U32, U32 *, void *);
API int CloseHandle(Handle);
API Handle GetStdHandle(U32);
API void *VirtualAlloc(void *, Size, U32, U32);
API int VirtualProtect(void *, Size, U32, U32 *);
API int FlushInstructionCache(Handle, const void *, Size);
API Handle GetCurrentProcess(void);
API int VirtualFree(void *, Size, U32);
API __declspec(noreturn) void ExitProcess(U32);
#else
typedef char Char;
typedef unsigned long Size;
static long sys(long n,long a,long b,long c,long d,long e,long f) {
    register long r10 __asm__("r10")=d, r8 __asm__("r8")=e, r9 __asm__("r9")=f;
    long r;
    __asm__ volatile("syscall":"=a"(r):"a"(n),"D"(a),"S"(b),"d"(c),"r"(r10),"r"(r8),"r"(r9):"rcx","r11","memory");
    return r;
}
#endif
#define LIMIT 4095u
#define CODE_MAX (4u*LIMIT+1u)
static unsigned char input[CODE_MAX+1], code[CODE_MAX];
static int eq(const Char *a,const char *b) { while (*a && *b && *a==*b) { ++a; ++b; } return !*a && !*b; }
static int phile(const Char *s) { Size n=0; while (s[n]) ++n; return n>=6 && eq(s+n-6,".phile"); }
static long read_all(const Char *path) {
    Size n=0;
#ifdef _WIN32
    Handle h=CreateFileW(path,0x80000000u,1,0,3,0x80,0);
    if (h==(Handle)-1) return -1;
    while (n<sizeof input) { U32 got=0; if (!ReadFile(h,input+n,(U32)(sizeof input-n),&got,0)) { CloseHandle(h); return -1; } if (!got) break; n+=got; }
    CloseHandle(h);
#else
    long h=sys(257,-100,(long)path,0,0,0,0); if (h<0) return -1;
    while (n<sizeof input) { long got=sys(0,h,(long)(input+n),sizeof input-n,0,0,0); if (got==-4) continue; if (got<0) { sys(3,h,0,0,0,0,0); return -1; } if (!got) break; n+=(Size)got; }
    sys(3,h,0,0,0,0,0);
#endif
    return (long)n;
}
static int save(const Char *path,Size n) {
    Size pos=0;
#ifdef _WIN32
    Handle h=CreateFileW(path,0x40000000u,0,0,1,0x80,0); if (h==(Handle)-1) return 1;
    while (pos<n) { U32 got=0; if (!WriteFile(h,code+pos,(U32)(n-pos),&got,0)||!got) break; pos+=got; }
    if (!CloseHandle(h)) return 1;
#else
    long h=sys(257,-100,(long)path,193,0644,0,0); if (h<0) return 1;
    while (pos<n) { long got=sys(1,h,(long)(code+pos),n-pos,0,0,0); if (got==-4) continue; if (got<=0) break; pos+=(Size)got; }
    if (sys(3,h,0,0,0,0,0)<0) return 1;
#endif
    return pos!=n;
}
static int avx2(void) {
    unsigned a=1,b,c,d;
    __asm__ volatile("cpuid":"+a"(a),"=b"(b),"=c"(c),"=d"(d));
    if ((c&0x18000000u)!=0x18000000u) return 0;
    __asm__ volatile("xgetbv":"=a"(a),"=d"(d):"c"(0)); if ((a&6)!=6) return 0;
    a=0; __asm__ volatile("cpuid":"+a"(a),"=b"(b),"=c"(c),"=d"(d)); if (a<7) return 0;
    a=7;c=0; __asm__ volatile("cpuid":"+a"(a),"=b"(b),"+c"(c),"=d"(d)); return (b&32)!=0;
}
static void *map_code(Size n) {
#ifdef _WIN32
    U32 old; void *p=VirtualAlloc(0,n,0x3000,4); if (!p) return 0;
#else
    long m=sys(9,0,n,3,34,-1,0); if (m<0) return 0; void *p=(void *)m;
#endif
    for (Size i=0;i<n;++i) ((unsigned char *)p)[i]=code[i];
#ifdef _WIN32
    if (!VirtualProtect(p,n,0x20,&old)||!FlushInstructionCache(GetCurrentProcess(),p,n)) { VirtualFree(p,0,0x8000); return 0; }
#else
    if (sys(10,(long)p,n,5,0,0,0)<0) { sys(11,(long)p,n,0,0,0,0); return 0; }
#endif
    return p;
}
static void unmap_code(void *p,Size n) {
#ifdef _WIN32
    (void)n; VirtualFree(p,0,0x8000);
#else
    sys(11,(long)p,n,0,0,0,0);
#endif
}
static int run(Size n) {
    if (n>1 && !avx2()) return 4;
    void *p=map_code(n); if (!p) return 4;
    ((void (*)(void))p)(); unmap_code(p,n); return 0;
}
__asm__(".text\n.p2align 4\n.global ElektrikalBus\nElektrikalBus:\n.incbin \"elektrikal/bus.op\"\n");
extern unsigned __attribute__((ms_abi)) ElektrikalBus(unsigned,void *,Size);
typedef struct { Size *out,*a,*b,*mask,phase,count; } BusContext;
typedef void (__attribute__((ms_abi)) *BusKernel)(BusContext *);
static unsigned char stream[LIMIT];
static struct { Size a[16],b[16],mask[16],phase; } signal;
static Size result[16];
static int write_stdout(const char *s,Size n) {
    Size pos=0;
#ifdef _WIN32
    Handle h=GetStdHandle((U32)-11); if (!h||h==(Handle)-1) return 1;
    while (pos<n) { U32 got=0; if (!WriteFile(h,s+pos,(U32)(n-pos),&got,0)||!got) return 1; pos+=got; }
#else
    while (pos<n) { long got=sys(1,1,(long)(s+pos),n-pos,0,0,0); if (got==-4) continue; if (got<=0) return 1; pos+=(Size)got; }
#endif
    return 0;
}
static int print_vector(const Size *a) {
    char text[16*17]; Size j=0;
    for (unsigned i=0;i<16;++i) {
        for (int shift=60;shift>=0;shift-=4) text[j++]="0123456789ABCDEF"[(a[i]>>shift)&15];
        text[j++]=i==15?'\n':' ';
    }
    return write_stdout(text,j);
}
#include "timd.h"
#include "superphase.h"
#include "../superinfer/superinfer.h"
static int semantic(const Char *src,const Char *ctxfile) {
    long r=read_all(src); if (r<=0 || r>LIMIT || input[r-1]!=0) return 3;
    Size n=(Size)r; int need_avx=0;
    if(n==2 && input[0]==KV_SUPERCELL_OPCODE) return timd_run(ctxfile);
    if(n==2 && input[0]==KV_SUPERPHASE_OPCODE) return ctxfile?2:superphase_run();
    for (Size i=0;i+1<n;++i) {
        unsigned op=input[i]; if (op<3||op>9) return 3;
        if (op<=5) need_avx=1; stream[i]=input[i];
    }
    if (ctxfile) {
        if (read_all(ctxfile)!=(long)sizeof signal) return 3;
        for (Size i=0;i<sizeof signal;++i) ((unsigned char *)&signal)[i]=input[i];
        if (signal.phase>255) return 3;
    } else {
        for (unsigned i=0;i<16;++i) { signal.a[i]=0xaaaaaaaaaaaaaaaaULL; signal.b[i]=0x0f0f0f0f0f0f0f0fULL; signal.mask[i]=~(Size)0; }
        signal.phase=7;
    }
    if (need_avx&&!avx2()) return 4;
    void *blocks[10]; unsigned lengths[10];
    for (unsigned i=0;i<10;++i) { blocks[i]=0; lengths[i]=0; }
    BusContext ctx={result,signal.a,signal.b,signal.mask,signal.phase,1}; int rc=0;
    for (Size i=0;i+1<n;++i) {
        unsigned op=stream[i];
        if (!blocks[op]) {
            unsigned len=ElektrikalBus(op,code,sizeof code); if (!len) { rc=3; break; }
            blocks[op]=map_code(len); lengths[op]=len; if (!blocks[op]) { rc=4; break; }
        }
        ((BusKernel)blocks[op])(&ctx);
        if (op!=6&&op!=7) for (unsigned j=0;j<16;++j) signal.a[j]=result[j];
    }
    for (unsigned i=0;i<10;++i) if (blocks[i]) unmap_code(blocks[i],lengths[i]);
    return rc?rc:print_vector(signal.a);
}
#define KV_TIK_STREAM_OPCODE_ONLY
#include "../tiks/stream.h"
#undef KV_TIK_STREAM_OPCODE_ONLY
__asm__(".text\n.p2align 4\n.global KvTikStream\nKvTikStream:\n.incbin \"" KV_TIK_STREAM_NATIVE "\"\n.global KvTikStreamEnd\nKvTikStreamEnd:\n");
extern unsigned char KvTikStream[],KvTikStreamEnd[];
static int emit_op(const Char *op,const Char *out) {
    if(eq(op,KV_TIK_STREAM_TOKEN)||eq(op,KV_TIK_STREAM_TOKEN_LOWER)){
        Size n=(Size)KvTikStreamEnd-(Size)KvTikStream;
        if(n>sizeof code)return 3;
        for(Size i=0;i<n;i++)code[i]=KvTikStream[i];
        return save(out,n);
    }
    if(eq(op,KV_SUPERPHASE_TOKEN)||eq(op,KV_SUPERPHASE_TOKEN_LOWER)){unsigned n=superphase_emit();return n?save(out,n):3;}
    if(eq(op,KV_SUPERCELL_TOKEN)||eq(op,KV_SUPERCELL_TOKEN_LOWER)){unsigned n=timd_emit();return n?save(out,n):3;}
    if (op[0]!='0'||op[1]<'0'||op[1]>'9'||op[2]) return 2;
    unsigned len=ElektrikalBus((unsigned)(op[1]-'0'),code,sizeof code);
    return len?save(out,len):3;
}
__asm__(".text\n.p2align 4\n.global ElektrikalTiks\nElektrikalTiks:\n.incbin \"elektrikal/compiler.op\"\n.global TiksCall\nTiksCall:\n.incbin \"tiks/invoke.op\"\n");
extern unsigned __attribute__((ms_abi)) ElektrikalTiks(unsigned,void *);
extern void __attribute__((ms_abi)) TiksCall(void *,Size,Size *);
static int convert_tiks(const Char *scale,const Char *arg) {
    unsigned factor=eq(scale,"nano")?100:eq(scale,"pico")?100000:0;
    if (!factor||!*arg) return 2;
    Size v=0;
    for (;*arg;++arg) {
        if (*arg<'0'||*arg>'9') return 2;
        unsigned d=(unsigned)(*arg-'0'); if (v>(~(Size)0-d)/10) return 2; v=v*10+d;
    }
    unsigned n=ElektrikalTiks(factor,code); if (n!=9) return 3;
    void *p=map_code(n); if (!p) return 4;
    Size value[2]; TiksCall(p,v,value); unmap_code(p,n);
    unsigned limbs[4]={(unsigned)value[0],(unsigned)(value[0]>>32),(unsigned)value[1],(unsigned)(value[1]>>32)};
    char rev[40],text[44]; unsigned len=0;
    do {
        Size rem=0;
        for (int i=3;i>=0;--i) { Size x=(rem<<32)|limbs[i]; limbs[i]=(unsigned)(x/10); rem=x%10; }
        rev[len++]=(char)('0'+rem);
    } while (limbs[0]||limbs[1]||limbs[2]||limbs[3]);
    for (unsigned i=0;i<len;++i) text[i]=rev[len-1-i];
    text[len++]=' '; text[len++]=factor==100?'n':'p'; text[len++]='s'; text[len++]='\n';
    return write_stdout(text,len);
}
static const Char sample_path[]={'s','a','m','p','l','e','.','k','v',0};
static int cli(Size argc,Char **argv) {
    if (argc==2&&eq(argv[1],KV_SUPERINFER_TRUM)) return superphase_run();
    if (argc>=3&&eq(argv[1],"~")&&eq(argv[2],KV_SUPERINFER_TRUM)) return argc==3?superphase_run():2;
    if (argc>=2&&eq(argv[1],"~")) {
        if (argc==2) return semantic(sample_path,0);
        if (argc==3||argc==4) return semantic(argv[2],argc==4?argv[3]:0);
        return 2;
    }
    if ((argc==3||argc==4)&&eq(argv[1],"--elektrikal")) return semantic(argv[2],argc==4?argv[3]:0);
    if (argc==4&&eq(argv[1],"--tiks")) return convert_tiks(argv[2],argv[3]);
    if (argc==4&&eq(argv[1],"--emit")) return emit_op(argv[2],argv[3]);
    const Char *src,*out=0;
    if (argc>=2&&eq(argv[1],"-")) {
        if (argc==2) src=sample_path;
        else { ++argv; --argc; src=0; }
    } else src=0;
    if (!src) {
        if (argc==2) src=argv[1];
        else if (argc==4 && eq(argv[1],"-o") && phile(argv[2])) { out=argv[2]; src=argv[3]; }
        else return 2;
    }
    if (out && phile(src)) return 2;
    long r=read_all(src); if (r<=0) return 3; Size n=(Size)r,k=0;
    if (phile(src)) {
        if (n>CODE_MAX || (n-1)%4 || input[n-1]!=0xc3) return 3;
        for (Size i=0;i+1<n;i+=4) if (input[i]!=0xc5||input[i+1]!=0xfd||input[i+2]!=0xef||input[i+3]!=0xc0) return 3;
        for (Size i=0;i<n;++i) code[i]=input[i]; k=n;
    } else {
        if (n>LIMIT) return 3;
        for (Size i=0;i<n && input[i];++i) { code[k++]=0xc5; code[k++]=0xfd; code[k++]=0xef; code[k++]=0xc0; }
        code[k++]=0xc3;
    }
    return out ? save(out,k) : run(k);
}
#ifdef _WIN32
static Char args[32768];
void entry(void) {
    Char *s=GetCommandLineW(),*d=args,*argv[5]; Size n=0;
    while (*s) {
        while (*s==' '||*s=='\t') ++s; if (!*s) break;
        if (n==5) ExitProcess(2); argv[n++]=d; int quote=0;
        while (*s && (quote||(*s!=' '&&*s!='\t'))) {
            if (*s=='"') { quote=!quote; ++s; } else *d++=*s++;
        }
        if (quote) ExitProcess(2); *d++=0;
    }
    ExitProcess((U32)cli(n,argv));
}
#else
__attribute__((used,noreturn)) static void start(long *sp) { sys(60,cli((Size)*sp,(Char **)(sp+1)),0,0,0,0,0); __builtin_unreachable(); }
__asm__(".global _start\n_start:\nmov %rsp,%rdi\nand $-16,%rsp\ncall start\nud2\n");
#endif
