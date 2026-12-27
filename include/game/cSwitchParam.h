#ifndef GAME_C_SWITCH_PARAM_H
#define GAME_C_SWITCH_PARAM_H

#include "engine/MtObject.h"
#include "engine/MtString.h"

namespace mercs {

// 32 bytes. One set of a model's parts. Its functions are not written yet; the names of its members are ours.
class cSwitchParam : public MtObject {
    MT_CLASS(cSwitchParam)

    // The parts the set turns on, one bit each, and its name. The names are ours.
    struct Set {
        void FUN_00502314() {
            for (u32 i = 0; i < 4; i++) {
                mBits[i] = 0;
            }
            mName = "";
        }

        u32 mBits[4];
        MtString mName;
    };

    cSwitchParam() {
        mSet.FUN_00502314();
    }
    virtual ~cSwitchParam();
    virtual void vf10(MtPropertyList* list);

    Set mSet;
    MtString unk18;
    bool unk1C; // set for the sets named Default and Sequence
};

} // namespace mercs

#endif
