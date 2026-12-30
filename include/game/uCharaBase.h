#ifndef GAME_U_CHARA_BASE_H
#define GAME_U_CHARA_BASE_H

#include "engine/MtBitArray.h"
#include "engine/cRemoteProcedure.h"
#include "game/Owned.h"
#include "game/Unk00899590.h"
#include "game/cCharaEffect.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cObjectAdjust.h"
#include "game/cSkipModel.h"
#include "game/cStageAdjust.h"
#include "game/uBioSoundMotionSe.h"
#include "game/uGameModel.h"

class uSoundStream;

namespace mercs {

class cAttackParam;
class cCameraCumberControl;
class cHitInfoPool;
class cNetInterpMove;
class cSwitchParts;
class cZoneUser;

class uCharaBase;

// What cHitInfoPool holds: a hit on a character. Only the members used are declared; the name is ours.
struct Unk00498bf0 {
    // Probably the number of the attack. The name is ours.
    u32 getAttackNo() const {
        return unk44 & 0xff;
    }

    char unk00[0x8];
    MtVector3 unk08;   // probably where it struck
    MtVector3 unk18;   // probably the direction it comes in
    MtVector3 unk28;   // probably the normal there
    uCharaBase* unk38; // probably who it comes from
    uCharaBase* unk3C; // probably what struck
    u32 unk40;         // probably the number of the joint struck
    u32 unk44;         // its low byte is probably the number of the attack
    f32 unk48;
    char unk4C[0xc];
    u32 unk58; // flags
    u32 unk5C; // flags
    char unk60[0x10];
    f32 unk70; // probably the damage
    char unk74[0x10];
    f32 unk84; // probably how long it holds what it struck
};

// A word read as an integer or as a number. The names are ours.
union UnkValue {
    u32 i;
    f32 f;
};

// Three numbers that, unlike MtVector3, are copied and returned as a block: the angles a unit is turned by, and
// also a velocity. The name is ours.
struct __attribute__((aligned(8))) UnkAngle {
    f32 x, y, z;
    UnkValue unk0C; // probably padding

    UnkAngle() {
    }
    UnkAngle(const MtVector3& v) : x(v.x), y(v.y), z(v.z) {
        unk0C.f = 0.0f;
    }
    operator MtVector3() const {
        return MtVector3(x, y, z);
    }
};

// The base of the characters. Members named mXxx have their property's name; the others are named after their
// offsets.
// Not MT_CLASS: operator delete is not inline here.
class uCharaBase : public uGameModel {
    MT_CLASS_COMMON;
    static MyDTI DTI;
    static void operator delete(void* p);

    // What unkD28 points at. Probably shares the character with the other players. Only the members used are
    // declared.
    class cNetSyncData : public cRemoteProcedure {
      public:
        cNetSyncData(uCharaBase* owner, u32 id) : mpChara(owner), unk64(0.0f), unk68(0.0f) {
            FUN_0025eb64(id, "");
        }
        virtual ~cNetSyncData();
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);

        void FUN_004edc5c(); // moves unk68 towards 1

        uCharaBase* mpChara; // the name is ours
        f32 unk64;
        f32 unk68;
    };

    uCharaBase();
    virtual ~uCharaBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual const char* getName();
    virtual void vf3C();
    virtual bool vf68(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed);
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf7C();
    // The original has zero in the slots of vf80, vf84 and vf9C: nothing is known of their bodies.
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual u32 vf94(const Unk00498bf0& hit); // probably how it takes a hit; vfA8 returns it
    virtual f32 vf98(const Unk00498bf0& hit); // probably the damage of a hit
    virtual void vf9C();
    virtual MtVector3 vfA0() const; // probably the place it is aimed at
    virtual bool vfA4() const;      // bit 1 of unkCB0
    virtual u32 vfA8(const Unk00498bf0& hit);
    virtual void vfAC(u32 no); // sets unkCC0
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
    virtual void vfB8(const Unk00498bf0& hit, uCharaBase* target); // on the character that hit
    virtual void vfBC(const Unk00498bf0& hit);                     // on the character that was hit

