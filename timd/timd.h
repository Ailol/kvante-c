#ifndef KV_TIMD_H
#define KV_TIMD_H
#include <stdint.h>
struct timd {
    union {
        void *******kore[4096];
        void *******phase[2048];
    };
    uint64_t ***mouse_ptr;
};
typedef struct timd ***timd_t;
union coupling {
    void ******couplings[8];
};
union kore {
    void ******reg[4096 * 8];
    union coupling ***coupling;
};
#endif
