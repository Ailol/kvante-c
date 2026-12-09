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
static int run(Size n) {
    if (n>1 && !avx2()) return 4;
#ifdef _WIN32
    U32 old; void *p=VirtualAlloc(0,n,0x3000,4); if (!p) return 4;
#else
    long m=sys(9,0,n,3,34,-1,0); if (m<0) return 4; void *p=(void *)m;
#endif
    for (Size i=0;i<n;++i) ((unsigned char *)p)[i]=code[i];
#ifdef _WIN32
    if (!VirtualProtect(p,n,0x20,&old)||!FlushInstructionCache(GetCurrentProcess(),p,n)) { VirtualFree(p,0,0x8000); return 4; }
#else
    if (sys(10,(long)p,n,5,0,0,0)<0) { sys(11,(long)p,n,0,0,0,0); return 4; }
#endif
    ((void (*)(void))p)();
#ifdef _WIN32
    VirtualFree(p,0,0x8000);
#else
    sys(11,(long)p,n,0,0,0,0);
#endif
    return 0;
}
static int cli(Size argc,Char **argv) {
    const Char *src,*out=0;
    if (argc==2) src=argv[1];
    else if (argc==4 && eq(argv[1],"-o") && phile(argv[2])) { out=argv[2]; src=argv[3]; }
    else return 2;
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
    Char *s=GetCommandLineW(),*d=args,*argv[4]; Size n=0;
    while (*s) {
        while (*s==' '||*s=='\t') ++s; if (!*s) break;
        if (n==4) ExitProcess(2); argv[n++]=d; int quote=0;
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
