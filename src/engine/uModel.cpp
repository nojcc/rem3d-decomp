#include "engine/uModel.h"
#include "engine/rMotionList.h"
#include "engine/sScene.h"
#include "engine/uConstraint.h"

#include <string.h>

MT_NEW_INSTANCE(uModel::Joint)
MT_NEW_INSTANCE(uModel::JointDAGNode)

uModel::Constraint::MyDTI uModel::Constraint::DTI("uModel::Constraint", dtiOf<MtObject>(), sizeof(uModel::Constraint),
                                                  0, 1);
uModel::JointDAGNode::MyDTI uModel::JointDAGNode::DTI("uModel::JointDAGNode", dtiOf<MtObject>(),
                                                      sizeof(uModel::JointDAGNode));
uModel::Joint::MyDTI uModel::Joint::DTI("uModel::Joint", dtiOf<MtObject>(), sizeof(uModel::Joint));

uModel::Joint::Joint() {
    unk98_16 = 0;
    unk9C = 0;
}

void uModel::Joint::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mAttr", MtProperty::TYPE_U32, &Joint::getAttr, &Joint::setAttr, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mParent", MtProperty::TYPE_U32, &Joint::FUN_00719d9c, &Joint::FUN_00643948,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mSymmetry", MtProperty::TYPE_U32, &Joint::getSymmetry, &Joint::setSymmetry,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mType", MtProperty::TYPE_U32, &Joint::getType, &Joint::setType, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mNo", MtProperty::TYPE_U32, &Joint::getNo, &Joint::setNo,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mChildNum", MtProperty::TYPE_U32, &Joint::getChildNum,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, MtProperty::Func()));
    list->FUN_002234b8(MtProperty(this, "mLength", &mLength, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Constraint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpConstraint", reinterpret_cast<MtObject**>(&mpConstraint)));
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mQuat", &mQuat));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale));
    list->FUN_002234b8(MtProperty(this, "mTrans", &mTrans));
    list->FUN_002234b8(MtProperty(this, "mDepth", &mDepth));
}

uModel::Joint* uModel::Joint::FUN_00643918() {
    u32 no = mParent;
    return no != 255 ? &unk9C->unk25C[no] : 0;
}

void uModel::Joint::FUN_00643948(u32 parent) {
    mParent = parent;
}

void uModel::Joint::setSymmetry(u32 symmetry) {
    mSymmetry = symmetry;
}

void uModel::Joint::setNo(u32 no) {
    mNo = no;
}

void uModel::Joint::setAttr(u32 attr) {
    mAttr = attr;
}

void uModel::Joint::setType(u32 type) {
    mType = type;
}

void uModel::Joint::FUN_00643974(const MtVector3& scale) {
    mScale = scale;
}

MtMatrix uModel::Joint::FUN_00719cbc() const {
    MtMatrix m;
    quatTransToMatrix(mQuat, mTrans, m);
    return m;
}

void uModel::Motion::setMotionNo(u32 no) {
    mMotionNo = no;
    mState |= 2;
    mInterCount = mInterFrame;
}

u32 uModel::Motion::FUN_00643aac(u32 no, s32 from, s32 to) {
    const rMotionList::Sequence* sequence = mpSequence[no];
    if (!sequence) {
        return 0;
    }
    const rMotionList::SequenceKey* key = sequence->mpKey;
    s32 i = 0;
    s32 frame = 0;
    u32 value = 0;
    for (; i < sequence->mKeyNum; i++) {
        rMotionList::SequenceKey current = key[i];
        frame += current.frames;
        if (frame > from) {
            value |= current.value;
        }
        if (frame > to) {
            break;
        }
    }
    return value;
}

void uModel::Motion::FUN_00644304(f32 frame) {
    mPrevFrame = frame;
    mFrame = frame;
}

uModel::Motion::Motion() {
    mMotionNo = -1;
    mBlend = 1.0f;
    mInterCount = 0.0f;
    mInterFrame = 0.0f;
    unk60 = 0.0f;
    mState = 0;
    unk08 = 0;
    mAttr = 0;
    mPrevFrame = 0.0f;
    mFrame = 0.0f;
    unk14 = 0.0f;
    mSpeed = 1.0f;
    mFrameMax = 0.0f;
    unk10 = 0.0f;
    unk128 = 0;
    unk18 = 1.0f;
    unk20 = DAT_008edca0;
    unk30 = DAT_008edab0;
    memset(mSequence, 0, sizeof(mSequence));
    memset(mPrevSequence, 0, sizeof(mPrevSequence));
    memset(mpSequence, 0, sizeof(mpSequence));
    mInterCurve = DAT_008b6568;
    memset(unkD8, 0, sizeof(unkD8));
}

uModel::Motion::~Motion() {
    DTI.FUN_008048e0()->memFree(unk128);
}

MtObject* uModel::Constraint::MyDTI::newInstance() const {
    return 0;
}

bool uModel::Motion::FUN_00719ea0() const {
    if (mState & 4) {
        return true;
    }
    return false;
}

MT_NEW_INSTANCE(uModel::Motion)

MT_NEW_INSTANCE(uModel)

void uModel::FUN_0063b1fc(u32 num) {
    if (mBlendNum == num) {
        return;
    }
    if (mpModel == 0 || unk258 == 0) {
        mBlendNum = num;
        return;
    }
    u32 jointNum = unk258;
    for (u32 i = 0; i < mBlendNum; i++) {
        DTI.FUN_008048e0()->memFree(mMotion[i].unk128);
        mMotion[i].unk128 = 0;
    }
    mBlendNum = num;
    if (jointNum) {
        for (u32 i = 0; i < mBlendNum; i++) {
            u32 size = jointNum * sizeof(Motion::Unk128);
            Motion::Unk128* work = static_cast<Motion::Unk128*>(DTI.FUN_008048e0()->memAlloc(size, 16));
            mMotion[i].unk128 = work;
            if (work) {
                memset(work, 0, size);
            }
            mMotion[i].mState |= 2;
        }
    }
}

void uModel::FUN_0063b2f4(u32 num) {
}

const rMotionList::Motion* uModel::FUN_0063ce68(u32 no) {
    if (no == 0xffff) {
        return 0;
    }
    rMotionList* list = mpMotionList[(no >> 8) & 0xf];
    if (!list) {
        return 0;
    }
    return list->getMotion(no & 0xff);
}

// The walk over the parents is written out: with markWithParents in its place the second loop uses other registers.
void uModel::FUN_0063d7a0() {
    Joint work;
    u32 num = unk258;
    for (u32 i = 0; i < num; i++) {
        u32 depth = 0;
        for (Joint* joint = &unk25C[i]; joint->mParent != 255; joint = FUN_006428b8(joint->mParent)) {
            depth++;
        }
        unk25C[i].mDepth = depth;
        unk25C[i].unk98_16 = 0;
    }
    for (u32 i = 0; i < num; i++) {
        if (unk25C[i].mpConstraint) {
            Joint* joint = &unk25C[i];
            if (joint->unk9C == this) {
                joint->unk98_16 = 1;
                while (joint->mParent != 255) {
                    joint = FUN_006428b8(joint->mParent);
                    joint->unk98_16 = 1;
                }
            }
        }
    }
    FUN_0063febc();
}

u32 uModel::FUN_0063f6cc() {
    return sizeof(mpMotionList) / sizeof(mpMotionList[0]);
}

void uModel::FUN_0063f6d4(u32 num) {
}

rMotionList* uModel::FUN_0063ff84(u32 bank) {
    return mpMotionList[bank];
}

void uModel::vf44() {
    uBaseModel::vf44();
    FUN_0063ffa8();
}

#ifdef NON_MATCHING
// Part of the way from a to b, component by component. The names of these three are ours.
static inline MtQuaternion lerp(const MtQuaternion& a, const MtQuaternion& b, f32 t) {
    MtQuaternion out;
    out.x = a.x * (1.0f - t) + b.x * t;
    out.y = a.y * (1.0f - t) + b.y * t;
    out.z = a.z * (1.0f - t) + b.z * t;
    out.w = a.w * (1.0f - t) + b.w * t;
    return out;
}
static inline MtVector3 lerp(const MtVector3& a, const MtVector3& b, f32 t) {
    return MtVector3(a.x * (1.0f - t) + b.x * t, a.y * (1.0f - t) + b.y * t, a.z * (1.0f - t) + b.z * t);
}
// The same for two rotations, the shorter way round.
static inline MtQuaternion nlerp(const MtQuaternion& a, const MtQuaternion& b, f32 t) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f) {
        return lerp(a, -b, t);
    }
    return lerp(a, b, t);
}

