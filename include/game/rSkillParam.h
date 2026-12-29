#ifndef GAME_R_SKILL_PARAM_H
#define GAME_R_SKILL_PARAM_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

class cSkillEffect;

// Probably the effects of the skills.
class rSkillParam : public cResource {
    MT_CLASS(rSkillParam)

    class SkillParam : public MtObject {
        MT_CLASS(SkillParam)

        SkillParam();
        explicit SkillParam(u32 no);
        virtual ~SkillParam();
        virtual void vf10(MtPropertyList* list);

        u32 mNo;         // 0xffffffff where no number was given
        MtArray mEffect; // of cSkillEffect, three
    };

    rSkillParam() : mParam(false) {
        mAttr = 22;
        mParam.deleteAll();
    }
    virtual ~rSkillParam();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const;
    virtual bool vf24(); // makes thirty empty entries
    virtual bool vf2C(MtStream& stream);
    // The three slots are empty in the image.
    // The original has zero in the slots of vf30, vf34 and vf38: nothing is known of their bodies.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(); // frees the entries
    // A slot the vtable has; nothing is known of the function.
    virtual void vf40();

    // The entry at no, or 0.
    SkillParam* FUN_005a93b4(u32 no);

    MtArray mParam; // of SkillParam
    char unk74[4];
};

class cSkillEffect : public MtObject {
    MT_CLASS(cSkillEffect)

    struct Value { // the name is ours
        s8 unk00;
        u16 unk02;
        f32 unk04[3];
    };

    cSkillEffect() {
        mValue.unk00 = -1;
        mValue.unk02 = 1;
        mValue.unk04[0] = 0.0f;
        mValue.unk04[1] = 0.0f;
        mValue.unk04[2] = 0.0f;
    }
    virtual ~cSkillEffect();
    virtual void vf10(MtPropertyList* list);

    Value mValue;
};

} // namespace mercs

#endif
