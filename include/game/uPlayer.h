#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "engine/MtBitArray.h"
#include "engine/cScopedResource.h"
#include "engine/rCameraList.h"
#include "game/Unk005f2150.h"
#include "game/Unk00899590.h"
#include "game/UnkCallback.h"
#include "game/cActionCommand.h"
#include "game/cBioItemPack.h"
#include "game/cCharaEffect.h"
#include "game/cCharaStateManager.h"
#include "game/cNeckControl.h"
#include "game/cSkillManager.h"
#include "game/rAttackParam.h"
#include "game/rCnsWaistControl.h"
#include "game/uCharaBase.h"
#include "game/uCnsWaistControl.h"

namespace mercs {

class Unk0089211c;
struct Unk00583d28;
struct Unk005861f4;
struct Unk00586298;
class cDyingControl;
class cPlayerActionOffset;
class uCameraManage;
class uLaserSight;

// What each kind of player has of its own; what the second value is for is not known. The name is ours.
struct Unk0058a380 {
    f32 unk00;
    f32 unk04;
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
    void FUN_00588f94(u32 id);     // probably starts the attack of a number; 0 is the knife's
    void FUN_00588dc8(const rAttackParam::AttackParam* attack);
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
    bool FUN_0058a968(); // the same test as FUN_0058a9e4
    void FUN_00583460(u32 flags);
    void FUN_005839d4(MtObject* user); // counts mInvincibleCount down
    void FUN_00583a80(MtObject* user); // counts mInvincibleCount up
    void FUN_00585524();               // probably ends its move and its turn at once
    void FUN_005860a4(u8 status);      // sets mLowerStatus
    void FUN_0058670c();               // probably enters the state an action command asked for
    bool FUN_00586fd4();               // probably whether one of three action commands is up
    bool FUN_00587470();               // probably enters state 2 if it may
    // Probably adds to mVitality, with the sound of it if asked.
    void FUN_00583d3c(f32 value, bool isSound);
    bool FUN_005839e4();              // probably hides or shows the laser sight
    s8 FUN_00583d1c();                // unkF4B
    void FUN_00586108();              // sets unkF4B
    void FUN_00586114(u8 status);     // sets mUpperStatus
    void FUN_00586180(f32 time);      // probably eases the waist back over a time in frames
    uCnsWaistControl* FUN_005861e4(); // the waist control in use
    void FUN_00586568();              // probably clears what an action left
    void FUN_005865d8();              // probably puts it at the place and angle it keeps
    void FUN_00586630(u8 status);     // sets mActiveStatus
    // Probably sets a motion of the weapon in hand.
    void FUN_0058667c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5);
    void FUN_00586700(f32 angle);                             // sets the waist's turn
    void FUN_00587730(f32 time);                              // starts unkD54
    void FUN_0058787c();                                      // ends the effects of unkF58
    void FUN_00587930(rMotionList* list, rMotionList* list2); // probably takes another's motions
    bool FUN_005879a8(const MtVector3& target, f32 radius);   // probably asks the laser sight
    // Sets a motion and remembers it for its layer, or only remembers it while the lower body is taken.
    void FUN_00586038(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed);
    void FUN_005842a0(bool isAim); // probably goes back to the motions of standing
    void FUN_005884ec();
    void FUN_005874b0(s32 state);           // probably puts up the action command of a state, or takes it down at -1
    void FUN_00587740(bool isOn, bool arg); // probably goes into the view of its scope, or out of it
    // Probably whether its attack has hit something, with what follows a hit.
    bool FUN_00586dec(u32 arg1, u32 serial);
    s32 FUN_00587fb8(u32 state, u8 no); // probably the number of the voice or motion for a reaction, or -1
    bool FUN_005830fc();                // probably a frame of the turn; false once it has ended
    void FUN_00587288(uCharaBase* chara, u32 arg1, u32 arg2);
    void FUN_0058428c(bool on); // passes it to the laser sight, if there is one
    void FUN_005879cc();        // probably fires the weapon that is held
    // Probably how far to turn so that the laser sight's ray meets the point, seen from above.
    f32 FUN_00582c70(const MtVector3& target);
    void FUN_004febb4();
    void FUN_00583d28(const Unk00583d28& data);
    void FUN_005861f4(const Unk005861f4& data);
    void FUN_00586298(const Unk00586298& data);
    u32 FUN_00588194(const Unk00498bf0* hit);             // probably how a hit is taken
    void FUN_00581b54(const MtVector3& target, f32 time); // probably turns to face a point
    void FUN_00581bfc(f32 angle, f32 time);               // probably turns to an angle
    // Probably starts a move to the offset beside the target, the offset turned half a turn past the angle.
    void FUN_005882d4(const MtVector3& target, f32 angle, f32 time, const MtVector3& offset, bool isHeight);
    void FUN_00588270();
    void FUN_00585588(); // probably what is done once it has been hit
    void FUN_00586b24();
    u32 FUN_0058a378(); // zero
    bool FUN_00589400();
    void FUN_0058446c(f32 angle);                   // turns the waist up or down
    void FUN_00581b3c(bool on);                     // bit 0 of mPlayerFlag
    void FUN_0058a950(bool on);                     // bit 1 of mPlayerFlag
    void FUN_005878ec(cResource* resource, u32 no); // sets one of mCameraList
    void FUN_0058852c(cResource* resource, u32 no); // sets one of mWaistParams
    s32 FUN_0070dce8(bool arg) const;               // probably the number of a set of motions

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
    MtBitArray<32> mPlayerFlag;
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
    Unk005f2150<MtVector3> unkEF8; // probably a move to a place
    Unk005f2150<f32> unkF28;       // probably a turn to an angle
    u32 unkF3C;
    f32 unkF40;
    s32 unkF44;
    u8 unkF48;
    s8 unkF49;
    u8 unkF4A;
    s8 unkF4B;
    OwnedPtr<Unk0089211c> unkF4C;
    f32 unkF50;
    OwnedPtr<cDyingControl> mDyingControl;
    // The handle of some effects, with a byte that is cleared when they are ended. The name of the type is ours.
    struct UnkF58 {
        UnkF58() : unk08(0) {
        }
        cCharaEffect::Handle mHandle;
        u8 unk08;
    } unkF58;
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
