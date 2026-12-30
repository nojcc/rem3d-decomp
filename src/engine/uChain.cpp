#include "engine/uChain.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk0017b300.h"
#include "engine/Unk0066de50.h"
#include "engine/sCollision.h"
#include "engine/uModel.h"

#include <float.h>
#include <string.h>

// The next random number, from 0 up to 1. The name is ours.
static inline f32 randomUnit() {
    return static_cast<u16>(DAT_0090dc70.FUN_0066dd6c()) * (1.0f / 65536.0f);
}

uChain::MyDTI uChain::DTI("uChain", dtiOf<uJointAnimator>(), sizeof(uChain));

MT_NEW_INSTANCE(uChain)

uChain::uChain() {
    unk34 = 0;
    mpTargetModel = 0;
    mpChain = 0;
    mpNodes = 0;
    mCP.mChainInfoNum = 0;
    mCP.mColInfoNum = 0;
    mCP.mGravity = 0.98f;
    mCP.mSpeedDump = 0.0f;
    mCP.mSolve = 2;
    unkD0 = DAT_008edab0;
    mCP.mTransApplyWorld = true;
    mCP.mExforceApplyWorld = false;
    mCP.mExforceFlag = false;
    mCP.mRandomDumpingFlag = true;
    mCP.mMotionBlendRatio = 0.0f;
    mCP.mRandomExforce = DAT_008edab0;
    mCP.unk50 = 0.0f;
    mCP.mRandomForceStep = 10.0f;
    mCP.unk4C = 0.0f;
    mCP.mConstantExforce = DAT_008edab0;
    mCP.mTimeScale = 1.0f;
    mCP.mLooseRange = 0.2f;
    mCP.mBendRegistRatio = 0.0f;
    unkC8 = 0;
    mScrCollision = false;
    mColliderCollision = 0;
    mSbcType = 0x7fffffff;
    mSbcFilter = COLLISION_FILTER;
    mColliderType = 1;
    mColliderFilter = COLLISION_FILTER;
    mpColliderNode = 0;
    unk17C = 0;
    mpColModel = 0;
    mpCollision = 0;
    mpColNodes = 0;
    mStaticColEnable = false;
    unk198.mAABB.min = DAT_008edab0;
    unk198.mAABB.max = DAT_008edab0;
    unk1C8 = 0;
    mDrawMode = 1;
    unk2F8.setUnk404(1);
}

inline void uChain::deleteColliderNode() {
    if (mpColliderNode) {
        delete mpColliderNode;
        mpColliderNode = 0;
    }
}

uChain::~uChain() {
    FUN_006248ec(0);
    FUN_00623d0c(0);
    deleteColliderNode();
}

void uChain::vf50() {
    for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
        FUN_0062b534(i);
    }
}

#ifdef NON_MATCHING
// In the matrix copy the original works out the addresses of the two third rows in the other order, and reaches three
// numbers through a row's address where this one goes through the matrix's; 5 words off.
void uChain::vf4C() {
    if (!unk54) {
        return;
    }
    const Unk006248ec::Info* info = mpChain->mpChainInfo;
    for (u32 i = 0; i < mCP.mChainInfoNum; i++, info++) {
        const Unk006248ec::Node* node = info->getNodes();
        for (u32 j = 0; j < info->mNodeNum; j++) {
            u8 index = unk48[node[j].mJointNo];
            mpTargetModel->jointAt(index).setWorld(unk40[index].unk00);
        }
    }
}
#endif

bool uChain::FUN_00621af8() {
    if (mForcedInvalid) {
        return false;
    }
    if (mpChain && (mpChain->unk74 != unk5C || (mpChain->mState & 0x22))) {
        FUN_006248ec(mpChain);
    }
    if (mpCollision && (mpCollision->unk74 != unk184 || (mpCollision->mState & 0x22))) {
        FUN_00623d0c(mpCollision);
    }
    if (mpTargetModel && mpTargetModel->getBeFlag() != 2 && mpTargetModel->getBeFlag() != 1) {
        mpTargetModel = 0;
    }
    if (mpTargetModel != unk34) {
        FUN_0062b3b0();
        unk34 = mpTargetModel;
    }
    if (!mpCollision) {
        mStaticColEnable = false;
    }
    if (mpColModel && mpColModel->getBeFlag() != 2 && mpColModel->getBeFlag() != 1) {
        mpColModel = 0;
    }
    if (mpColModel != unk17C) {
        FUN_0062b3b0();
        unk17C = mpColModel;
    }
    if (!mpTargetModel || !mpChain || !(mpTargetModel->mModelStatus & 1)) {
        return false;
    }
    return true;
}

