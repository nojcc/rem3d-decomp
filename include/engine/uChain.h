#ifndef ENGINE_U_CHAIN_H
#define ENGINE_U_CHAIN_H

#include "engine/CoprocessorObject.h"
#include "engine/MtGeometry.h"
#include "engine/Unk00152a88.h"
#include "engine/cResource.h"
#include "engine/sCollision.h"
#include "engine/uJointAnimator.h"

namespace nCollision {
class cCollisionNode;
}

// What uChain's "mpChain" holds: the chains and their joints. The class's name is not known, so it is named after
// uChain's setter; only the members that are used are declared.
class Unk006248ec : public cResource {
  public:
    // A joint of a chain. The size is the step between them.
    struct Node {
        u32 unk00; // flags; bit 0: probably the joint does not move
        u16 mJointNo;
        u8 unk06;
        char unk07[0x15];
        f32 unk1C; // probably how stiff the joint is
        char unk20[0xC];
        f32 unk2C; // probably how much the joint's links slow it
        f32 unk30; // probably the joint's weight
        char unk34[0x1];
        u8 unk35; // 2: probably the links collide too, not only the joint
        char unk36[0x2];
        f32 unk38;     // probably how thick the joint is
        f32 unk3C;     // probably how much of its speed the joint loses in a second
        u8 unk40[0x4]; // the numbers of the joints it is linked to
        f32 unk44;     // probably the joint's friction
        f32 unk48;     // probably how much of its speed the joint loses
        f32 unk4C;     // probably how hard the joint resists bending
        char unk50[0xC];
    };

    // A chain.
    struct Info {
        u8 mNodeNum;
        u8 unk01;        // probably the kind of chain
        u32 mNodeOffset; // from this Info to its first Node
        char unk08[0x8];
        f32 unk10; // probably how heavy the chain is
        f32 unk14; // probably how fast time runs for the chain
        f32 unk18; // probably how much the chain is slowed
        char unk1C[0x4];

        const Node* getNodes() const {
            return reinterpret_cast<const Node*>(reinterpret_cast<const u8*>(this) + mNodeOffset);
        }
    };

    char unk60[0xC];
    u8 mChainInfoNum;
    const Info* mpChainInfo;
    u32 unk74; // probably changes when the file is read again
};

// What uChain's "mpCollision" holds: the shapes that the chains are pushed out of. Named after uChain's setter.
class Unk00623d0c : public cResource {
  public:
    // One shape.
    struct Info {
        u32 unk00; // flags; bit 0: the radius is scaled with the joint
        u16 mJointNo;
        u16 unk06; // a second joint, where a capsule ends; 0xfff for none
        u8 mType;  // 0: sphere, 1: capsule, 2 and 3: box, the last one turned
        char unk09[0x7];
        MtFloat3 unk10; // the centre, or one end
        f32 unk1C;
        MtFloat3 unk20; // the other end, or the size of the box
        f32 unk2C;      // the radius
        MtFloat3 unk30; // the angles the box is turned by
        f32 unk3C;
    };

    char unk60[0x8];
    u32 mColInfoNum;
    char unk6C[0x4];
    const Info* mpColInfo;
    u32 unk74; // probably changes when the file is read again

    // The shape at i, null past the last one. Inline: the name is ours.
    const Info* getInfo(u32 i) const {
        return i < mColInfoNum ? &mpColInfo[i] : 0;
    }
};

// Joints that hang in chains and swing. The names of members are those of the property labels where there is one;
// the others are named after their offsets.
class uChain : public uJointAnimator {
    MT_CLASS(uChain)

    // The members that the property labels give with "mCP." in front. The struct's name is ours.
    struct CP {
        u32 mChainInfoNum;
        u32 mColInfoNum;
        f32 unk08; // how many frames a step lasts
        f32 unk0C; // the same of one of mSolve parts of a step
        f32 mGravity;
        f32 mSpeedDump;
        u32 mSolve;
        bool mTransApplyWorld;
        bool mExforceFlag;
        bool mExforceApplyWorld;
        bool mRandomDumpingFlag;
        f32 mMotionBlendRatio;
        MtVector3 mRandomExforce;
        MtVector3 mConstantExforce;
        f32 mRandomForceStep;
        f32 unk4C;
        f32 unk50;
        f32 mTimeScale;
        f32 mLooseRange;
        f32 mBendRegistRatio;
    };

    // Probably how a joint of a chain is moving. Named after its constructor.
    struct Unk00613eac {
        Unk00613eac();

