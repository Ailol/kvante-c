#define KV_SUPERCELL_OPCODE_ONLY
#include "../supercell/supercell.h"
#undef KV_SUPERCELL_OPCODE_ONLY
__asm__(".text\n.p2align 4\n.global KvTimd\nKvTimd:\n.incbin \"" KV_SUPERCELL_NATIVE "\"\n.global KvTimdEnd\nKvTimdEnd:\n");
extern unsigned char KvTimd[],KvTimdEnd[];
typedef unsigned (__attribute__((ms_abi)) *TimdKernel)(void *);
static struct { union { Size w[64]; Size couplings[2][32]; Size phibres[4][16]; }; Size v[64],known[64],candidate_known[64],field[64],admitted[64],pulse; } timd_signal;
static Size timd_event[64];
static unsigned timd_emit(void) {
    Size n=(Size)KvTimdEnd-(Size)KvTimd; if(n>sizeof code) return 0;
    for(Size i=0;i<n;i++) code[i]=KvTimd[i]; return (unsigned)n;
}
static unsigned timd_call(TimdKernel k) {
    void *chain[7]; chain[0]=timd_signal.w;
    for(unsigned i=1;i<7;i++) chain[i]=&chain[i-1];
    struct { void *dark,*v,*known,*candidate_known,*field,*admitted,*event; Size pulse; } ctx={&chain[6],timd_signal.v,timd_signal.known,timd_signal.candidate_known,timd_signal.field,timd_signal.admitted,timd_event,timd_signal.pulse};
    return k(&ctx);
}
static int timd_run(const Char *path) {
    unsigned len=timd_emit(); if(!len)return 4;
    void *mem=map_code(len); if(!mem)return 4;
    TimdKernel k=(TimdKernel)mem; int rc=0;
    if(path){
        if(read_all(path)!=(long)sizeof timd_signal){rc=3;goto done;}
        for(Size i=0;i<sizeof timd_signal;i++)((unsigned char *)&timd_signal)[i]=input[i];
        if(timd_call(k)){rc=3;goto done;}
        for(unsigned i=0;i<4;i++)if(print_vector(timd_signal.w+16*i)){rc=1;goto done;}
        for(unsigned i=0;i<4;i++)if(print_vector(timd_event+16*i)){rc=1;goto done;}
    }else{
        for(unsigned i=0;i<64;i++)if(&timd_signal.w[i]!=&timd_signal.couplings[i/32][i%32]||&timd_signal.w[i]!=&timd_signal.phibres[i/16][i%16]){rc=5;goto done;}
        Size seed=0x9e3779b97f4a7c15ULL, before[64],expected[64];
        for(unsigned trial=0;trial<256;trial++){
            for(unsigned i=0;i<64;i++){
                Size *planes[6]={timd_signal.w,timd_signal.v,timd_signal.known,timd_signal.candidate_known,timd_signal.field,timd_signal.admitted};
                for(unsigned j=0;j<6;j++){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;planes[j][i]=seed;}
                if(trial==0)for(unsigned j=2;j<6;j++)planes[j][i]=~(Size)0;
                before[i]=timd_signal.w[i]; expected[i]=0;
                for(unsigned bit=0;bit<64;bit++){Size m=(Size)1<<bit;if(((timd_signal.w[i]^timd_signal.v[i])&m)&&(timd_signal.known[i]&m)&&(timd_signal.candidate_known[i]&m)&&(timd_signal.field[i]&m)&&(timd_signal.admitted[i]&m))expected[i]|=m;}
            }
            timd_signal.pulse=2;for(unsigned i=0;i<64;i++)timd_event[i]=~(Size)0;
            if(timd_call(k)!=1){rc=5;goto done;}
            for(unsigned i=0;i<64;i++)if(timd_signal.w[i]!=before[i]||timd_event[i]!=~(Size)0){rc=5;goto done;}
            timd_signal.pulse=0;if(timd_call(k)){rc=5;goto done;}
            for(unsigned i=0;i<64;i++)if(timd_signal.w[i]!=before[i]||timd_event[i]){rc=5;goto done;}
            timd_signal.pulse=1;if(timd_call(k)){rc=5;goto done;}
            for(unsigned i=0;i<64;i++)if(timd_event[i]!=expected[i]||timd_signal.w[i]!=(before[i]^expected[i])||(timd_signal.w[i]^timd_event[i])!=before[i]){rc=5;goto done;}
        }
        const char msg[]="TIMD 0C PASS: 256 Kore formations, 768 pulse cases, 49152 word cases, 4096/2048/1024, exact XOR\n";
        rc=write_stdout(msg,sizeof msg-1);
    }
done: unmap_code(mem,len);return rc;
}