#ifdef NON_MATCHING
// Every step is the original's, but the original copies the matrices word after word, where this goes through the
// addresses of their rows and keeps those on the stack, so much of the function differs; 3 words longer.
void uChain::FUN_00623dd8() {
    if (mForcedInvalid) {
        return;
    }
    if (!mpTargetModel || !mpChain || !(mpTargetModel->mModelStatus & 1)) {
        return;
    }
    mCP.mChainInfoNum = mpChain->mChainInfoNum;
    if (!mCP.mChainInfoNum) {
        return;
    }
    unk44 = mpTargetModel->unk258;
    u8 depth[256];
    memset(depth, 0, sizeof(depth));
    for (u32 i = 0; i < unk44; i++) {
        const uModel::Joint& joint = mpTargetModel->jointAt(i);
        u32 num = 0;
        for (u32 parent = joint.FUN_00719d9c(); parent != 255; parent = mpTargetModel->jointAt(parent).FUN_00719d9c()) {
            num++;
        }
        depth[joint.getNo()] += num;
    }
    const Unk006248ec::Info* info = mpChain->mpChainInfo;
    for (u32 i = 0; i < mCP.mChainInfoNum; i++, info++) {
        const Unk006248ec::Node* node = info->getNodes();
        Unk00613eac* state = mpNodes[i];
        for (u32 j = 0; j < info->mNodeNum; j++) {
            const uModel::Joint* joint = mpTargetModel->getJoint(node[j].mJointNo);
            state[j].unk00 = DAT_008edb80;
            state[j].unk70 = MtVector3(joint->unk08.v[3]);
            state[j].unk60 = state[j].unk70;
            state[j].unk134 = node[j].mJointNo;
            state[j].unk80 = DAT_008edab0;
            state[j].unk50 = state[j].unk80;
            state[j].unk130 = 0;
            u8 links[4];
            for (u32 k = 0; k < node[j].unk06; k++) {
                links[k] = node[j].unk40[k];
            }
            if (node[j].unk06 > 0) {
                // the shallowest first
                for (u32 a = 0; a < node[j].unk06 - 1; a++) {
                    for (u32 b = 0; b < node[j].unk06 - a - 1; b++) {
                        if (depth[links[b]] > depth[links[b + 1]]) {
                            u8 swap = links[b];
                            links[b] = links[b + 1];
                            links[b + 1] = swap;
                        }
                    }
                }
                if (depth[links[node[j].unk06 - 1]] <= depth[node[j].mJointNo]) {
                    state[j].unk130 = 2;
                } else if (depth[links[0]] > depth[node[j].mJointNo]) {
                    state[j].unk130 = 1;
                }
            } else {
                state[j].unk130 = 1;
            }
            for (u32 k = 0; k < node[j].unk06; k++) {
                u8 linked = links[k];
                for (u32 m = 0; m < info->mNodeNum; m++) {
                    if (m != j && node[m].mJointNo == linked) {
                        state[j].unk110[k] = m;
                        break;
                    }
                }
                const uModel::Joint* other = mpTargetModel->getJoint(linked);
                MtMatrix there = other->unk08;
                MtMatrix here = joint->unk08;
                state[j].unkB0[k] = MtVector3(there.v[3]) - MtVector3(here.v[3]);
                state[j].unkF0[k] = state[j].unkB0[k].length();
                MtMatrix unscale = scaling(1.0f / sqrtf(lengthSq(there.v[0])), 1.0f / sqrtf(lengthSq(there.v[1])),
                                           1.0f / sqrtf(lengthSq(there.v[2])));
                state[j].unk100[k] = rotate(state[j].unkB0[k], unscale).length();
                state[j].unkB0[k] = rotate(state[j].unkB0[k], inverseRigid(here));
                state[j].unkB0[k] *= 1.0f / state[j].unkB0[k].length();
                if (depth[node[j].mJointNo] > depth[linked]) {
                    state[j].unk120[k] = 4;
                } else {
                    state[j].unk120[k] = depth[node[j].mJointNo] == depth[linked] ? 8 : 16;
                }
            }
        }
    }
    updateBounds();
}
#endif