        MtMatrix unk00; // the unit matrix at first
        char unk40[0x10];
        MtVector3 unk50; // probably its speed
        MtVector3 unk60; // probably where the joint is
        MtVector3 unk70; // probably where the joint was at the start
        MtVector3 unk80; // probably what the joint is pushed by
        MtVector3 unk90; // probably a push still to be added
        MtVector3 unkA0; // probably the gust that pushes the joint
        // The joint's links to others of its chain.
        MtVector3 unkB0[4]; // probably the way to the other at rest
        f32 unkF0[4];       // probably how long the link is at rest
        f32 unk100[4];      // probably the same, for bending
        u32 unk110[4];      // the other joint of the chain
        u32 unk120[4];      // the kind of link
        u32 unk130;
        u32 unk134; // the joint's number: a link is tested from one end only
        char unk138[0x8];
    };

    // Probably a shape of mpCollision at work. Named after its constructor.
    struct Unk00613e54 {
        Unk00613e54();
        ~Unk00613e54();

        u32 unk00; // flags; bit 0: in use
        u32 unk04; // the shape's kind, as in Unk00623d0c::Info
        char unk08[0x10];
        MtMatrix unk18; // unk58 as it was at the last step
        MtMatrix unk58;
        MtQuaternion unk98;
        MtQuaternion unkA8; // unk98 as it was
        MtQuaternion unkB8; // unk98 as it was
        MtVector3 unkC8;
        MtVector3 unkD8; // unkC8 as it was
        MtVector3 unkE8; // unkC8 as it was
        f32 unkF8;
        f32 unkFC;
        MtVector3 unk100;
        MtGeometry* unk110; // the shape
    };

    // The piece of work that "mChainJob" shows. Named after its vtable.
    class Unk0085e924 : public CoprocessorObject {
      public:
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
    };

    uChain();
    virtual ~uChain();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    // The original has zero in the slots of vf40, vf44 and vf48: nothing is known of their bodies.
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(); // puts the joints that were worked out on the model
    virtual void vf50(); // works out every chain

    // The accessors of "mpChain", "mpCollision" and "mColliderCollision".
    cResource* FUN_006248e4();
    void FUN_006248ec(cResource* resource);
    cResource* FUN_00623d04();
    void FUN_00623d0c(cResource* resource);
    s8 FUN_0062a1b8();
    void FUN_0062a1c4(bool value);

    bool FUN_00621af8(); // whether the chains can be worked out, after taking up what changed
    void FUN_00621c4c(u32 no);
    void FUN_00623dd8();
    void FUN_00624620();
    void FUN_00624a4c(u32 no);  // keeps a chain out of the sbcs
    void FUN_00624a44(u32 num); // the event "StabilizeForDemo"
    void FUN_00624fb0();
    void FUN_006259e0(u32 no);
    void FUN_006273b4();
    void FUN_006283e8(u32 no);
    void updateBounds();       // the name is ours
    void FUN_00629b64(u32 no); // adds up what pushes the joints of a chain
    void FUN_00629edc(u32 no); // pushes the joints of a chain outwards
    void FUN_0062a210();
    void FUN_0062a3fc(u32 no);
    void FUN_0062b26c();        // makes mpColliderNode
    void FUN_0062b3b0();        // the event "Restart"
    void FUN_0062b534(u32 no);  // works out a chain
    void FUN_0062bf14(u32 num); // the event "Stabilize"
    // Called for each thing mpColliderNode meets.
    void FUN_0062b214(u32 a, nCollision::cCollisionNodeObject* own, nCollision::cCollisionNode* node,
                      const MtRayHit* hit, u32 c, u32 d, u32 e, u32 index, u32 f);

    // Where the joint of that number is. The name is ours.
    MtVector3 jointPos(u32 no) const {
        return MtVector3(unk3C[unk48[no]].unk00.v[3]);
    }

    // Deletes mpColliderNode. The name is ours.
    void deleteColliderNode();

    Unk006248ec* mpChain;
    u32 unk5C;             // mpChain's unk74, to see it change
    Unk00613eac** mpNodes; // for each chain
    CP mCP;
    u32 unkC8;       // how many steps "Stabilize" is to take before the next one
    MtVector3 unkD0; // the model's place at the last step
    MtVector3 unkE0; // how far the model has moved since
    MtMatrix unkF0;  // the model's rotation
    char unk130[0x28];
    bool mScrCollision;
    s8 mColliderCollision;
    u32 mSbcType;
    u32 mSbcFilter;
    Unk00152a88 unk164;
    u32 mColliderType;
    u32 mColliderFilter;
    uModel* mpColModel;
    uModel* unk17C; // probably the model mpCollision was set up for
    Unk00623d0c* mpCollision;
    u32 unk184; // mpCollision's unk74
    Unk00613e54* mpColNodes;
    bool mStaticColEnable;
    s32 unk190;
    MtGeomAABB unk198; // the box around the chains
    u32 unk1C8;
    char unk1CC[0x100];
    sCollision::Node* mpColliderNode;
    MtGeometry* unk2D0[8]; // what mpColliderNode met in the last step
    u32 unk2F0;            // how many
    u32 unk2F4;
    Unk0085e924 unk2F8;
    char unkB7C[0x3C];
};

#endif