// The original takes the address of the motion before reading its state, negates the parts of the pose's quaternion one
// at a time, reading them again after the dot product, and gives the values other registers. Ours is 11 words shorter.
void uModel::FUN_0063ffa8() {
    for (u32 i = 0; i < mBlendNum; i++) {
        if (mMotion[i].mState & 0x100) {
            u32 num = unk258;
            for (u32 j = 0; j < num; j++) {
                const Unk0063d290& pose = unkC40[j];
                if (pose.unk00 == -1) {
                    continue;
                }
                f32 rate = mMotion[pose.unk00].unk60;
                if (rate == 0.0f) {
                    continue;
                }
                Joint& joint = unk25C[j];
                joint.mQuat = nlerp(joint.mQuat, pose.unk08, rate);
                joint.mTrans = lerp(joint.mTrans, pose.unk18, rate);
                joint.mScale = lerp(joint.mScale, pose.unk28, rate);
            }
            return;
        }
    }
}
#endif

void uModel::vf48() {
    if (mMotionCalcFlag & 0x82004140) {
        vf60(0);
        return;
    }
    uBaseModel::vf48();
    u32 num = unk258;
    if (mMotionCalcFlag & 0x1000000) {
        if (unkC89) {
            FUN_00640304();
            unkC89 = false;
        }
        for (u32 i = 0; i < num; i++) {
            Joint* joint = &unk25C[unk264[i]];
            if (!(joint->getAttr() & 0x20)) {
                FUN_006444f0(joint);
                if (joint->mpConstraint) {
                    joint->mpConstraint->vf18(joint, this);
                }
            }
        }
    } else {
        for (u32 i = 0; i < num; i++) {
            Joint* joint = &unk25C[i];
            if (!(joint->getAttr() & 0x20)) {
                FUN_006444f0(joint);
            }
        }
    }
    putJointsMoved();
}

