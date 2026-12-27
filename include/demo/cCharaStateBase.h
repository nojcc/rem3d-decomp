#ifndef DEMO_C_CHARA_STATE_BASE_H
#define DEMO_C_CHARA_STATE_BASE_H

#include "engine/MtObject.h"

namespace app {

class uCharaBase;

// The base of the states of the characters.
class cCharaStateBase : public MtObject {
    MT_CLASS(cCharaStateBase)

    cCharaStateBase(u8 unk0C, u32 unk08);
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(uCharaBase* chara, u32 arg, const void* param); // probably enters the state
    virtual void vf1C(uCharaBase* chara);
    virtual void vf20(uCharaBase* chara);
    virtual void vf24(uCharaBase* chara);
    virtual void vf28(uCharaBase* chara);
    virtual void vf2C(uCharaBase* chara);
    virtual void vf30(uCharaBase* chara);

    u32 FUN_006e5428() const;    // probably the step of the state
    void FUN_003f39a4(u32 step); // probably sets it
    void FUN_003f39c4();

    u32 unk04;
    u32 unk08;
    u8 unk0C;
};

} // namespace app

#endif