#ifdef NON_MATCHING
// Every step is the original's and the length is the same, but the original keeps the number unk190 is set to in a
// register, where this keeps the address of sCollision's instance, and loads and sums come in another order where the
// capsule is built, where the friction is taken off and where the joint's way into the shape is measured.
void uChain::FUN_00624a4c(u32 no) {
    const Unk006248ec::Info& info = mpChain->mpChainInfo[no];
    const Unk006248ec::Node* node = info.getNodes();
    Unk00613eac* state = mpNodes[no];
    for (u32 i = 0; i < info.mNodeNum; i++) {
        if (node[i].unk00 & 1) {
            continue;
        }
        if (node[i].unk35 == 2) {
            for (u32 j = 0; j < node[i].unk06; j++) {
                Unk00613eac& other = mpNodes[no][state[i].unk110[j]];
                if (state[i].unk134 < other.unk134) {
                    continue;
                }
                MtCapsule capsule(DAT_008edab0, other.unk60 - state[i].unk60, node[i].unk38);
                MtVector3 pos = state[i].unk60;
                MtVector3 prev = state[i].unk60 - state[i].unk50;
                sCollision::TriangleInfo hit;
                if (sCollision::getInstance()->FUN_00154d94(pos, prev, capsule, &unk164, &hit, DAT_0090f888)) {
                    if (node[i].unk44 > 0.0f) {
                        f32 into = MtDot(state[i].unk80, hit.unk80);
                        if (into < 0.0f) {
                            MtVector3 rub = state[i].unk80 - hit.unk80 * into;
                            rub *= node[i].unk44;
                            state[i].unk80 -= rub;
                            other.unk80 -= rub;
                        }
                    }
                    unk190 = 0xdeadbeef;
                    MtVector3 moved = pos - state[i].unk60;
                    MtVector3 push = hit.unk80;
                    push *= MtDot(hit.unk80, moved);
                    state[i].unk50 += push;
                    state[i].unk60 += push;
                    other.unk50 += push;
                }
            }
        } else {
            MtSphere sphere;
            sphere.set(DAT_008edab0, node[i].unk38);
            MtVector3 pos = state[i].unk60;
            MtVector3 prev = state[i].unk60 - state[i].unk50;
            sCollision::TriangleInfo hit;
            if (sCollision::getInstance()->FUN_00154c18(pos, prev, sphere, &unk164, &hit, DAT_0090f888)) {
                if (node[i].unk44 > 0.0f) {
                    f32 into = MtDot(state[i].unk80, hit.unk80);
                    if (into < 0.0f) {
                        MtVector3 rub = state[i].unk80 - hit.unk80 * into;
                        rub *= node[i].unk44;
                        state[i].unk80 -= rub;
                    }
                }
                unk190 = 0xdeadbeef;
                MtVector3 moved = pos - state[i].unk60;
                MtVector3 push = hit.unk80;
                push *= MtDot(hit.unk80, moved);
                state[i].unk50 += push;
                state[i].unk60 += push;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// All the steps are the original's, but the original has the four rows of the product of the two matrices in place,
// where this calls rowTimes, and it orders the loads of the rigid inverse otherwise and keeps more on the stack, so
// most of the function differs and it is shorter.
void uChain::FUN_006273b4() {
    if (mColliderCollision) {
        deleteColliderNode();
        mColliderCollision = 0;
        FUN_0062b26c();
    }
    if (!mpCollision) {
        return;
    }
    const Unk00623d0c::Info* infos = mpCollision->mpColInfo;
    mCP.mColInfoNum = mpCollision->mColInfoNum;
    mStaticColEnable = false;
    if (mCP.mColInfoNum) {
        mStaticColEnable = true;
    }
    for (u32 i = 0; i < mCP.mColInfoNum; i++) {
        const Unk00623d0c::Info& info = infos[i];
        mpColNodes[i].unk00 = info.unk00;
        mpColNodes[i].unk04 = info.mType;
        if (info.mType == 3) {
            rotationXYZ(info.unk30.x, info.unk30.y, info.unk30.z, mpColNodes[i].unk18);
        } else {
            mpColNodes[i].unk18 = MtMatrix::identity();
        }
        mpColNodes[i].unk98 = mpColNodes[i].unkA8 = mpColNodes[i].unkB8 = DAT_008edca0;
        mpColNodes[i].unkC8 = mpColNodes[i].unkD8 = mpColNodes[i].unkE8 = DAT_008edab0;
        mpColNodes[i].unkF8 = 0.0f;
        mpColNodes[i].unkFC = 1.0f;
        mpColNodes[i].unk100 = DAT_008edab0;

        switch (mpColNodes[i].unk04) {
            case 0: {
                MtGeomSphere* shape = new (16) MtGeomSphere;
                if (!shape) {
                    mForcedInvalid = true;
                    return;
                }
                shape->mSphere.pos = MtVector3(info.unk10.x, info.unk10.y, info.unk10.z);
                shape->mSphere.r = info.unk2C;
                if ((mpColNodes[i].unk00 & 1) && mpColModel) {
                    MtMatrix world = mpColModel->getJoint(info.mJointNo)->unk08;
                    shape->mSphere.r = sqrtf(lengthSq(world.v[1])) * info.unk2C;
                }
                delete mpColNodes[i].unk110;
                mpColNodes[i].unk110 = shape;
                break;
            }
            case 1: {
                MtGeomCapsule* shape = new (16) MtGeomCapsule;
                if (!shape) {
                    mForcedInvalid = true;
                    return;
                }
                shape->mCapsule.p0 = info.unk10;
                shape->mCapsule.p1 = info.unk20;
                shape->mCapsule.r = info.unk2C;
                if ((mpColNodes[i].unk00 & 1) && mpColModel) {
                    MtMatrix world = mpColModel->getJoint(info.mJointNo)->unk08;
                    f32 length = sqrtf(lengthSq(world.v[1]));
                    MtMatrix unscale =
                        scaling(1.0f / sqrtf(lengthSq(world.v[0])), 1.0f / length, 1.0f / sqrtf(lengthSq(world.v[2])));
                    shape->mCapsule.r = length * info.unk2C;
                    shape->mCapsule.p0 = rotate(shape->mCapsule.p0, unscale);
                    shape->mCapsule.p1 = rotate(shape->mCapsule.p1, unscale);
                    if (info.unk06 != 0xfff) {
                        MtMatrix other = mpColModel->getJoint(info.unk06)->unk08;
                        MtVector3 end = rotate(MtVector3(other.v[3].x, other.v[3].y, other.v[3].z), unscale);
                        world = inverseRigid(product(world, unscale));
                        end = project(world, end);
                        shape->mCapsule.p0 = info.unk10;
                        shape->mCapsule.p1 =
                            MtVector3(end.x + info.unk20.x, end.y + info.unk20.y, end.z + info.unk20.z);
                    }
                }
                delete mpColNodes[i].unk110;
                mpColNodes[i].unk110 = shape;
                break;
            }
            case 2: {
                MtGeomAABB* shape = new (16) MtGeomAABB;
                if (!shape) {
                    mForcedInvalid = true;
                    return;
                }
                MtVector3 half(info.unk20.x * 0.5f, info.unk20.y * 0.5f, info.unk20.z * 0.5f);
                MtVector3 center(info.unk10.x, info.unk10.y, info.unk10.z);
                shape->mAABB.min = center - half;
                shape->mAABB.max = center + half;
                delete mpColNodes[i].unk110;
                mpColNodes[i].unk110 = shape;
                break;
            }
            case 3: {
                MtGeomAABB* shape = new (16) MtGeomAABB;
                if (!shape) {
                    mForcedInvalid = true;
                    return;
                }
                MtVector3 half(info.unk20.x * 0.5f, info.unk20.y * 0.5f, info.unk20.z * 0.5f);
                MtVector3 center(info.unk10.x, info.unk10.y, info.unk10.z);
                shape->mAABB.min = center - half;
                shape->mAABB.max = center + half;
                delete mpColNodes[i].unk110;
                mpColNodes[i].unk110 = shape;
                break;
            }
        }
    }
    FUN_0062a210();
}
#endif

// 006281f8. Not matched: the original loads the coordinates of the two corners in another order and keeps them in
// other registers. It is built all the same, and has no row: the file's table of constants starts with what it
// reads. The name is ours.
void uChain::updateBounds() {
    if (!mScrCollision && !mColliderCollision) {
        return;
    }
    MtVector3 max(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    MtVector3 min(FLT_MAX, FLT_MAX, FLT_MAX);
    for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
        const Unk006248ec::Info& info = mpChain->mpChainInfo[i];
        const Unk006248ec::Node* node = info.getNodes();
        const Unk00613eac* state = mpNodes[i];
        for (u32 j = 0; j < info.mNodeNum; j++) {
            MtVector3 r(node[j].unk38, node[j].unk38, node[j].unk38);
            MtVector3 hi = state[j].unk60 + r;
            MtVector3 lo = state[j].unk60 - r;
            max = MtVector3(MtMax(max.x, hi.x), MtMax(max.y, hi.y), MtMax(max.z, hi.z));
            min = MtVector3(MtMin(min.x, lo.x), MtMin(min.y, lo.y), MtMin(min.z, lo.z));
        }
    }
    unk198.mAABB.min = min;
    unk198.mAABB.max = max;
    if (mScrCollision) {
        Unk0017b300 param(0x7fffffff, COLLISION_FILTER, 0, 0, 10, 0, 1, 1, 0, true);
        param.FUN_0017b0a0(mSbcType, mSbcFilter, 1, 1);
        sCollision::getInstance()->FUN_001537e0(&unk198, &unk164, param);
    }
}

void uChain::vf10(MtPropertyList* list) {
    uJointAnimator::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Chain(basic)", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mForcedInvalid", &mForcedInvalid, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mpTargetModel", reinterpret_cast<MtObject**>(&mpTargetModel), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mCP.mGravity", &mCP.mGravity));
    list->FUN_002234b8(MtProperty(this, "mCP.mSpeedDump", &mCP.mSpeedDump));
    list->FUN_002234b8(MtProperty(this, "mpChain", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uChain::FUN_006248e4),
                                  static_cast<MtProperty::SetResource>(&uChain::FUN_006248ec)));
    list->FUN_002234b8(MtProperty(this, "mCP.mChainInfoNum", &mCP.mChainInfoNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Restart", static_cast<MtProperty::Func>(&uChain::FUN_0062b3b0),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Stabilize", static_cast<MtProperty::Event32>(&uChain::FUN_0062bf14), 0, 0x40));
    list->FUN_002234b8(
        MtProperty(this, "StabilizeForDemo", static_cast<MtProperty::Event32>(&uChain::FUN_00624a44), 0, 0x10));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Chain(advanced)", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCP.mTransApplyWorld", &mCP.mTransApplyWorld));
    list->FUN_002234b8(MtProperty(this, "mCP.mExforceFlag", &mCP.mExforceFlag));
    list->FUN_002234b8(MtProperty(this, "mCP.mExforceApplyWorld", &mCP.mExforceApplyWorld));
    list->FUN_002234b8(MtProperty(this, "mCP.mRandomDumpingFlag", &mCP.mRandomDumpingFlag));
    list->FUN_002234b8(MtProperty(this, "mCP.mSolve", &mCP.mSolve));
    list->FUN_002234b8(MtProperty(this, "mCP.mMotionBlendRatio", &mCP.mMotionBlendRatio));
    list->FUN_002234b8(MtProperty(this, "mCP.mTimeScale", &mCP.mTimeScale));
    list->FUN_002234b8(MtProperty(this, "mCP.mLooseRange", &mCP.mLooseRange));
    list->FUN_002234b8(MtProperty(this, "mCP.mBendRegistRatio", &mCP.mBendRegistRatio));
    list->FUN_002234b8(MtProperty(this, "mCP.mRandomForceStep", &mCP.mRandomForceStep));
    list->FUN_002234b8(MtProperty(this, "mCP.mRandomExforce", &mCP.mRandomExforce));
    list->FUN_002234b8(MtProperty(this, "mCP.mConstantExforce", &mCP.mConstantExforce));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Collision", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mScrCollision", &mScrCollision));
    list->FUN_002234b8(MtProperty(this, "mSbcType", &mSbcType));
    list->FUN_002234b8(MtProperty(this, "mSbcFilter", &mSbcFilter));
    list->FUN_002234b8(MtProperty(this, "mStaticColEnable", &mStaticColEnable, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mColliderCollision", MtProperty::TYPE_BOOL, &uChain::FUN_0062a1b8, &uChain::FUN_0062a1c4));
    list->FUN_002234b8(
        MtProperty(this, "mpColliderNode", reinterpret_cast<MtObject**>(&mpColliderNode), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mColliderFilter", &mColliderFilter));
    list->FUN_002234b8(MtProperty(this, "mColliderType", &mColliderType));
    list->FUN_002234b8(MtProperty(this, "mpColModel", reinterpret_cast<MtObject**>(&mpColModel), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mpCollision", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uChain::FUN_00623d04),
                                  static_cast<MtProperty::SetResource>(&uChain::FUN_00623d0c)));
    list->FUN_002234b8(MtProperty(this, "mCP.mColInfoNum", &mCP.mColInfoNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mChainJob", unk2F8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

cResource* uChain::FUN_00623d04() {
    return mpCollision;
}

void uChain::FUN_00623d0c(cResource* resource) {
    if (mpCollision) {
        mpCollision->FUN_00697960();
        mpCollision = 0;
        delete[] mpColNodes;
        mpColNodes = 0;
        mCP.mColInfoNum = 0;
    }
    mpCollision = static_cast<Unk00623d0c*>(resource);
    if (mpCollision) {
        mpCollision->FUN_00697924();
        u32 num = mpCollision->mColInfoNum;
        mCP.mColInfoNum = num;
        unk184 = mpCollision->unk74;
        if (num) {
            mpColNodes = new ((Unk00722300())) Unk00613e54[num];
            if (!mpColNodes) {
                mForcedInvalid = true;
                return;
            }
            FUN_006273b4();
        }
    }
}

#ifdef NON_MATCHING
// The original loads the 2 of the matrix inside the loop, where this keeps it in a fifth double register through the
// loop, so the float registers differ, the sums of the matrix come in another order and its last row is written
// without the row pointers; 2 words shorter.
void uChain::FUN_00624620() {
    if (mpColModel && mStaticColEnable) {
        for (u32 i = 0; i < mCP.mColInfoNum; i++) {
            if (mpColNodes[i].unk00 & 1) {
                mpColNodes[i].unkD8 += mpColNodes[i].unk100;
                mpColNodes[i].unkF8 += mpColNodes[i].unkFC;
                quatTransToMatrix(slerp(mpColNodes[i].unkA8, mpColNodes[i].unk98, mpColNodes[i].unkF8),
                                  mpColNodes[i].unkD8, mpColNodes[i].unk18);
            }
        }
    }
}
#endif

cResource* uChain::FUN_006248e4() {
    return mpChain;
}

void uChain::FUN_006248ec(cResource* resource) {
    if (mpChain) {
        mpChain->FUN_00697960();
        mpChain = 0;
        for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
            if (mpNodes[i]) {
                delete[] mpNodes[i];
                mpNodes[i] = 0;
            }
        }
        DTI.FUN_008048e0()->memFree(mpNodes);
        mpNodes = 0;
        mCP.mChainInfoNum = 0;
    }
    mpChain = static_cast<Unk006248ec*>(resource);
    if (mpChain) {
        mpChain->FUN_00697924();
        mCP.mChainInfoNum = mpChain->mChainInfoNum;
        mpNodes =
            static_cast<Unk00613eac**>(DTI.FUN_008048e0()->memAlloc(mCP.mChainInfoNum * sizeof(Unk00613eac*), 16));
        if (!mpNodes) {
            mForcedInvalid = true;
            return;
        }
        for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
            u32 num = mpChain->mpChainInfo[i].mNodeNum;
            mpNodes[i] = new ((Unk00722300())) Unk00613eac[num];
            if (!mpNodes[i]) {
                mForcedInvalid = true;
                return;
            }
        }
        unk5C = mpChain->unk74;
        FUN_0062b3b0();
    }
}

void uChain::FUN_00624a44(u32 num) {
    unkC8 = num;
}

s8 uChain::FUN_0062a1b8() {
    return mColliderCollision;
}

void uChain::FUN_0062a1c4(bool value) {
    if (value) {
        FUN_0062b26c();
    } else if (mColliderCollision) {
        deleteColliderNode();
        mColliderCollision = 0;
    }
}

#ifdef NON_MATCHING
// Every step is the original's, but the original keeps the address of the chain's first joint on the stack and uses
// one more double register in the copy of the other joint's matrix, so the registers differ throughout; 5 words
// shorter.
void uChain::FUN_00629b64(u32 no) {
    const Unk006248ec::Info& info = mpChain->mpChainInfo[no];
    Unk00613eac* state = mpNodes[no];
    const Unk006248ec::Node* node = info.getNodes();
    for (u32 i = 0; i < info.mNodeNum; i++) {
        if (!(node[i].unk00 & 1)) {
            MtVector3 force(0.0f, node[i].unk30 * info.unk10 * -mCP.mGravity, 0.0f);
            for (u32 j = 0; j < node[i].unk06; j++) {
                const Unk00613eac& other = mpNodes[no][state[i].unk110[j]];
                MtVector3 way = other.unk60 - state[i].unk60;
                f32 stretch;
                f32 distSq = way.lengthSq();
                if (distSq > FLT_EPSILON) {
                    f32 dist = sqrtf(distSq);
                    way *= 1.0f / dist;
                    stretch = dist - state[i].unkF0[j];
                } else {
                    stretch = 0.0f;
                    way = state[i].unkB0[j];
                }
                if (state[i].unk120[j] == 8 && mCP.mLooseRange > FLT_EPSILON) {
                    if (state[i].unkF0[j] * mCP.mLooseRange > fabsf(stretch)) {
                        stretch = 0.0f;
                    } else if (stretch <= 0.0f) {
                        stretch += mCP.mLooseRange * state[i].unkF0[j];
                    } else {
                        stretch -= mCP.mLooseRange * state[i].unkF0[j];
                    }
                }
                force += way * stretch * node[i].unk1C;
                if (state[i].unk120[j] == 4) {
                    MtMatrix turn = other.unk00;
                    MtVector3 back = -rotate(state[i].unkB0[j], turn) * state[i].unk100[j];
                    MtVector3 to = other.unk60 + back;
                    force += (to - state[i].unk60) * (node[i].unk4C * mCP.mBendRegistRatio);
                }
                force -= (state[i].unk50 - other.unk50) * node[i].unk2C;
            }
            state[i].unk80 = force + state[i].unk90;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Every step is the original's and the length is the same, but some registers differ throughout, and a few loads and
// the last additions of the speed come in another order.
void uChain::FUN_00629edc(u32 no) {
    const Unk006248ec::Info& info = mpChain->mpChainInfo[no];
    f32 num = 0.0f;
    MtVector3 center = DAT_008edab0;
    Unk00613eac* state = mpNodes[no];
    const Unk006248ec::Node* node = info.getNodes();
    for (u32 i = 0; i < info.mNodeNum; i++) {
        if (node[i].unk00 & 1) {
            num += 1.0f;
            center += jointPos(node[i].mJointNo);
        }
    }
    center *= 1.0f / num;
    f32 radiusSq = 0.0f;
    for (u32 i = 0; i < info.mNodeNum; i++) {
        f32 distSq = (jointPos(node[i].mJointNo) - center).lengthSq();
        if (radiusSq < distSq) {
            radiusSq = distSq;
        }
    }
    f32 radius = sqrtf(radiusSq) * 1.1f;
    for (u32 i = 0; i < info.mNodeNum; i++) {
        if (!(node[i].unk00 & 1)) {
            f32 fall = node[i].unk30 * info.unk10 * -mCP.mGravity;
            MtVector3 force = DAT_008edab0;
            MtVector3 pos = jointPos(node[i].mJointNo);
            if (mCP.mTransApplyWorld) {
                force = unkE0 * node[i].unk30 * node[i].unk1C;
            }
            f32 share = 1.0f - (pos - center).length() / radius;
            MtVector3 speed = (pos - state[i].unk60) * (1.0f - node[i].unk48);
            force *= share;
            speed *= share;
            force += MtVector3(0.0f, fall, 0.0f);
            state[i].unk80 = speed + force + state[i].unk90;
        }
    }
}
#endif

void uChain::FUN_0062a210() {
    if (mForcedInvalid || !mpColModel || !mStaticColEnable) {
        return;
    }
    for (u32 i = 0; i < mCP.mColInfoNum; i++) {
        if (mpColNodes[i].unk00 & 1) {
            mpColNodes[i].unkA8 = mpColNodes[i].unkB8 = mpColNodes[i].unk98;
            mpColNodes[i].unkD8 = mpColNodes[i].unkE8 = mpColNodes[i].unkC8;
            mpColNodes[i].unk18 = mpColNodes[i].unk58;
        }
    }
}

void uChain::FUN_0062b214(u32 a, nCollision::cCollisionNodeObject*, nCollision::cCollisionNode* node, const MtRayHit*,
                          u32, u32, u32, u32 index, u32) {
    if (!mForcedInvalid) {
        if (!a) {
            unk2D0[unk2F0] = node->vf50(index);
            if (++unk2F0 > 8) {
                unk2F0 = 7;
            }
        }
    }
}

void uChain::FUN_0062b26c() {
    deleteColliderNode();
    mpColliderNode = new (16) sCollision::Node(0, -1, -1, 0);
    if (!mpColliderNode) {
        mForcedInvalid = true;
        return;
    }
    mpColliderNode->setUnk60(mColliderFilter);
    mpColliderNode->FUN_00139ffc(&unk198, -1, -1, 0, 0, 0);
    mColliderCollision = 1;
}

#ifdef NON_MATCHING
// In the second call to sCollision the original takes the address of the callback's constant before it loads the
// instance; 2 words off. updateBounds, which this calls, is not matched either.
void uChain::vf20() {
    if (!mForcedInvalid) {
        updateBounds();
        if (mColliderCollision) {
            unk2F0 = 0;
            sCollision::Node* node = mpColliderNode;
            sCollision::getInstance()->FUN_0017d70c(node, mColliderType);
            sCollision::getInstance()->FUN_0015c184(mpColliderNode, mColliderType, this,
                                                    static_cast<sCollision::NodeFunc>(&uChain::FUN_0062b214), 0, 0);
        }
    }
}
#endif

#ifdef NON_MATCHING
// The original has quatToMatrix in place, and armcc does not put a helper of this size in place in a file that
// uses it three times. With it in place, the order of the products and the registers still differ.
void uChain::FUN_0062b3b0() {
    if (mForcedInvalid || !mpTargetModel || !(mpTargetModel->mModelStatus & 1)) {
        return;
    }
    FUN_00239490();
    FUN_00623dd8();
    uJointAnimator::vf24();
    unkE0 = DAT_008edab0;
    quatToMatrix(mpTargetModel->mQuat, unkF0);
    unk190 = -1;
    unkD0 = MtVector3(mpTargetModel->unkB0.v[3].x, mpTargetModel->unkB0.v[3].y, mpTargetModel->unkB0.v[3].z);
    if (mpColModel && (mpColModel->mModelStatus & 1)) {
        FUN_006273b4();
    }
}
#endif

#ifdef NON_MATCHING
// The original has quatToMatrix in place, and armcc does not put a helper of this size in place in a file that
// uses it three times. With it in place, the order of the products and the registers still differ.
void uChain::vf24() {
    if (mForcedInvalid || !FUN_00621af8()) {
        return;
    }
    uJointAnimator::vf24();
    unkE0 = MtVector3(mpTargetModel->unkB0.v[3].x, mpTargetModel->unkB0.v[3].y, mpTargetModel->unkB0.v[3].z);
    unkE0 -= unkD0;
    quatToMatrix(mpTargetModel->mQuat, unkF0);
    unk190 = -1;
    if (unkC8) {
        FUN_0062bf14(unkC8);
        unkC8 = 0;
    }
    f32 delta = getDeltaTime() > 2.0f ? 2.0f : getDeltaTime();
    mCP.unk08 = mCP.mTimeScale * delta;
    mCP.unk0C = mCP.unk08 / mCP.mSolve;
    FUN_00624fb0();
    vf50();
    vf4C();
    FUN_0062a210();
    unkD0 = MtVector3(mpTargetModel->unkB0.v[3].x, mpTargetModel->unkB0.v[3].y, mpTargetModel->unkB0.v[3].z);
}
#endif

#ifdef NON_MATCHING
// Every step is the original's; two words shorter. Some registers differ where a joint's place is copied, and loads
// and sums come in another order where the gust is added to a joint and turned by the model's rotation.
void uChain::FUN_0062b534(u32 no) {
    const Unk006248ec::Info& info = mpChain->mpChainInfo[no];
    const Unk006248ec::Node* node = info.getNodes();
    Unk00613eac* state = mpNodes[no];
    f32 step = mCP.unk08 * info.unk14;
    bool gust = false;
    f32 time = mCP.mTimeScale * info.unk14;
    if (mCP.mExforceFlag) {
        mCP.unk50 -= time;
        if (mCP.unk50 < 0.0f) {
            gust = true;
            mCP.unk50 = mCP.mRandomForceStep;
            mCP.unk4C = 0.0f;
            state[0].unkA0.x = randomUnit() * mCP.mRandomExforce.x;
            state[0].unkA0.y = randomUnit() * mCP.mRandomExforce.y;
            state[0].unkA0.z = randomUnit() * mCP.mRandomExforce.z;
        }
        if (mCP.mRandomForceStep / time < 4.0f) {
            mCP.unk4C = MT_PI * 0.5f;
        } else {
            mCP.unk4C += time * (MT_PI / mCP.mRandomForceStep);
        }
    }
    for (u32 i = 0; i < info.mNodeNum; i++) {
        if (node[i].unk00 & 1) {
            state[i].unk60 = jointPos(node[i].mJointNo);
        } else if (!mCP.mTransApplyWorld) {
            state[i].unk60 += unkE0;
        }
        if (mCP.mExforceFlag) {
            if (gust) {
                if (mCP.mRandomDumpingFlag) {
                    state[i].unkA0.x = randomUnit() * mCP.mRandomExforce.x;
                    state[i].unkA0.y = randomUnit() * mCP.mRandomExforce.y;
                    state[i].unkA0.z = randomUnit() * mCP.mRandomExforce.z;
                } else {
                    state[i].unkA0 = state[0].unkA0;
                }
            }
            state[i].unk90 = mCP.mConstantExforce;
            state[i].unk90 += state[i].unkA0 * sinf(mCP.unk4C);
            if (!mCP.mExforceApplyWorld) {
                state[i].unk90 = rotate(state[i].unk90, unkF0);
            }
        } else {
            state[i].unk90 = DAT_008edab0;
        }
    }
    if (!mForcedInvalid && mpColModel && mStaticColEnable) {
        for (u32 i = 0; i < mCP.mColInfoNum; i++) {
            if (mpColNodes[i].unk00 & 1) {
                mpColNodes[i].unkD8 = mpColNodes[i].unkE8;
                mpColNodes[i].unkA8 = mpColNodes[i].unkB8;
                mpColNodes[i].unkF8 = 0.0f;
            }
        }
    }
    for (u32 k = 0; k < mCP.mSolve; k++) {
        FUN_00624620();
        for (u32 i = 0; i < info.mNodeNum; i++) {
            const Unk006248ec::Info& chain = mpChain->mpChainInfo[no];
            switch (chain.unk01) {
                case 1:
                    FUN_00629b64(no);
                    break;
                case 2:
                    FUN_00629edc(no);
                    break;
            }
            if (mColliderCollision) {
                FUN_0062a3fc(no);
            }
            if (mStaticColEnable) {
                FUN_006283e8(no);
            }
            if (mScrCollision) {
                FUN_00624a4c(no);
            }
            FUN_00621c4c(no);
            f32 h = step / (info.mNodeNum * mCP.mSolve);
            for (u32 j = 0; j < info.mNodeNum; j++) {
                if (!(node[j].unk00 & 1)) {
                    if (node[j].unk30 > 0.0f) {
                        state[j].unk50 += state[j].unk80 * (1.0f / node[j].unk30 * h);
                    } else {
                        state[j].unk50 += state[j].unk80 * h;
                    }
                    state[j].unk60 += state[j].unk50 * h;
                }
            }
        }
    }
    for (u32 i = 0; i < info.mNodeNum; i++) {
        state[i].unk50 *= 1.0f - step * node[i].unk3C;
        f32 drag = mCP.mSpeedDump * info.unk18;
        if (mCP.mRandomDumpingFlag) {
            f32 loss = static_cast<u16>(DAT_0090dc70.FUN_0066dd6c()) * drag * (1.0f / 65536.0f);
            state[i].unk50 *= 1.0f - step * loss;
        } else {
            state[i].unk50 *= 1.0f - step * drag;
        }
    }
    FUN_006259e0(no);
}
#endif

#ifdef NON_MATCHING
// The original has quatToMatrix in place, and armcc does not put a helper of this size in place in a file that
// uses it three times. With it in place, the order of the products and the registers still differ.
void uChain::FUN_0062bf14(u32 num) {
    if (mForcedInvalid || !FUN_00621af8()) {
        return;
    }
    uJointAnimator::vf24();
    unkE0 = MtVector3(mpTargetModel->unkB0.v[3].x, mpTargetModel->unkB0.v[3].y, mpTargetModel->unkB0.v[3].z);
    unkE0 -= unkD0;
    quatToMatrix(mpTargetModel->mQuat, unkF0);
    unk190 = -1;
    for (u32 i = 0; i < num; i++) {
        mCP.unk08 = 1.0f;
        mCP.unk0C = 1.0f;
        FUN_00624fb0();
        vf50();
        FUN_0062a210();
    }
    vf4C();
    unkD0 = MtVector3(mpTargetModel->unkB0.v[3].x, mpTargetModel->unkB0.v[3].y, mpTargetModel->unkB0.v[3].z);
}
#endif