void uModel::vf60(u32 flags) {
    if (flags & 4) {
        uBaseModel::vf48();
        return;
    }
    if (unkC89) {
        FUN_00640304();
        unkC89 = false;
    }
    uBaseModel::vf48();
    u32 calc = mMotionCalcFlag;
    u32 num = unk258;
    bool constrain = !((calc & 0x1000000) && (flags & 2));
    u32 only = flags & 1;
    if (calc & 0x4040) {
        for (u32 i = 0; i < num; i++) {
            Joint* joint = &unk25C[unk264[i]];
            if (!(joint->getAttr() & 0x20) && (!only || joint->unk98_16)) {
                FUN_0063c708(joint, calc);
                if (constrain && joint->mpConstraint) {
                    joint->mpConstraint->vf18(joint, this);
                }
            }
        }
        unk104_6 |= 1;
    } else {
        for (u32 i = 0; i < num; i++) {
            Joint* joint = &unk25C[unk264[i]];
            if (!(joint->getAttr() & 0x20) && (!only || joint->unk98_16)) {
                FUN_006444f0(joint);
                if (constrain && joint->mpConstraint) {
                    joint->mpConstraint->vf18(joint, this);
                }
            }
        }
    }
    putJointsMoved();
}

// NON_MATCHING: the original falls through to the quick branch of the first push, not the growing one; it tests
// "failed" straight after the first loop, with the block for a failed allocation behind that test; it reads a list's
// length and room apart in the second loop; and it gives several values other registers. 234 of 634 words off, this
// being 6 words shorter.
#ifdef NON_MATCHING
void uModel::FUN_00640304() {
    u32 num = unk258;
    MtArray nodes(num, false);
    bool failed = false;
    for (u32 i = 0; i < num; i++) {
        Joint* joint = &unk25C[i];
        joint->unk98_16 = 0;
        JointDAGNode* node = new JointDAGNode;
        if (node) {
            node->unk18 = joint;
            nodes.push(node);
        } else {
            failed = true;
            for (u32 j = 0; j < i; j++) {
                delete nodes.mpArray[j];
            }
            nodes.release();
            break;
        }
    }
    if (failed) {
        return;
    }
    for (u32 i = 0; i < num; i++) {
        JointDAGNode* node = static_cast<JointDAGNode*>(nodes.mpArray[i]);
        u32 parent = node->unk18->FUN_00719d9c();
        if (parent != 255) {
            node->mChildren.push(nodes.mpArray[parent]);
        }
    }
    for (u32 i = 0; i < num; i++) {
        Joint* joint = &unk25C[i];
        JointDAGNode* node = static_cast<JointDAGNode*>(nodes.mpArray[i]);
        if (!joint->mpConstraint) {
            continue;
        }
        if (joint->unk9C == this) {
            markWithParents(joint);
        }
        if (isA<uConstraint::cConstraint>(joint->mpConstraint)) {
            uConstraint* constraint = static_cast<uConstraint::cConstraint*>(joint->mpConstraint)->mpParent;
            for (; constraint; constraint = constraint->mpNextCns) {
                u32 targetNum = constraint->vf48();
                for (u32 j = 0; j < targetNum; j++) {
                    addTarget(node, constraint->vf4C(j), nodes);
                }
            }
        } else {
            u32 targetNum = joint->mpConstraint->vf1C();
            for (u32 j = 0; j < targetNum; j++) {
                addTarget(node, joint->mpConstraint->vf20(j), nodes);
            }
        }
    }
    for (u32 i = 0; i < num; i++) {
        FUN_00640ea0(static_cast<JointDAGNode*>(nodes.mpArray[i]));
    }
    for (u32 i = 0; i < num; i++) {
        JointDAGNode* node = static_cast<JointDAGNode*>(nodes.mpArray[i]);
        node->unk18->mDepth = node->mDepth;
    }
    nodes.deleteAll();
    FUN_0063febc();
}
#endif

