#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "engine/cScopedResource.h"
#include "engine/rCameraList.h"
#include "game/Unk00899590.h"
#include "game/UnkCallback.h"
#include "game/cActionCommand.h"
#include "game/cBioItemPack.h"
#include "game/cCharaEffect.h"
#include "game/cCharaStateManager.h"
#include "game/cNeckControl.h"
#include "game/cSkillManager.h"
#include "game/rCnsWaistControl.h"
#include "game/uCharaBase.h"
#include "game/uCnsWaistControl.h"

namespace mercs {

class Unk0089211c;
class cDyingControl;
class cPlayerActionOffset;
class uCameraManage;
class uLaserSight;

// What each kind of player has of its own; only the first member is known. The name is ours.
struct Unk0058a380 {
    f32 unk00;
};

// The base of the players: uPl<kind> makes each one. Members named mXxx have their property's name; the others are
// named after their offsets.
class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    uPlayer();
    virtual ~uPlayer();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual bool vf68(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed);
    virtual Unk004e8b24List vf70() const = 0;
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vf94(const Unk00498bf0& hit);
    virtual f32 vf98(const Unk00498bf0& hit);
    virtual bool vfA4() const;
    virtual void vfAC(u32 no);
    virtual void vfBC(const Unk00498bf0& hit);
    virtual const Unk0058a380* vfC0(); // none here

    uCameraManage* FUN_005861c4(); // the camera it is seen through
    void FUN_00588f94(u32 arg);
    void FUN_005a9978();
    bool FUN_0058322c();
    bool FUN_0070d894(u32 no) const; // probably whether it may begin an action, of two kinds
    bool FUN_0070d968() const;
    bool FUN_0070d710() const; // the same body as FUN_0070d968
    f32 FUN_0070d9fc() const;
    bool FUN_0070da70(bool arg) const;
    s8 FUN_0070db20() const; // whether the neck control is on
    bool FUN_0070db2c() const;
    s32 FUN_0070dbd0() const; // probably the number of a set of motions
    bool FUN_0058a9e4();

    // The accessors of the properties. The names are ours.
    rCameraList* FUN_0070db14(u32 no) const;              // mCameraList
    u32 FUN_0070dd20() const;                             // the length of mCameraList
    void FUN_005884e4(u32 num);                           // does nothing
    rCnsWaistControl* FUN_00588520(u32 no);               // mWaistParams
    u32 FUN_0058912c();                                   // the length of mWaistParams
    void FUN_00589138(u32 num);                           // does nothing
    uCnsWaistControl* FUN_0058911c();                     // the waist control in use
    void FUN_00589134(uCnsWaistControl* control);         // does nothing
    uCnsWaistControl* FUN_005884d8(u32 no);               // mWaistControl
    void FUN_005884e8(uCnsWaistControl* control, u32 no); // does nothing
    u32 FUN_005879a0();                                   // the length of mWaistControl
    void FUN_005879c8(u32 num);                           // does nothing

    Unk00899590<uPlayer> unkD34; // in sPlayer's list
    u8 mActiveStatus;
    u8 unkD49;
    u8 mLowerStatus;
    u8 mUpperStatus;
    u8 mRotateStatus;
    s32 mInvincibleCount;
    Unk005e535c unkD54;
    u32 mPlayerFlag;
    cCharaStateManager mUpperStateManager;
    OwnedPtr<cBioItemPack> mItemPack;
    uLaserSight* unkDE0;
    Unk005e535c unkDE4;
    Unk005e535c unkDF4;
    Unk005e535c unkE04;
    Unk005e535c unkE14;
    u32 unkE24;
    MtVector2 mMoveAnalog;
    MtVector2 mRotateAnalog;
    MtVector2 mAimAnalog;
    bool mIsRun_Net;
    bool mIsAim_Net;
    u32 unkE44;
    MtVector2 mWaistRotate;
    MtVector2 unkE50;
    OwnedPtr<cNeckControl> unkE58;
    Unk005e535c unkE5C;
    OwnedPtr<uCnsWaistControl> mWaistControl[2];
    u32 mActiveWaistControlIndex;
    u32 unkE78;
    char unkE7C[0x24];
    u32 unkEA0;
    MtVector3 unkEA8;
    MtVector3 unkEB8;
    OwnedPtr<uModel> mBodyDouble; // property BodyDouble
    OwnedPtr<cActionCommand> unkECC;
    u32 unkED0;
    s32 unkED4;
    u32 unkED8;
    u32 unkEDC;
    MtVector3 unkEE0;
    f32 unkEF0;
    u32 unkEF4;
    MtVector3 unkEF8;
    MtVector3 unkF08;
    UnkCallback unkF18;
    u32 unkF24;
    f32 unkF28; // probably the angle a turn starts from
    f32 unkF2C; // probably the angle it goes to
    UnkCallback unkF30;
    u32 unkF3C;
    f32 unkF40;
    s32 unkF44;
    u8 unkF48;
    u8 unkF49;
    u8 unkF4A;
    u8 unkF4B;
    OwnedPtr<Unk0089211c> unkF4C;
    f32 unkF50;
    OwnedPtr<cDyingControl> mDyingControl;
    cCharaEffect::Handle unkF58;
    u8 unkF60;
    OwnedPtr<cPlayerActionOffset> unkF64;
    cScopedResource<rCameraList> mCameraList[16];
    u8 unkFE8;
    cScopedResource<rCnsWaistControl> mWaistParams[4];
    OwnedPtr<cSkillManager> mSkillManager;
};

// Probably whether motion 0 or 1 has passed a key of its sequence with the bit. The name is ours.
template <u32 BIT> inline bool isSequence(const uPlayer* player) {
    bool on = player->mMotion[0].mSequence[0] & BIT;
    const uModel::Motion* motion = &player->mMotion[1];
    if (motion) {
        on = on || (motion->mSequence[0] & BIT);
    }
    return on;
}

} // namespace mercs

#endif
