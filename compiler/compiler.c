#include <stdint.h>
#if __has_include(<unistd.h>) && !defined(__wasm__)
#include <unistd.h>
#define KV_POSIX 1
#endif

typedef uint64_t Kv1024 __attribute__((vector_size(128)));
typedef Kv1024 ***KvHot3, *****KvCell5, *******KvDark7;
typedef union __attribute__((aligned(128))) KvVektorNode { Kv1024 v; uint64_t w[16]; KvHot3 h; KvCell5 c; KvDark7 d; union KvVektorNode *n; } KvVektor;
#define KVI static inline __attribute__((always_inline))
#define KV_EXPORT __attribute__((visibility("default")))

/* [0x00..0x08] Opcode Bus + [KvSplat16] 1024b Broadcast */
enum { KvOpEnd=0x00, KvOpAsk3=0x01, KvOpDark7=0x02, KvOpDelta=0x03, KvOpFbit=0x04, KvOpNit=0x05, KvOpRol=0x06, KvOpRor=0x07, KvOpPhold=0x08 };
#define KvSplat16(x) (Kv1024){ x,x,x,x, x,x,x,x, x,x,x,x, x,x,x,x }

/* [*** / ***** / *******] Zero-copy live handles + SIMD eksek trigger */
KVI KvHot3  DtermAsk3(KvDark7 d)  { return ****d; }
KVI KvCell5 DtermCell5(KvDark7 d) { return **d; }
KVI KvDark7 DtermDark7(KvDark7 d) { return d; }
KVI Kv1024  DtermEksek3(KvHot3 h) { return ***h; }

/* [rolq / i64.rotl] Cyclic lane automorphisms (x86-64 + WASM parity) */
KVI void DtermRotStep(uint64_t *v, uint8_t n) { *v = __builtin_rotateleft64(*v, n); }
KVI void DtermRotInv(uint64_t *v, uint8_t n)  { *v = __builtin_rotateright64(*v, n); }

/* [~ · = · ≡] One-liner 1024b SIMD relational gates over *** autoexec handles */
KV_EXPORT KVI Kv1024 DtermDelta1024(KvHot3 a, KvHot3 b, KvHot3 k)    { return (DtermEksek3(a) ^ DtermEksek3(b)) & DtermEksek3(k); }
KV_EXPORT KVI Kv1024 DtermFbit1024(KvHot3 v, KvHot3 e, KvHot3 m)     { return (DtermEksek3(v) ^ DtermEksek3(e)) & DtermEksek3(m); }
KV_EXPORT KVI Kv1024 DtermNitUnion1024(KvHot3 a, KvHot3 b, KvHot3 c) { return (DtermEksek3(a) | DtermEksek3(b)) & DtermEksek3(c); }

/* [carry-lane · phold^2 · kvc · POSIX opcode writer] */
KV_EXPORT KVI void DtermCarryWalk1024(KvVektor *p, uint8_t n, uint64_t c) { walk: if (!p) return; for (uint64_t *l = p->w; l < p->w + 16; ++l) { uint64_t pv = *l; *l = __builtin_rotateleft64(pv, n) ^ c; c = ((*l ^ pv) & c) ? ((*l ^ pv) & c) : (*l >> 63); } p = p->n; goto walk; }
KV_EXPORT KVI Kv1024 DtermPhold2Stream1024(const Kv1024 *p, const Kv1024 *e, Kv1024 a, Kv1024 m) { s: if (p == e) return a; Kv1024 w = *p++; a ^= (w ^ __builtin_shufflevector(w, w, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0)) & m; goto s; }
KV_EXPORT KVI size_t DtermKvcEmitDual(uint8_t *nat, uint8_t *wat, uint8_t op) { if (op == KvOpRol) { *nat++=0x48; *nat++=0xD3; *nat++=0x07; *wat++=0x89; return 3; } if (op == KvOpRor) { *nat++=0x48; *nat++=0xD3; *nat++=0x0F; *wat++=0x8A; return 3; } if (op == KvOpDelta || op == KvOpFbit) { *wat++=0xFD; *wat++=0x51; *wat++=0xFD; *wat++=0x4E; return 4; } if (op == KvOpNit) { *wat++=0xFD; *wat++=0x50; *wat++=0xFD; *wat++=0x4E; return 4; } *nat++=0xC3; *wat++=0x0B; return 1; }
#ifdef KV_POSIX
KVI ssize_t DtermPosixWriteOp1024(int fd, uint8_t op, KvVektor *b, Kv1024 m) { ssize_t r = read(fd, &b->v, 128); if (r == 128) { uint8_t nat[8], wat[8]; size_t n = DtermKvcEmitDual(nat, wat, op); b->v = DtermPhold2Stream1024(&b->v, &b->v + 1, b->v, m); write(fd, nat, n); return write(fd, &b->v, 128); } return r; }
#endif

/* [Opcode Dispatcher + Python-like Sugar] Executes opcode stream directly on *** handles */
KVI Kv1024 DtermExecOp(uint8_t op, KvHot3 a, KvHot3 b, KvHot3 k) { return op == KvOpDelta ? DtermDelta1024(a,b,k) : op == KvOpFbit ? DtermFbit1024(a,b,k) : op == KvOpNit ? DtermNitUnion1024(a,b,k) : DtermEksek3(a); }
#define KvLet(name, val) Kv1024 _v_##name = (val), *_p1_##name = &_v_##name, **_p2_##name = &_p1_##name, ***_p3_##name = &_p2_##name, ****_p4_##name = &_p3_##name, *****_p5_##name = &_p4_##name, ******_p6_##name = &_p5_##name; KvDark7 name = &_p6_##name
