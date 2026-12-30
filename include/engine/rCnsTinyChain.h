#ifndef ENGINE_R_CNS_TINY_CHAIN_H
#define ENGINE_R_CNS_TINY_CHAIN_H

#include <string.h>

#include "engine/MtMatrix.h"
#include "engine/rConstraint.h"

class rCnsTinyChain : public rConstraint {
    MT_CLASS(rCnsTinyChain)

    // What a file starts with.
    struct Unk68 {
        Unk68() : magic(0x435443 /* "CTC" */), version(20) {
        }
        u32 magic;
        u32 version;
    };
    // What follows mID and mPri: how many entries each of the two tables has, then the values that uCnsTinyChain
    // takes over. A member that becomes one of its properties has that property's name.
    struct Unk70 {
        u32 mGroupNum;
        u32 mNodeNum;
        u32 mAttr;
        f32 mStepTime;
        f32 mGravityScaling;
        f32 mGlobalDamping;
        f32 mSpringScaling;
        f32 mWindScaling;
        u8 mSolveStrNum;
        u8 mSolveAngNum;
        u8 mSolveMdlColNum;
        u8 mSolveSelColNum;
        u8 mSolveScrColNum;
        u8 mSolveChnColNum;
        u8 unk26[2];
    };

    // A group of chains; its nodes follow those of the groups before it in the other table. The names of the two
    // structs are ours.
    struct Unk98 {
        u32 mNodeNum;
        u32 mAttr;
        u32 mColAttribute;
        u32 mColGroup;
        u32 mColType;
        u32 unk14;
        MtFloat3 mGravity;
        u32 unk24;
        f32 mDamping;
        f32 mTransForceCoef;
        f32 mSpringCoef;
        f32 mWindCoef;
        f32 mLimitForce;
        f32 mFrictionCoef;
        f32 mReflectCoef;
        u32 unk44;
    };

    // A joint of a chain.
    struct Unk9C {
        u8 mJointNo;
        u8 mAttr;
        u8 mAttach;
        u8 mRotMode;
        u8 mAngleMode;
        u8 mRefJntNo;
        u8 mShapeObject;
        u8 mShapeScroll;
        f32 mR;
        u32 unk0C;
        MtMatrix mAngleAxis;
        f32 mAngleLimit;
        f32 mMass;
        f32 mElasticCoef;
        u32 unk5C;
    };

    rCnsTinyChain() {
        mAttr = 16;
        memset(&unk70, 0, sizeof(unk70));
        unk98 = 0;
        unk9C = 0;
    }
    virtual ~rCnsTinyChain();
    virtual void vf10(MtPropertyList* list) {
        rConstraint::vf10(list);
    }
    virtual const char* vf1C() const {
        return "ctc";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C();

    Unk68 unk68;
    Unk70 unk70;
    Unk98* unk98; // unk70.mGroupNum entries
    Unk9C* unk9C; // unk70.mNodeNum entries
};

#endif
