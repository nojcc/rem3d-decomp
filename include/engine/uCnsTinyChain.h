#ifndef ENGINE_U_CNS_TINY_CHAIN_H
#define ENGINE_U_CNS_TINY_CHAIN_H

#include "engine/MtGeomCapsule.h"
#include "engine/MtGeomSphere.h"
#include "engine/MtMath.h"
#include "engine/MtOBB.h"
#include "engine/MtRayY.h"
#include "engine/rCnsTinyChain.h"
#include "engine/uChain.h"
#include "engine/uCnsGroup.h"

// Chains of joints that swing and collide, as a constraint on several joints. The members' names are the property
// labels with m or mp in front; the others are named after their offsets.
class uCnsTinyChain : public uCnsGroup {
    MT_CLASS(uCnsTinyChain)

    class cChainGroup;

    // A joint of a chain.
    class cChainNode : public cNode {
        MT_CLASS(cChainNode)

        cChainNode(cChainGroup* group = 0, u32 no = 0);
        virtual ~cChainNode() {
        }
        virtual void vf10(MtPropertyList* list);

        // The accessors of the properties that have no member of their own. The names are ours.
        u32 FUN_0020d0a8() { // mAttach
            return mAttach;
        }
        void FUN_0020d0b8(u32 value) {
            mAttach = value;
        }
        u32 FUN_0020c50c() { // mRotMode
            return mRotMode;
        }
        void FUN_0020c518(u32 value) {
            mRotMode = value;
        }
        u32 FUN_0020c58c() { // mRefJntNo
            return mRefJntNo;
        }
        void FUN_0020c638(u32 value) {
            mRefJntNo = value;
        }
        MtVector3 FUN_0020c52c() { // TargetPos
            return MtVector3(mMat.v[3]);
        }
        void FUN_0020c55c(const MtVector3& pos) {
            mMat.v[3].x = pos.x;
            mMat.v[3].y = pos.y;
            mMat.v[3].z = pos.z;
        }
        u32 FUN_0020cf5c() { // mAttr
            return mAttr;
        }
        void FUN_0020d014(u32 value) {
            mAttr = value;
        }
        u32 FUN_0020cea0() { // ShapeObject
            return mShapeObject;
        }
        void FUN_0020cebc(u32 value);
        u32 FUN_0020ceb0() { // ShapeScroll
            return mShapeScroll;
        }
        void FUN_0020ced0(u32 value) {
            mShapeScroll = value;
        }
        u32 FUN_0020c520() { // mAngleMode
            return mAngleMode;
        }
        void FUN_0020c554(u32 value) {
            mAngleMode = value;
        }
        f32 FUN_0020c578() { // mAngleLimit, in degrees
            return mAngleLimit * MT_RAD_TO_DEG;
        }
        void FUN_0020c59c(f32 degrees) {
            mAngleLimit = degrees * MT_DEG_TO_RAD;
            mAngleLimit = mAngleLimit > MT_PI * 2.0f ? MT_PI * 2.0f : mAngleLimit;
            updateAngleLimit();
        }
        MtMatrix FUN_0020cf6c() { // mAngleAxisEdit: mAngleAxis where the joint is
            MtMatrix m = mAngleAxis;
            m.v[3] = mMat.v[3];
            return m;
        }
        void FUN_0020d01c(const MtMatrix& m) {
            mAngleAxis = m;
        }
        f32 FUN_0020cedc(); // mLen
        void FUN_0020cee4(f32 len) {
            mLen = len;
            updateAngleLimit();
        }
        // Keeps the cosine and the sine of half of mAngleLimit. Inline: the name is ours.
        void updateAngleLimit() {
            f32 half = mAngleLimit * 0.5f;
            unkFC = MtTableCos(half);
            unk100 = MtTableSin(half);
        }

        u32 unk08_0 : 8;
        u32 mAttr : 8;
        u32 mAttach : 8; // 1: the chain's first joint is here
        u32 mRotMode : 8;
        u32 mAngleMode : 8;
        u32 mRefJntNo : 8;
        u32 mShapeObject : 8; // 1: a sphere, 2: a capsule to the next joint
        u32 mShapeScroll : 8;
        f32 mR;
        MtMatrix mAngleAxis;
        f32 mAngleLimit; // in radians
        f32 mMass;
        f32 mElasticCoef;
        f32 mWindEff;
        cChainGroup* mpGroup;
        MtMatrix mMat;
        MtVector3 unkB0; // probably where the joint was
        MtVector3 unkC0;
        MtVector4 unkD0;
        MtVector3 unkE0; // probably the direction to the next joint at rest
        f32 mLen;
        f32 unkF4; // probably how far the next joint is now
        u32 unkF8; // probably set for a joint that does not swing
        f32 unkFC;
        f32 unk100;
        u32 unk104;
        MtVector3 unk108; // probably how far the collisions push the joint
        MtGeomCapsule unk118;
        MtGeomSphere unk150;
        u32 unk170;
    };

    // The joints of a chain.
    class cChainGroup : public cGroup {
        MT_CLASS(cChainGroup)

