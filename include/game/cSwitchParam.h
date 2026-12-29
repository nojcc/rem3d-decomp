#ifndef GAME_C_SWITCH_PARAM_H
#define GAME_C_SWITCH_PARAM_H

#include "engine/MtObject.h"
#include "engine/MtString.h"

namespace mercs {

// 32 bytes. One set of a model's parts. Its functions are in rSwitchParts.cpp; the names of its members are ours,
// except mParts and mName in Set, which are properties.
class cSwitchParam : public MtObject {
    MT_CLASS(cSwitchParam)

    // Probably the model whose parts these are; only the object it holds is used.
    struct Target {
        char unk00[4];
        MtObject* mpObject;
    };

    // The parts the set turns on, one bit each, and its name. Both names are property names; the struct's is ours.
    struct Set {
        void FUN_00502314(); // empties the set

        u32 mParts[4];
        MtString mName;
    };

    cSwitchParam() : mpTarget(0) {
        mSet.FUN_00502314();
    }
    virtual ~cSwitchParam();
    virtual void vf10(MtPropertyList* list);

    Set mSet;
    Target* mpTarget;
    bool unk1C; // set for the sets named Default and Sequence
};

} // namespace mercs

#endif