u32 uModel::FUN_00640ea0(JointDAGNode* node) {
    u32 num = node->mChildren.mLength;
    node->mVisited = true;
    if (num == 0) {
        node->mDepth = 0;
    } else if (num >= 2) {
        u32 depth = 0;
        for (u32 i = 0; i < num; i++) {
            JointDAGNode* child = static_cast<JointDAGNode*>(node->mChildren.mpArray[i]);
            if (!child->mVisited) {
                u32 childDepth = FUN_00640ea0(child) + 1;
                if (depth < childDepth) {
                    depth = childDepth;
                }
            }
        }
        node->mDepth = depth;
    } else {
        node->mDepth = FUN_00640ea0(static_cast<JointDAGNode*>(node->mChildren.mpArray[0])) + 1;
    }
    node->mVisited = false;
    return node->mDepth;
}

void uModel::FUN_00640f40() {
    unkC89 = true;
}

uModel::Joint* uModel::FUN_006428b8(u32 index) {
    return &unk25C[index];
}

void uModel::vf20() {
    FUN_0063b004();
    vf44();
    vf48();
}

void uModel::vf28() {
}

const char* uModel::getName() {
    if (mpModel == 0) {
        return cUnit::getName();
    }
    const char* path = mpModel->mPath;
    u32 i = 0;
    u32 pos = 0;
    for (; path[i]; i++) {
        if (path[i] == '\\') {
            pos = i + 1;
        }
    }
    return path + pos;
}

bool uModel::vf64(u32 no, u32 attr, f32 interp, f32 frame, f32 speed) {
    return vf68(0, no, attr, interp, frame, speed);
}

