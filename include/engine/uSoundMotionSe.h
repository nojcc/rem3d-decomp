#ifndef ENGINE_U_SOUND_MOTION_SE_H
#define ENGINE_U_SOUND_MOTION_SE_H

#include "engine/MtVector.h"
#include "engine/cUnit.h"

class cResource;
class rSoundMotionSe;
class uModel;

// Plays the sounds that the sequences of a model's motions call for.
class uSoundMotionSe : public cUnit {
    MT_CLASS(uSoundMotionSe)

    // How many motions of the model are read. The name is ours.
    static const u32 MOTION_NUM = 8;

    uSoundMotionSe();
    virtual ~uSoundMotionSe();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
        vf40();
    }
    virtual void vf20();
    virtual void vf40(); // probably sets it up
    // The original has zero in the slot of vf44: nothing is known of its body.
    virtual void vf44();
    virtual void vf48(cResource* se, u32 id, MtObject* owner, const MtVector3& pos);
    virtual void vf4C(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint);

    // The accessors of the property MotionSe.
    cResource* FUN_0023a5bc();
    void FUN_0023a5c4(rSoundMotionSe* resource);

    void FUN_0023a668(); // plays the sounds called for
    void FUN_0023a854(); // reads the values of the motions' sequences

    // The functions of the events "All ON", "All OFF" and "All REVERS".
    void FUN_0023ae8c();
    void FUN_0023aecc();
    void FUN_0023af48();

    s8 FUN_0023af0c(u32 no); // whether the bit is muted

    u8 unk30;            // which of a motion's sequences is read
    u8 unk31;            // the first bit that calls for a sound
    u8 unk32;            // how many bits do
    bool* mpDebugSeMute; // one for each of them
    uModel* mpTarModel;
    rSoundMotionSe* mpMotionSe;
    u8 unk40;              // a bit for each motion that is read
    u32 unk44[MOTION_NUM]; // the values of the motions' sequences
    u32 unk64[MOTION_NUM]; // those of the frame before
    u32 unk84[MOTION_NUM]; // the bits that have been set
    bool mDebugIgnoreAttributeSe;
    u32 mDebugAttributeId;
    bool mDebugMotSelect;
    bool mDebugMotBase;
    bool mDebugMotBlend1;
    bool mDebugMotBlend2;
    bool mDebugMotBlend3;
    bool mDebugMotBlend4;
    bool mDebugMotBlend5;
    bool mDebugMotBlend6;
    bool mDebugMotBlend7;
    bool mDebugHitInfo;
};

#endif