        cChainGroup(uCnsTinyChain* owner = 0, u32 no = 0);
        virtual ~cChainGroup() {
        }
        virtual void vf10(MtPropertyList* list);
        virtual void vf24(u32 no, uModel::Joint* joint, uModel* model);
        virtual u32 vf28(u32 no);
        virtual void vf30();
        virtual void vf34();
        virtual cNode* vf38(u32 no);
        virtual void vf3C();

        // Probably bounces pos, where a joint was, off what the joint met at from, along normal.
        void FUN_0020ed58(const MtVector3& from, MtVector3& pos, const MtVector3& normal);
        // Probably slows pos by friction along the plane that normal stands on.
        void FUN_0020f9f0(const MtVector3& from, MtVector3& pos, const MtVector3& normal);
        void FUN_00210068(u32 no); // tests joint no against mpModelColRes
        void FUN_002114e4(u32 no); // tests the link from joint no to the next against mpModelColRes
        void FUN_002102bc();       // gives mNode the chain's shapes
        void FUN_0020f088();       // keeps neighbouring joints their length apart
        void FUN_0020f3b4();       // turns each swinging joint to face the next one

        // The accessors of the properties "AttrCollision" and "AttrForce". The names are ours.
        u32 FUN_0021192c() {
            return mAttr & 0xff;
        }
        void FUN_00211938(u32 attr) {
            mAttr = (attr & 0xff) | (mAttr & ~0xff);
        }
        u32 FUN_0020ed28() {
            return mAttr & 0xff00;
        }
        void FUN_0020ed40(u32 attr) {
            mAttr = (attr & 0xff00) | (mAttr & ~0xff00);
        }

        u32 mAttr; // AttrCollision in bits 0 to 7, AttrForce in bits 8 to 15
        u32 mColAttribute;
        u32 mColGroup;
        u32 mColType;
        MtVector3 mGravity;
        f32 mDamping;
        f32 mTransForceCoef;
        f32 mSpringCoef;
        f32 mWindCoef;
        f32 mLimitForce;
        f32 mFrictionCoef;
        f32 mReflectCoef;
        uCnsTinyChain* mpChainOwner; // mpOwner
        cChainNode** mpChainNodes;   // mpNodes
        MtMatrix unk68;
        char unkA8[0x40];
        f32 unkE8;              // probably the length of the chain
        sCollision::Node mNode; // what sCollision holds for the chain; the name is ours
        bool unk180;            // probably set when mNode's shapes are to be made again
    };

    uCnsTinyChain();
    virtual ~uCnsTinyChain();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual u32 vf48();
    virtual uModel::Joint* vf4C(u32 no);
    virtual void vf54(uModel::Joint* joint, uModel* model);
    virtual void vf60(cResource* res);
    virtual cResource* vf64();
    virtual void vf7C();
    virtual cGroup* vf80(u32 no);
    virtual void vf84();
    virtual void vf90(cChainGroup* group); // probably has sCollision test the chain

    // The accessors of the property "mpModelColRes".
    Unk00623d0c* FUN_0021596c();
    void FUN_002159dc(Unk00623d0c* res);
    void FUN_00215a68(rCnsTinyChain* res); // takes over the resource's values
    // The shapes of mpModelColRes where the joints of mpModelCol are.
    MtCapsule FUN_0020d310(const Unk00623d0c::Info& info);
    MtSphere FUN_002165cc(const Unk00623d0c::Info& info);
    MtOBB FUN_00216238(const Unk00623d0c::Info& info);
    // What sCollision calls for each thing a chain's joint meets.
    void FUN_00215e0c(u32 other, nCollision::cCollisionNodeObject* object, nCollision::cCollisionNode* node,
                      const MtRayHit* hit, u32 unk1, u32 unk2, u32 no, u32 unk3, u32 unk4);

    u32 mAttr;
    f32 mStepTime;
    f32 mGravityScaling;
    f32 mGlobalTransForceCoef;
    f32 mGlobalDamping;
    f32 mSpringScaling;
    f32 mWindScaling;
    f32 mReflectScaling;
    u8 mSolveStrNum;
    u8 mSolveAngNum;
    u8 mSolveMdlColNum;
    u8 mSolveSelColNum;
    u8 mSolveScrColNum;
    u8 mSolveChnColNum;
    rCnsTinyChain* mpCnsTinyChainRes; // probably: no property gives it
    cChainGroup** mpChainGroups;      // mpGroups
    u32 mStabilizeNum;
    Unk00623d0c* mpModelColRes;
    uModel* mpModelCol;
    MtObject* mpParent;
    MtMatrix mParentMat;
    MtMatrix unkF8;
    f32 mBlendParent;
    f32 unk13C;
    f32 unk140;
    f32 unk144;
    u32 unk148;
    MtVector3 unk150;
    MtVector3 unk160[5];
    u32 unk1B0[5];
    u32 unk1C4;
    f32 unk1C8;
    char unk1CC[0x20];
    u32 unk1EC; // how many joints are used
    u8* unk1F0; // the numbers of those joints' indices in the model
};

inline void uCnsTinyChain::cChainNode::FUN_0020cebc(u32 value) {
    mShapeObject = value;
    mpGroup->unk180 = true;
}

#endif
