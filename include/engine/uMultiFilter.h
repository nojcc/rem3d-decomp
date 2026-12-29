#ifndef ENGINE_U_MULTI_FILTER_H
#define ENGINE_U_MULTI_FILTER_H

#include "engine/cResource.h"
#include "engine/uFilter.h"

class uMultiFilter : public uFilter {
    MT_CLASS(uMultiFilter)

    // One pass, 0xb8 bytes. The name is ours.
    struct Pass {
        u32 unk00; // sEffect tests a bit of it for each of its filters
        char unk04[0x74];
        cResource* unk78; // held by the filter's copy of the pass
        char unk7C[0x3c];
    };

    char unk38[8];
    u32 unk40;   // probably the number of passes added
    Pass* unk44; // the passes
};

#endif
