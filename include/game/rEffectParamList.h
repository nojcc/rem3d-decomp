#ifndef GAME_R_EFFECT_PARAM_LIST_H
#define GAME_R_EFFECT_PARAM_LIST_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"

namespace mercs {

// Probably the name of one of the lines an effect can move along.
const char* FUN_005d9b60(u8 line);

// The member names that are words are the property labels.
class rEffectParamList : public cResource {
    MT_CLASS(rEffectParamList)

    // Probably how one effect is set up.
    class EffectParam : public MtObject {
        MT_CLASS(EffectParam)

        EffectParam();
        virtual ~EffectParam();
        virtual void vf10(MtPropertyList* list);

        // The property "Select Efl".
        void FUN_005c7ae4();
        // The accessors of the property MoveLineName.
        const char* FUN_00712c04() const;
        void FUN_005c7ae8(const char* name);

        MtString mEltName;
        MtString mEflName;
        MtString unkC;
        s32 mMoveLine;
        u32 unk14;
        s32 mJointNo;
        u32 mFlag;
        f32 mSpeed;
        f32 mScale;
        MtVector3 mOfsPos;
        MtVector3 mOfsAngle;
    };

    virtual ~rEffectParamList();
    virtual void vf10(MtPropertyList* list);

    MtArray mParamSets;
    u32 unk74;
};

} // namespace mercs

#endif
