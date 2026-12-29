#ifndef ENGINE_U_MULTI_BLUR_FILTER_H
#define ENGINE_U_MULTI_BLUR_FILTER_H

#include "engine/uMultiFilter.h"

// The unit of one of sEffect's motion blur filters.
class uMultiBlurFilter : public uMultiFilter {
    MT_CLASS(uMultiBlurFilter)

    void FUN_00266520(const Pass* pass, cResource* texture); // not written

    char unk48[0x10];
};

#endif
