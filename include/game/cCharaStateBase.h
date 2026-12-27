#ifndef GAME_C_CHARA_STATE_BASE_H
#define GAME_C_CHARA_STATE_BASE_H

#include "engine/MtObject.h"

namespace mercs {

class uCharaBase;

// The base of the states of the characters.
class cCharaStateBase : public MtObject {
    MT_CLASS(cCharaStateBase)

    cCharaStateBase(u8 unk0C, u32 unk08);
    virtual ~cCharaStateBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param); // probably enters the state
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    u32 FUN_006ffb90() const;    // probably the step of the state
    void FUN_0050c860(u32 step); // probably sets it
    s32 FUN_006ffbbc() const;    // probably the step within the step
    void FUN_0050c948(u32 arg);  // probably sets it
    void FUN_0050c880();         // probably ends the state

    u32 unk04;
    u32 unk08;
    u8 unk0C;
};

} // namespace mercs

#endif
