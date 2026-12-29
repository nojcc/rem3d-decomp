#ifndef DEMO_C_NECK_CONTROL_H
#define DEMO_C_NECK_CONTROL_H

#include "engine/MtPropertyList.h"
#include "demo/Unk004662dc.h"

class uModel;

namespace app {

void FUN_00466220();

// The member names that are words are our translations of the property labels. The names of the nested helper types
// and of the inline helpers are ours too.
class cNeckControl : public MtObject {
    MT_CLASS(cNeckControl)

    // Probably the place to look at when there is no target.
    static const MtVector3 DAT_0091dfd0;

    // Probably the limits of one bone of the neck.
    class NeckControlInfo : public MtObject {
        MT_CLASS(NeckControlInfo)

        NeckControlInfo() {
        }
        NeckControlInfo(bool active, u32 boneNo, f32 up, f32 down, f32 left, f32 right, f32 startRate);
        virtual ~NeckControlInfo() {
        }
        virtual void vf10(MtPropertyList* list);

        static void operator delete[](void* p) {
            DTI.getAllocator()->memFree(p);
        }

        bool mActive;
        u32 mBoneNo;
        f32 mLimitUp;
        f32 mLimitDown;
        f32 mLimitLeft;
        f32 mLimitRight;
        f32 mStartRate;
    };

    // Probably how far one bone is turned: vertically and horizontally.
    struct Unk40Element {
        f32 v;
        f32 h;
    };

    // Probably where on a model the neck looks.
    struct Unk10 {
        uModel* mpModel;
        s32 mNo;
        MtVector3 mOffset;
    };

    struct Unk38 {
        Unk38() : unk0(0), unk4(0) {
        }
        ~Unk38() {
            delete[] unk0;
        }

        NeckControlInfo* unk0;
        s32 unk4; // probably the number of elements
    };

    struct Unk40 {
        Unk40() : unk0(0), unk4(0) {
        }
        ~Unk40() {
            delete[] unk0;
        }

        Unk40Element* at(u32 index) const {
            return &unk0[index];
        }

        Unk40Element* unk0;
        s32 unk4; // probably the number of elements
    };

    struct Unk68 {
        Unk68(void (*func)()) : unk0(func) {
        }

        void (*unk0)();
    };

    cNeckControl();
    virtual ~cNeckControl();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(void* joint); // probably turns one joint of the neck
    // The original's slots 0x1C and 0x20 hold the functions of uModel::Constraint::vf1C and vf20.
    virtual bool vf1C();
    virtual bool vf20();
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();

    // Probably aims the neck at a model, blending over time.
    void FUN_003ed320(uModel* model, f32 time);
    // Sets mActive and starts a blend over time.
    void FUN_003ef9fc(bool active, f32 time);
    // The bone array's setter.
    void FUN_003ef9b8(const NeckControlInfo* info, s32 index);
    // Sums the limits of all the bones into mTotalUp to mTotalRight.
    void FUN_003ed388();

    // Starts blending over time, unless time is negative. Probably: unk6C is the blend's state, unk70 its length
    // and unk74 the time passed.
    void startBlend(f32 time) {
        if (time >= 0.0f) {
            unk6C = 1;
            unk70 = time;
            unk74 = -1.0f;
        }
    }

    // The bone array's getter.
    NeckControlInfo* FUN_006e4254(s32 index) const;
    // The bone array's length.
    s32 FUN_006e41b4() const;
    // The bone array's resize, which does nothing.
    void FUN_003ed31c(s32 num);
    // The up total in degrees.
    f32 FUN_003ed284();
    // Only sums again: the up total cannot be set.
    void FUN_003ed2ac(f32 degrees);
    // The down total in degrees.
    f32 FUN_003ed224();
    // Only sums again: the down total cannot be set.
    void FUN_003ed384(f32 degrees);
    // The left total in degrees.
    f32 FUN_003ed244();
    // Only sums again: the left total cannot be set.
    void FUN_003ed2a4(f32 degrees);
    // The right total in degrees.
    f32 FUN_003ed264();
    // Only sums again: the right total cannot be set.
    void FUN_003ed2a8(f32 degrees);
    // The mode.
    u8 FUN_003ee880();
    // Sets the mode if it is below 3.
    void FUN_003ee888(u32 mode);
    // How far the neck may turn this frame toward angle. Probably.
    f32 FUN_003ed2b0(f32 angle);

    MtObject* mpOwner;
    u8 mMode;
    u32 unk0C;
    Unk10 unk10;
    MtVector3 mTargetPos;
    Unk38 unk38; // probably the bones the neck turns
    Unk40 unk40; // probably their angles
    f32 mTotalV;
    f32 mTotalH;
    u32 unk50; // probably the number of bones in use
    bool mActive;
    u32 unk58;
    u32 unk5C;
    f32 unk60;
    f32 unk64;
    Unk68 unk68;
    s32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 mSpeed;
    f32 mSpeedSmall;
    Unk00455380 unk80;
    f32 mStareRate;
    f32 mAngleH;
    f32 mAngleV;
    // The sums of the limits of all the bones, in radians.
    f32 mTotalUp;
    f32 mTotalDown;
    f32 mTotalLeft;
    f32 mTotalRight;
    f32 mSearchUp;
    f32 mSearchDown;
    f32 mSearchLeft;
    f32 mSearchRight;
    MtVector3 mEyeOffset;
    MtVector3 mEyeFrom;
    MtVector3 mEyeTo;
};

} // namespace app

#endif
