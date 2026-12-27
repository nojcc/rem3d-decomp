#ifndef ENGINE_C_BLEND_STATE_H
#define ENGINE_C_BLEND_STATE_H

#include "engine/MtObject.h"

// Only what is used is declared.
class cBlendState : public MtObject {
    MT_CLASS(cBlendState)

    cBlendState(); // sets every word from a table
    virtual ~cBlendState();

    u32 unk04[32];
};

#endif
