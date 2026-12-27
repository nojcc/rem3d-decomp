#ifndef GAME_U_CHARA_BASE_H
#define GAME_U_CHARA_BASE_H

#include "game/cCharaStateManager.h"
#include "game/uGameModel.h"

namespace mercs {

// The base of the characters.
class uCharaBase : public uGameModel {
    MT_CLASS(uCharaBase)

    virtual void vf80() {
    } // removed from every vtable in the image
    virtual void vf84() {
    } // removed from every vtable in the image
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C() {
    } // removed from every vtable in the image
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();

    void FUN_004fafc8(const MtVector3& pos);
    void FUN_004fb548(u32 arg1, u32 arg2);
    void FUN_005a99a0();
    void FUN_004faed8(f32 value, u32 arg);
    uCharaBase* FUN_004f9f58(); // probably the other character of a grapple
    void FUN_004fbee4(u32 arg1, u32 arg2);

    // Probably the ID in the registration of the object's class. The class is inferred from
    // the neighbours in the image, which are members of uCharaBase.
    u32 FUN_006fc83c() const;

    char unkC9C[0x24];
    u8 unkCC0;
    u8 mArmor;
    char unkCC2[2];
    f32 mVitality;
    u32 unkCC8;
    f32 mMaxVitality;
    char unkCD0[0x20];
    cCharaStateManager* mStateManager;
    char unkCF4[0x44];
};

// Probably the angles the unit is turned by.

} // namespace mercs

#endif