// NON_MATCHING: the original keeps the motion, the two frames and the counts of the inlined loop in other registers
// and reads a key with two loads; 1 word short.
#ifdef NON_MATCHING
bool uModel::vf68(u32 layer, u32 no, u32 attr, f32 interp, f32 frame, f32 speed) {
    Motion* motion = &mMotion[layer];
    f32 start = frame;
    f32 end = (attr & 0x20000) ? frame + motion->unk14 : start;
    motion->mInterFrame = interp;
    motion->mState = 2;
    motion->unk08 = 2;
    if (layer == 0 && motion->mMotionNo == 0xffff) {
        motion->mInterCount = 0.0f;
        motion->unk60 = 0.0f;
    } else {
        motion->mInterCount = interp;
        motion->unk60 = 1.0f;
        motion->mState = 0x102;
    }
    motion->mMotionNo = no;
    motion->mSpeed = speed;
    motion->mAttr = attr;
    motion->mBlend = 1.0f;
    motion->mLoopFrame = 0.0f;
    const rMotionList::Motion* data = FUN_0063ce68(no);
    if (mpModel && data) {
        motion->mFrameMax = data->mFrameNum - 1;
        if (start < 0.0f) {
            start = 0.0f;
        }
        if (motion->mFrameMax < start) {
            start = motion->mFrameMax;
        }
        if (motion->mFrameMax < end) {
            end = motion->mFrameMax;
        }
        if (data->unk0C < 0) {
            motion->mAttr |= 4;
        }
        motion->mPrevFrame = end;
        motion->unk10 = frame;
        s32 from = start;
        s32 to = end;
        motion->mFrame = motion->mPrevFrame;
        for (s32 i = 0; i != 4; i++) {
            motion->mpSequence[i] = &data->mSequence[i];
            motion->mSequence[i] = motion->FUN_00643aac(i, from, to);
        }
        return true;
    }
    motion->mPrevFrame = 0.0f;
    motion->unk10 = 0.0f;
    motion->mFrame = 0.0f;
    motion->mFrameMax = 0.0f;
    motion->mAttr &= ~0x40;
    for (s32 i = 0; i < 4; i++) {
        motion->mSequence[i] = 0;
    }
    motion->mMotionNo = 0xffff;
    return false;
}
#endif

uModel::uModel() {
    mDrawMode = 0x827;
    mModelStatus = 0;
    unk258 = 0;
    unk25C = 0;
    unkC04 = 0;
    unk260 = DAT_0083e2d4;
    memset(mpMotionList, 0, sizeof(mpMotionList));
    mBlendNum = 4;
    mpModel = 0;
    mUpdateNormal = false;
    unkBF8 = 0;
    mMotionBlurLimite = 100.0f;
    mMotionBlurDist = 2000.0f;
    mShowJointNo = true;
    unkC08 = 0;
    mParentJoint = false;
    unk264 = 0;
    unkC89 = false;
    mNullTransScale = DAT_008edac0;
    mDeltaPos = DAT_008edab0;
    mDeltaQuat = DAT_008edca0;
    unkC0C = this;
    unkC84 = 4;
    mMotionCalcFlag = 0;
    memset(mMorphWeight, 0, sizeof(mMorphWeight));
    unkC40 = 0;
}

uModel::~uModel() {
    if (unk25C) {
        delete[] unk25C;
        unk25C = 0;
    }
    DTI.FUN_008048e0()->memFree(unk264);
    if (unkC04) {
        for (u32 i = 0; i < unkC08; i++) {
            sScene::getInstance()->FUN_00620258(unkC04[i]);
        }
        DTI.FUN_008048e0()->memFree(unkC04);
    }
    for (u32 i = 0; i < 16; i++) {
        if (mpMotionList[i]) {
            mpMotionList[i]->FUN_00697960();
            mpMotionList[i] = 0;
        }
    }
    DTI.FUN_008048e0()->memFree(unkC40);
}

void uModel::FUN_006447ac(Joint* joint, u32 no) {
}

const MtMatrix& uModel::vf4C(s32 no) const {
    if (no < 0) {
        return unkB0;
    }
    u8 index = getJointIndex(no);
    if (index == 255) {
        return unkB0;
    }
    return unk25C[index].unk08;
}
