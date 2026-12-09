#include "../superphase/superphase.h"
__asm__(".text\n.p2align 4\n.global KvSuperphase\nKvSuperphase:\n.incbin \"" KV_SUPERPHASE_NATIVE "\"\n.global KvSuperphaseEnd\nKvSuperphaseEnd:\n");
extern unsigned char KvSuperphase[],KvSuperphaseEnd[];
typedef unsigned (__attribute__((ms_abi)) *PhaseKernel)(void *);
#define PHASE_SITES KV_SUPERPHASE_SITES
#define PHASE_BANKS ((PHASE_SITES+511u)/512u)
#define PHASE_BYTES (PHASE_BANKS*512u)
static union { Size kore[PHASE_BANKS][64]; unsigned char byte[PHASE_BYTES]; } phase_retained;
static unsigned char phase_source[PHASE_BYTES],phase_source_known[PHASE_BYTES],phase_candidate[PHASE_BYTES],phase_candidate_known[PHASE_BYTES],phase_event[PHASE_BYTES],phase_before[PHASE_BYTES];
static unsigned superphase_emit(void){Size n=(Size)KvSuperphaseEnd-(Size)KvSuperphase;if(n>sizeof code)return 0;for(Size i=0;i<n;i++)code[i]=KvSuperphase[i];return (unsigned)n;}
static unsigned phase_call(PhaseKernel k, const unsigned char *s,unsigned char *d,Size rot,Size angle){struct{const void *src;void *dst;Size rot,angle;}c={s,d,rot,angle};return k(&c);}
static unsigned phase_target(unsigned i,unsigned a){unsigned x=i%36,y=i/36%36,z=i/1296;return 1296*z+(a==0?x+36*y:a==1?35-y+36*x:a==2?35-x+36*(35-y):y+36*(35-x));}
static unsigned char phase_oracle(unsigned char b,unsigned r){unsigned char v=b&1;for(unsigned j=0;j<7;j++)if(b&(2u<<j))v|=2u<<((j+7-r)%7);return v;}
static unsigned phase_commit(TimdKernel k,unsigned pulse){
    if(pulse>1)return 1;
    for(unsigned bank=0;bank<PHASE_BANKS;bank++){
        for(unsigned j=0;j<512;j++){
            unsigned i=bank*512+j;
            ((unsigned char*)timd_signal.v)[j]=phase_candidate[i];
            ((unsigned char*)timd_signal.known)[j]=255;
            ((unsigned char*)timd_signal.candidate_known)[j]=phase_candidate_known[i];
            ((unsigned char*)timd_signal.field)[j]=i<PHASE_SITES?254:0;
            ((unsigned char*)timd_signal.admitted)[j]=(i%5)?255:0;
        }
        void *chain[7];chain[0]=phase_retained.kore[bank];for(unsigned i=1;i<7;i++)chain[i]=&chain[i-1];
        struct{void *dark,*v,*known,*candidate_known,*field,*admitted,*event;Size pulse;}ctx={&chain[6],timd_signal.v,timd_signal.known,timd_signal.candidate_known,timd_signal.field,timd_signal.admitted,timd_event,pulse};
        if(k(&ctx))return 1;
        for(unsigned j=0;j<512;j++)phase_event[bank*512+j]=((unsigned char*)timd_event)[j];
    }return 0;
}
static int superphase_run(void){
    unsigned len=superphase_emit();if(!len)return 4;void *pm=map_code(len);if(!pm)return 4;
    unsigned n=timd_emit();void *tm=n?map_code(n):0;if(!tm){unmap_code(pm,len);return 4;}
    PhaseKernel k=(PhaseKernel)pm;TimdKernel t=(TimdKernel)tm;int rc=5;Size seed=0x9e3779b97f4a7c15ULL;
    for(unsigned i=0;i<PHASE_BYTES;i++){
        seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;phase_source[i]=(unsigned char)seed;
        seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;phase_source_known[i]=(unsigned char)seed;
        phase_before[i]=(unsigned char)(seed>>24);
    }
    for(unsigned a=0;a<4;a++)for(unsigned r=0;r<7;r++){
        for(unsigned i=0;i<PHASE_BYTES;i++){phase_candidate[i]=phase_candidate_known[i]=0xa5;((volatile unsigned char*)phase_retained.byte)[i]=phase_before[i];}
        if(phase_call(k,phase_source,phase_candidate,r,a)||phase_call(k,phase_source_known,phase_candidate_known,r,a))goto done;
        for(unsigned i=0;i<PHASE_SITES;i++){unsigned j=phase_target(i,a);if(phase_candidate[j]!=phase_oracle(phase_source[i],r)||phase_candidate_known[j]!=phase_oracle(phase_source_known[i],r))goto done;}
        for(unsigned i=PHASE_SITES;i<PHASE_BYTES;i++)if(phase_candidate[i]!=0xa5||phase_candidate_known[i]!=0xa5)goto done;
        if(phase_commit(t,0))goto done;
        for(unsigned i=0;i<PHASE_BYTES;i++)if(phase_event[i]||phase_retained.byte[i]!=phase_before[i])goto done;
        if(phase_commit(t,1))goto done;
        for(unsigned i=0;i<PHASE_BYTES;i++){
            unsigned char e=0;if(i<PHASE_SITES&&i%5)e=(phase_before[i]^phase_candidate[i])&phase_candidate_known[i]&254;
            if(phase_event[i]!=e||phase_retained.byte[i]!=(phase_before[i]^e)||(phase_retained.byte[i]^phase_event[i])!=phase_before[i])goto done;
        }
        if(phase_commit(t,2)!=1)goto done;
        for(unsigned i=0;i<PHASE_BYTES;i++)if((phase_retained.byte[i]^phase_event[i])!=phase_before[i])goto done;
        if(phase_call(k,phase_candidate,phase_event,(7-r)%7,(4-a)%4))goto done;
        for(unsigned i=0;i<PHASE_SITES;i++)if(phase_event[i]!=phase_source[i])goto done;
    }
    if(phase_call(k,phase_source,phase_candidate,7,0)!=1||phase_call(k,phase_source,phase_candidate,0,4)!=1)goto done;
    for(unsigned i=0;i<PHASE_SITES;i++)if(phase_candidate[phase_target(i,3)]!=phase_oracle(phase_source[i],6))goto done;
    {static const char msg[]="Superphase 0D PASS: 36^3, 46656 sites, 28 orientations, 2612736 candidate/mask comparisons, 92 Kore banks, inverse and masked residual\n";rc=write_stdout(msg,sizeof msg-1);}
 done:unmap_code(tm,n);unmap_code(pm,len);return rc;
}
