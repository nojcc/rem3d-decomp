#ifndef GAME_U_WEAPON_H
#define GAME_U_WEAPON_H

#include "game/cCameraControlInfo.h"
#include "game/cCharaEffect.h"
#include "game/uItem.h"

namespace mercs {

class uWeapon : public uItem {
    MT_CLASS(uWeapon)

    // What a class of weapon is made with: each class has one of its own. The names are ours.
    class UnkC4 {
      public:
        f32 unk00;
        f32 unk04;
        f32 unk08;
        f32 unk0C;
        u32 unk10;
        MtVector3 unk18; // vfE0 gives it times ten, as unk48 to unk78 are given
        MtVector3 unk28;
        MtVector3 unk38;
        MtVector3 unk48;
        MtVector3 unk58;
        MtVector3 unk68;
        MtVector3 unk78;
        cCameraControlInfo unk88;
    };

    uWeapon();
    virtual void vf2C(cDraw* context);
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const { // none here
        return Unk004e8b24List();
    }
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const {
        return Unk004e8b24List();
    }
    // What the class is made with, if anything.
    virtual UnkC4* vfC4() const {
        return 0;
    }
    virtual f32 vfC8();                 // unk00
    virtual f32 vfCC();                 // unk04
    virtual f32 vfD0();                 // unk08
    virtual f32 vfD4();                 // unk0C, 1 without
    virtual u32 vfD8();                 // unk10
    virtual cCameraControlInfo* vfDC(); // unk88
    virtual MtVector3 vfE0();           // unk18; probably where it is put when thrown
    virtual MtVector3 vfE4();           // unk28; probably the angles it is put at
    virtual MtVector3 vfE8();           // unk38, ones without; probably a scale
    virtual MtVector3 vfEC();           // unk48
    virtual MtVector3 vfF0();           // unk58
    virtual MtVector3 vfF4();           // unk68
    virtual MtVector3 vfF8();           // unk78
    virtual f32 vfFC() const {          // probably a motion frame
        return 0.0f;
    }
    virtual u32 vf100() const {
        return 0;
    }
    virtual f32 vf104() const {
        return 0.0f;
    }
    virtual s32 vf108(u32 arg) const {
        return -1;
    }

    void FUN_0058cb18(f32 frame);                                        // starts the timer unkF50
    void FUN_0058cb60();                                                 // puts a weapon where vfE0 and vfE4 have it
    void FUN_0058f434();                                                 // what vf90 does first
    s32 FUN_0058b810();                                                  // probably how many it can hold
    void FUN_0058c74c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5); // probably sets a motion
    // Probably set the weapon off for its owner: thrown at a place in a direction. The arguments' types but the
    // owner's are not certain.
    void FUN_0058d2d8(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);
    void FUN_0058e6c4(uCharaBase* owner); // probably makes it the owner's
    void FUN_0058f55c(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir, u32 arg);

    u32 unkE2C; // cleared by the constructor
    u32 unkE30; // flags
    u32 unkE34; // flags
    char unkE38[0x25];
    u8 unkE5D; // probably set for one that never runs out
    char unkE5E[0xae];
    u8 unkF0C; // set when a player sets up the attacks of a knife
    char unkF0D[0x43];
    Unk005e535c unkF50; // a timer
    char unkF60[0x20];
    cCharaEffect::Handle unkF80;
    cCharaEffect::Handle unkF88;
    char unkF90[8];
    uCharaBase* unkF98; // probably its owner
    char unkF9C[0x6c];
};

} // namespace mercs

#endif