    // Adds to mVitality, keeps it between 0 and mMaxVitality and drops the fraction; returns it with the fraction.
    f32 FUN_004ed0f8(f32 value);
    void FUN_004ed208(f32 value);             // sets mVitality to the value without its fraction
    void FUN_004ef214(f32 value);             // sets mMaxVitality to the value without its fraction
    void FUN_004ef230(const MtVector3& move); // probably moves it and what goes with it
    void FUN_004ef364();
    void FUN_004ef5b8(const MtVector3& move); // probably adds to the move of the frame
    void FUN_004ef72c();                      // called when unkD28's unk68 is back at 0
    f32 FUN_004e6cb4(const MtVector3& pos);   // probably the direction to a point
    void FUN_004fafc8(const MtVector3& pos);
    // Probably turns towards a point by at most step; true when it is within margin steps of it.
    bool FUN_004e6658(const MtVector3& to, f32 step, f32 margin);
    void FUN_004fb548(u32 arg1, u32 arg2);
    void FUN_005a99a0();
    void FUN_004faed8(f32 value, u32 arg);
    uCharaBase* FUN_004f9f58(); // probably the other character of a grapple
    u32 FUN_0070dd3c() const;   // probably 1 if it is of a certain class
    void FUN_0058789c();
    void turnAbout(UnkAngle angle) { // the name is ours
        FUN_00639fe4(angle.y);
    }
    void FUN_004fb7c0(u32 arg);
    void FUN_005ed948(); // probably turns unkCFC off
    bool FUN_006fcb10() const;
    bool FUN_006fcb84() const; // probably whether something has hit it
    void FUN_004ef9b4(s32 id); // sets mNetOriginalHostPlayerSerialID
    // The name is ours. The original has no code of its own for it: the linker put its one instruction in place of
    // the calls.
    s32 getNetOriginalHostPlayerSerialID() const;
    void FUN_004fb04c(u32 arg1, u32 arg2);

    // Probably the ID in the registration of the object's class. The class is inferred from
    // the neighbours in the image, which are members of uCharaBase.
    u32 FUN_006fc83c() const;
    bool FUN_006fc884() const; // probably whether its time stands still

    // The names are ours.
    u32 getSerialID() const { // the name is ours, after the property's
        return unkCBC;
    }
    bool isFlag(u32 bit) const {
        return (unkCB0.mWords[0] & bit) != 0;
    }
    bool isUnkCB0() const {
        return isFlag(1);
    }

    Unk00899590<uCharaBase> unkC9C;
    MtBitArray<32> unkCB0; // probably flags
    u32 unkCB4;
    u32 unkCB8;
    u32 unkCBC; // property mSerialID
    u8 unkCC0;
    u8 mArmor;
    f32 mVitality;
    f32 unkCC8;
    f32 mMaxVitality;
    MtVector3 unkCD0;
    s32 mFirstStateNo;
    s32 mArrangeParamNo;
    u8 unkCE8;
    s32 mNetOriginalHostPlayerSerialID;
    // The constructor makes what these point at and the destructor deletes it.
    OwnedPtr<cCharaStateManager> mStateManager;
    OwnedPtr<cObjectAdjust> mObjectAdj;
    OwnedPtr<cStageAdjust> mStageAdj;
    OwnedPtr<cFightCollision> mAttackCollision;
    OwnedPtr<cFightCollision> mDamageCollision;
    OwnedPtr<cFightCollision> mBoundingDamageCollision;
    OwnedPtr<cHitInfoPool> mHitInfoPool;
    OwnedPtr<cAttackParam> mAttackParam;
    OwnedPtr<cSwitchParts> mSwitchParts;
    OwnedPtr<cSkipModel> mSkipModel;
    OwnedPtr<cCharaEffect> mCharaEffect;
    OwnedPtr<uBioSoundMotionSe> mMotionSe;
    OwnedPtr<uSoundStream> mStream;
    OwnedPtr<cZoneUser> mZoneUser;
    OwnedPtr<cNetSyncData> unkD28;
    OwnedPtr<cNetInterpMove> mNetInterpMove;
    OwnedPtr<cCameraCumberControl> mCameraCumberControl; // derived classes' members start at 0xd34
};

f32 FUN_004e6230(f32 angle); // probably brings an angle into -pi to pi

// Probably the matrix of something at pos that faces dir.
MtMatrix FUN_004e6444(MtVector3 dir, const MtVector3& pos);

// Probably the angle of dir as matrix sees it, of 0x1000 in a turn.
u32 FUN_004e6728(const MtMatrix& matrix, const MtVector3& dir);

// Probably the direction from one point to another, as seen by something that faces the angle.
f32 FUN_004e6390(const MtVector3& from, const MtVector3& to, f32 angle);

// Probably the angles the unit is turned by.

// The name is ours.
inline f32 getDirection(const MtVector3& from, const MtVector3& to, UnkAngle angle) {
    return FUN_004e6390(from, to, angle.y);
}

} // namespace mercs

#endif
