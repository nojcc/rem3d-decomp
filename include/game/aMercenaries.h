#ifndef GAME_A_MERCENARIES_H
#define GAME_A_MERCENARIES_H

#include "game/aStageBase.h"

class cResource;

// The states that a stage of The Mercenaries runs.
extern const MtDTI* DAT_008ab7f0[];

namespace mercs {

// The base of the stages of The Mercenaries.
class aMercenaries : public aStageBase {
    MT_CLASS(aMercenaries)

    aMercenaries();
    virtual ~aMercenaries();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf4C() {
        return 0;
    }
    virtual s32 vf50() { // probably the stage's number
        return 0;
    }

    cResource* unk1A4;
    u8 unk1A8;
    s32 unk1AC;
    s32 unk1B0;
};

} // namespace mercs

#endif
