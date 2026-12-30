#include "engine/uCnsIK.h"

#include "engine/MtPropertyList.h"
#include "engine/cResource.h"

MT_NEW_INSTANCE(uCnsIK::uCnsJoint)
MT_NEW_INSTANCE(uCnsIK::JointInfo)
MT_NEW_INSTANCE(uCnsIK)

uCnsIK::uCnsJoint::MyDTI uCnsIK::uCnsJoint::DTI("uCnsIK::uCnsJoint", dtiOf<uConstraint>(), sizeof(uCnsJoint), 0, 2);
uCnsIK::JointInfo::MyDTI uCnsIK::JointInfo::DTI("uCnsIK::JointInfo", dtiOf<MtObject>(), sizeof(JointInfo));
uCnsIK::MyDTI uCnsIK::DTI("uCnsIK", dtiOf<uConstraint>(), sizeof(uCnsIK));

// The attribute bits 0x10 and 0x800 of the properties below have no known meaning.

// The image loads 0 again for the fourth member of each vector after a call; here one register keeps it.
#ifdef NON_MATCHING
uCnsIK::uCnsIK() : unkBB0(0x7fffffff, COLLISION_FILTER, 0, 0, 10, 0, 1, 1, 0, true) {
    mpCnsIKRes = 0;
    unkBC = 0;
    mJointNum = 3;
    mEffNo = 2;
    for (s32 i = 0; i < 4; i++) {
        mJointInfo[i].unk238 = i;
        mJointInfo[i].mpOwner = this;
        mJointInfo[i].mCnsJoint.unk68 = this;
    }
    mJointInfo[0].FUN_00634dbc(1);
    mJointInfo[1].FUN_00634dbc(2);
    mJointInfo[2].FUN_00634dbc(3);
    unk16C = 4;
    unk170 = 2;
    mFitDir = 1;
    mFitUp = 2;
    mEffectorLimitEnable = false;
    mEffPitchMin = -45.0f;
    mEffPitchMax = 45.0f;
    mEffRotMin = -90.0f;
    mEffRotMax = 90.0f;
    mEffDistMin = 20.0f;
    mEffDistMax = 100.0f;
    unkB28 = 0;
    unkB30 = DAT_008edab0;
    mJointLimitEnable = false;
    unkB18 = 0;
    unkB1C = 1;
    unkB24 = 0;
    unkA8 = DAT_008edab0;
    mCollisionEnable = false;
    unkB0C = -100000000.0f;
    unkAF8 = DAT_008edaf0;
    mGroundDistance = 200.0f;
    unkC8 = 0;
    mHeelOffset = 10.0f;
    mHeelHeight = 10.0f;
    unkAE8 = true;
    unkAE9 = false;
    unkAEC = 100.0f;
    unkAF0 = 50.0f;
    unkB20 = 0;
    unkBB0 = DAT_0090f888;
    mEffectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    unkCC4 = false;
    unkCC5 = false;
    mUpVectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    unkCB0 = 0;
    unkCB4 = 0;
    mEffectorTargetModelEnable = false;
    unkCC6 = false;
    unkCB8 = 0;
    unkCBC = 0;
    mUpVectorTargetModelEnable = false;
    unkC88 = 100.0f;
    unkC8C = false;
    unkC78 = 0.5f;
    unkC7C = 0.5f;
    unkC80 = 0.0f;
    unkC84 = 200.0f;
    mEffectorControl = 0;
    const MtMatrix& identity = MtMatrix::identity();
    MtMatrix& offset = mOffsetMat;
    offset.v[0] = identity.v[0];
    offset.v[1] = identity.v[1];
    offset.v[2] = identity.v[2];
    offset.v[3] = identity.v[3];
    mTransScale = DAT_008edac0;
    mCenterPosOffset = DAT_008edab0;
    mCenterRefJntNo = -1;
    mUseScale = true;
}
#endif

void uCnsIK::JointInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "mJntNo", MtProperty::TYPE_S32, &JointInfo::FUN_0071990c, &JointInfo::FUN_00634dbc));
    list->FUN_002234b8(MtProperty(this, "mRotMin", &mRotMin));
    list->FUN_002234b8(MtProperty(this, "mRotMax", &mRotMax));
    list->FUN_002234b8(MtProperty(this, "mReverse", &mReverse));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "mScaleOffset", &mScaleOffset));
    list->FUN_002234b8(MtProperty(this, "mLen", &mLen, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCnsJoint", mCnsJoint, MtProperty::ATTR_GROUP));
    if (mpJoint) {
        list->FUN_002234b8(MtProperty(this, "mpJoint", &mpJoint, MtProperty::ATTR_GROUP | MtProperty::ATTR_10));
    }
}

bool uCnsIK::JointInfo::FUN_00634dbc(s32 no) {
    if (no < 0) {
        no = -1;
    }
    mJntNo = no;
    uModel* model = mpOwner->vf68();
    if (model) {
        if (unk238 == 0) {
            mpOwner->FUN_001d442c(model, no);
        } else {
            mCnsJoint.FUN_001d442c(model, no);
        }
    }
    mpOwner->countJoints();
    return true;
}

// The image copies the matrices inline; here MtMatrix::operator= is called.
#ifdef NON_MATCHING
uCnsIK::JointInfo::JointInfo() {
    unk234 = 0.0f;
    unk240 = false;
    mJntNo = -1;
    mpJoint = 0;
    mRotMin = -90.0f;
    mRotMax = 90.0f;
    unk08 = MtMatrix::identity();
    unk108 = MtMatrix::identity();
    unk48 = MtMatrix::identity();
    unk148 = MtMatrix::identity();
    unk88 = MtMatrix::identity();
    unkC8 = MtMatrix::identity();
    unk241 = false;
    unk228 = MtFloat3(DAT_008edab0.x, DAT_008edab0.y, DAT_008edab0.z);
    mLen = 0.0f;
    mOffset = 0.0f;
    mScaleOffset = 1.0f;
    unk198 = 1.0f;
    mCnsJoint.mpJointInfo = this;
    unk238 = 0;
    mReverse = false;
}
#endif

uCnsIK::JointInfo* uCnsIK::FUN_0062ea28(u32 index) {
    return &mJointInfo[index];
}

f32 uCnsIK::FUN_0062ea3c(f32 a, f32 b, f32 c) {
    f32 cosine = (b * b + c * c - a * a) / (2.0f * b * c);
    if (cosine > 1.0f) {
        cosine = 1.0f;
    }
    if (cosine < -1.0f) {
        cosine = -1.0f;
    }
    return cosine;
}

u32 uCnsIK::vf48() {
    u32 num = 0;
    if (mEffectorTargetModelEnable && unkCB0) {
        uModel::Joint* joint = unkCB0->getJoint(unkCB4);
        if (joint) {
            num++;
        }
    }
    if (mUpVectorTargetModelEnable && unkCB8) {
        uModel::Joint* joint = unkCB8->getJoint(unkCBC);
        if (joint) {
            num++;
        }
    }
    return num;
}

uModel::Joint* uCnsIK::vf4C(u32 no) {
    if (mEffectorTargetModelEnable && !mUpVectorTargetModelEnable) {
        if (unkCB0) {
            uModel::Joint* joint = unkCB0->getJoint(unkCB4);
            if (joint) {
                return joint;
            }
        }
    } else if (!mEffectorTargetModelEnable && mUpVectorTargetModelEnable) {
        if (unkCB8) {
            uModel::Joint* joint = unkCB8->getJoint(unkCBC);
            if (joint) {
                return joint;
            }
        }
    } else if (mEffectorTargetModelEnable && mUpVectorTargetModelEnable) {
        switch (no) {
            case 0:
                if (unkCB0) {
                    uModel::Joint* joint = unkCB0->getJoint(unkCB4);
                    if (joint) {
                        return joint;
                    }
                }
                // falls through
            case 1:
                if (unkCB8) {
                    uModel::Joint* joint = unkCB8->getJoint(unkCBC);
                    if (joint) {
                        return joint;
                    }
                }
        }
    }
    return 0;
}

u32 uCnsIK::FUN_006324bc() {
    return 4;
}

void uCnsIK::vf50(u32 value) {
    uConstraint::vf50(value);
    for (s32 i = 0; i < 4; i++) {
        if (mJointInfo[i].mJntNo == -1) {
            break;
        }
        if (i >= 1) {
            mJointInfo[i].mCnsJoint.vf50(mPri);
        }
    }
}

void uCnsIK::vf58() {
    vf5C();
    countJoints();
    for (s32 i = 0; i < mJointNum; i++) {
        mJointInfo[i].FUN_00634dbc(mJointInfo[i].mJntNo);
    }
    for (s32 i = mJointNum; i < 4; i++) {
        mJointInfo[i].FUN_00634dbc(-1);
    }
}

void uCnsIK::vf5C() {
    for (s32 i = 0; i < 4; i++) {
        if (i == 0) {
            FUN_001d4bb4();
        } else {
            mJointInfo[i].mCnsJoint.FUN_001d4bb4();
        }
    }
    unkCC4 = false;
}

void uCnsIK::vf6C(uModel* model) {
    uConstraint::vf6C(model);
    unkCB0 = model;
    unkCB8 = model;
}

const char* uCnsIK::getName() {
    if (mpCnsIKRes) {
        return mpCnsIKRes->mPath;
    }
    return cUnit::getName();
}

void uCnsIK::FUN_006324c4(u32 num) {
}

u32 uCnsIK::FUN_006352f4() {
    return unkBC;
}

MtMatrix uCnsIK::FUN_00630184() {
    MtMatrix m;
    m.v[0] = unk68.v[0];
    m.v[1] = unk68.v[1];
    m.v[2] = unk68.v[2];
    m.v[3] = unk68.v[3];
    m.v[3] = MtVector4(mEffectorPos, 1.0f);
    return m;
}

void uCnsIK::FUN_00630234(const MtMatrix& m) {
    MtMatrix& d = unk68;
    d.v[0] = m.v[0];
    d.v[1] = m.v[1];
    d.v[2] = m.v[2];
    d.v[3] = m.v[3];
}

uModel* uCnsIK::FUN_006327d8() {
    return unkCB0;
}

// NON_MATCHING: the steps are the original's, but all its products are in place, where ours calls product for two of
// them, and it copies the parent's matrix from one address where ours takes one for each row.
#ifdef NON_MATCHING
// The axis of m that axis numbers: 0 to 2 for its x, y and z, 3 to 5 for the same turned round. The name is ours.
static inline void getAxis(const MtMatrix& m, u32 axis, MtVector3& out) {
    switch (axis) {
        case 0:
            out = MtVector3(m.v[0]);
            break;
        case 1:
            out = MtVector3(m.v[1]);
            break;
        case 2:
            out = MtVector3(m.v[2]);
            break;
        case 3:
            out = -MtVector3(m.v[0]);
            break;
        case 4:
            out = -MtVector3(m.v[1]);
            break;
        case 5:
            out = -MtVector3(m.v[2]);
            break;
    }
}

bool uCnsIK::FUN_006302c0(uModel* model, JointInfo* info, s32 num, u32 dir, u32 up) {
    MtVector3 xAxis;
    MtVector3 yAxis;
    for (s32 i = 0; i < num; i++) {
        JointInfo& part = info[i];
        uModel::Joint* found = model->getJoint(part.mJntNo);
        part.mpJoint = found;
        if (!found) {
            return false;
        }
        mJointInfo[i].mCnsJoint.mIsEffector = i == num - 1;
        if (i > 0) {
            uModel::Joint* joint = part.getJoint();
            u32 parentNo = joint->mParent;
            if (mUseScale) {
                MtMatrix parent;
                MtVector3 scale;
                if (parentNo != 255) {
                    parent = model->unk25C[parentNo].unk08;
                    scale = joint->mScale;
                } else {
                    parent = model->vf4C(-1);
                    scale = MtVector3(1.0f, 1.0f, 1.0f);
                }
                MtMatrix local;
                quatTransToMatrix(joint->mQuat, joint->mTrans, local);
                f32 length0 = sqrtf(lengthSq(parent.v[0]));
                scale.x *= length0;
                f32 length1 = sqrtf(lengthSq(parent.v[1]));
                scale.y *= length1;
                f32 length2 = sqrtf(lengthSq(parent.v[2]));
                scale.z *= length2;
                if (length0 >= FLT_EPSILON) {
                    parent.v[0] *= 1.0f / length0;
                }
                if (length1 >= FLT_EPSILON) {
                    parent.v[1] *= 1.0f / length1;
                }
                if (length2 >= FLT_EPSILON) {
                    parent.v[2] *= 1.0f / length2;
                }
                local.v[3].x *= length0;
                local.v[3].y *= length1;
                local.v[3].z *= length2;
                local.v[0] *= scale.x;
                local.v[1] *= scale.y;
                local.v[2] *= scale.z;
                joint->unk08 = product(local, parent);
            } else {
                MtMatrix parent;
                if (parentNo != 255) {
                    parent = model->unk25C[parentNo].unk08;
                } else {
                    parent = model->vf4C(-1);
                }
                quatTransToMatrix(joint->mQuat, joint->mTrans, joint->unk08);
                joint->unk08 = product(joint->unk08, parent);
            }
        }
        getAxis(part.getJoint()->unk08, dir, xAxis);
        getAxis(part.getJoint()->unk08, up, yAxis);
        MtMatrix world;
        if (mUseScale) {
            part.unk198 = xAxis.length();
            part.unk188 =
                MtVector3(sqrtf(lengthSq(part.getJoint()->unk08.v[0])), sqrtf(lengthSq(part.getJoint()->unk08.v[1])),
                          sqrtf(lengthSq(part.getJoint()->unk08.v[2])));
            world = part.getJoint()->unk08;
            world.v[0] *= 1.0f / sqrtf(lengthSq(world.v[0]));
            world.v[1] *= 1.0f / sqrtf(lengthSq(world.v[1]));
            world.v[2] *= 1.0f / sqrtf(lengthSq(world.v[2]));
        } else {
            part.unk198 = 1.0f;
            part.unk188 = DAT_008edac0;
            world = part.getJoint()->unk08;
        }
        MtVector3 pos;
        if (i == 0) {
            pos = MtVector3(part.getJoint()->unk08.v[3]);
        } else {
            const MtMatrix& last = info[i - 1].unk08;
            const MtMatrix& here = part.getJoint()->unk08;
            f32 along = (here.v[3].x - last.v[3].x) * last.v[0].x + (here.v[3].y - last.v[3].y) * last.v[0].y +
                        (here.v[3].z - last.v[3].z) * last.v[0].z;
            pos = MtVector3(last.v[3].x + last.v[0].x * along, last.v[3].y + last.v[0].y * along,
                            last.v[3].z + last.v[0].z * along);
        }
        FUN_001d4c4c(part.unk08, xAxis, yAxis, MtVector4(pos, 1.0f));
        part.unk148 = product(world, inverseRigid(part.unk08));
    }
    for (s32 i = 0; i < num - 1; i++) {
        const MtVector4& next = info[i + 1].unk08.v[3];
        const MtVector4& here = info[i].unk08.v[3];
        f32 length = sqrtf(lengthSq(MtVector4(next.x - here.x, next.y - here.y, next.z - here.z, next.w - here.w)));
        info[i].mLen = (length + info[i].mOffset) * info[i].mScaleOffset;
        if (!(info[i].mLen > FLT_EPSILON)) {
            return false;
        }
    }
    info[num - 1].mLen = 0.0f;
    return true;
}
#endif

// NON_MATCHING: the steps are the original's, but its products and inverses are in place, where ours calls them.
#ifdef NON_MATCHING
void uCnsIK::FUN_00631698(uModel* model, JointInfo* info, s32 num) {
    u32 parentNo = info[0].getJoint()->mParent;
    MtMatrix parent;
    if (parentNo != 255) {
        parent = model->unk25C[parentNo].unk08;
    } else {
        parent = model->vf4C(-1);
    }
    if (mUseScale) {
        for (s32 i = 0; i < num; i++) {
            f32 length0 = sqrtf(lengthSq(parent.v[0]));
            f32 length1 = sqrtf(lengthSq(parent.v[1]));
            f32 length2 = sqrtf(lengthSq(parent.v[2]));
            parent.v[0] *= 1.0f / length0;
            parent.v[1] *= 1.0f / length1;
            parent.v[2] *= 1.0f / length2;
            info[i].unk88 = product(info[i].unk148, info[i].unk48);
            info[i].unkC8 = product(info[i].unk88, inverseRigid(parent));
            MtVector4& moved = info[i].unkC8.v[3];
            moved.x /= length0;
            moved.y /= length1;
            moved.z /= length2;
            moved.w = 0.0f;
            parent = mJointInfo[i].unk88;
        }
    } else {
        for (s32 i = 0; i < num; i++) {
            info[i].unk88 = product(info[i].unk148, info[i].unk48);
            info[i].unkC8 = product(info[i].unk88, inverseRigid(parent));
            info[i].unkC8.v[3].w = 0.0f;
            parent = mJointInfo[i].unk88;
        }
    }
}
#endif

// The image sets the flag's register before the first store.
#ifdef NON_MATCHING
void uCnsIK::FUN_006327e0(uModel* model) {
    unkCC4 = false;
    unkCB0 = model;
}
#endif

uModel* uCnsIK::FUN_0071985c() const {
    return unkCB8;
}

// The image sets the flag's register before the first store.
#ifdef NON_MATCHING
void uCnsIK::FUN_006327f0(uModel* model) {
    unkCB8 = model;
    unkCC6 = false;
}
#endif

u32 uCnsIK::FUN_00719864() const {
    return unkCB4;
}

void uCnsIK::FUN_00632800(u32 no) {
    unkCB4 = no;
}

u32 uCnsIK::FUN_0071986c() const {
    return unkCBC;
}

void uCnsIK::FUN_00632808(u32 no) {
    unkCBC = no;
}

// The two tests that let go of a target model are branches in the image and conditional code here, and the
// registers of the copies that follow differ with it. The image stores the limit coordinate as a word.
#ifdef NON_MATCHING
void uCnsIK::vf60(cResource* res) {
    bool ok = true;
    if (res) {
        ok = res->getDTI()->isKindOf(rCnsIK::DTI);
    }
    if (ok) {
        releaseResource(mpCnsIKRes);
        if (res) {
            res->FUN_00697924();
            mpCnsIKRes = static_cast<rCnsIK*>(res);
            uConstraint::vf60(res);
            for (s32 i = 0; i < 4; i++) {
                mJointInfo[i].FUN_00634dbc(-1);
            }
            for (s32 i = 0; i < static_cast<rCnsIK*>(res)->mJointNum; i++) {
                mJointInfo[i].FUN_00634dbc(mpCnsIKRes->mJoint[i].mJntNo);
                mJointInfo[i].mRotMin = mpCnsIKRes->mJoint[i].mRotMin;
                mJointInfo[i].mRotMax = mpCnsIKRes->mJoint[i].mRotMax;
                mJointInfo[i].mReverse = mpCnsIKRes->mJoint[i].mReverse;
                mJointInfo[i].mOffset = mpCnsIKRes->mJoint[i].mOffset;
                mJointInfo[i].mScaleOffset = mpCnsIKRes->mJoint[i].mScaleOffset;
            }
            mUseScale = mpCnsIKRes->mUseScale;
            unk16C = mpCnsIKRes->mDir;
            unk170 = mpCnsIKRes->mUp;
            mFitDir = mpCnsIKRes->mFitDir;
            mFitUp = mpCnsIKRes->mFitUp;
            mEffectorLimitEnable = mpCnsIKRes->mEffectorLimitEnable;
            mEffPitchMin = mpCnsIKRes->mEffPitchMin;
            mEffPitchMax = mpCnsIKRes->mEffPitchMax;
            mEffRotMin = mpCnsIKRes->mEffRotMin;
            mEffRotMax = mpCnsIKRes->mEffRotMax;
            mEffDistMin = mpCnsIKRes->mEffDistMin;
            mEffDistMax = mpCnsIKRes->mEffDistMax;
            mJointLimitEnable = mpCnsIKRes->mJointLimitEnable;
            mEffectorTargetModelEnable = mpCnsIKRes->mEffectorTargetModelEnable;
            unkCB4 = mpCnsIKRes->mEffectorTargetJointNo;
            if (mpCnsIKRes->mEffectorTargetModel) {
                unkCB0 = 0;
                unkCC4 = false;
            }
            mUpVectorTargetModelEnable = mpCnsIKRes->mUpVectorTargetModelEnable;
            unkCBC = mpCnsIKRes->mUpVectorTargetJointNo;
            if (mpCnsIKRes->mUpVectorTargetModel) {
                unkCB8 = 0;
                unkCC6 = false;
            }
            mCollisionEnable = mpCnsIKRes->mCollisionEnable;
            mHeelOffset = mpCnsIKRes->mHeelOffset;
            mHeelHeight = MtMax(mpCnsIKRes->mHeelHeight, 0.0f);
            unkAE8 = mpCnsIKRes->mFit;
            unkAEC = mpCnsIKRes->mCheckGroundLengthUpper;
            unkAF0 = mpCnsIKRes->mCheckGroundLengthLower;
            unkB0C = mpCnsIKRes->mGroundLevel;
            unkAE9 = mpCnsIKRes->mGroundDistAdapt;
            unkB18 = mpCnsIKRes->mEffLimitMode;
            unkB1C = mpCnsIKRes->mJointLimitMode;
            unkB20 = mpCnsIKRes->mCollisionMode;
            unkB24 = mpCnsIKRes->mEffectorBehavior;
            unkC88 = mpCnsIKRes->unk288;
            unkC8C = mpCnsIKRes->unk28C;
            unkB28 = mpCnsIKRes->mLimitCoord;
            unkB30 = mpCnsIKRes->mLimitCoordOffset;
            mEffectorControl = mpCnsIKRes->mEffectorControl;
            const MtMatrix& offset = mpCnsIKRes->mOffsetMat;
            mOffsetMat.v[0] = offset.v[0];
            mOffsetMat.v[1] = offset.v[1];
            mOffsetMat.v[2] = offset.v[2];
            mOffsetMat.v[3] = offset.v[3];
            mCenterRefJntNo = mpCnsIKRes->mCenterRefJntNo;
            mCenterPosOffset = mpCnsIKRes->mCenterPosOffset;
            mTransScale = mpCnsIKRes->mTransScale;
        }
    }
}
#endif

// The order of the loads and sums that make the line differs, and the address of the normal is formed before the
// first test.
#ifdef NON_MATCHING
u32 uCnsIK::vf84(MtVector3& pos, sCollision::TriangleInfo& info) {
    u32 result = 0;
    MtLineEnds line;
    line.unk00 = pos + MtVector3(0.0f, 1.0f, 0.0f) * unkAEC * mJointInfo[0].unk198;
    line.unk10 = pos + MtVector3(0.0f, -1.0f, 0.0f) * unkAF0 * mJointInfo[0].unk198;
    mGroundDistance = unkAF0 * mJointInfo[0].unk198;
    unkC8 = sCollision::mpInstance->FUN_00156058(line, 0, &info, unkBB0);
    f32 heelHeight = mHeelHeight * mJointInfo[0].unk198;
    f32 heelOffset = mHeelOffset * mJointInfo[0].unk198;
    if (unkC8) {
        if (unkAE9 && !unkCC4) {
            mGroundDistance = pos.y - heelOffset - mpModel->getPos().y;
            mGroundDistance = mGroundDistance > 0.0f ? mGroundDistance : 0.0f;
            pos.y = info.unk70.y + mGroundDistance + heelOffset;
            unkCC0 = info.unk70.y;
        } else {
            mGroundDistance = pos.y - heelOffset - info.unk70.y;
            mGroundDistance = mGroundDistance > 0.0f ? mGroundDistance : 0.0f;
        }
        if (mGroundDistance <= heelHeight) {
            unkAF8 = MtVector3(info.unk60.x, info.unk60.y, info.unk60.z);
            unkAF8 = unkAF8 * (1.0f / unkAF8.length());
            if (mGroundDistance == 0.0f) {
                pos.y = unkD0.unk70.y + heelOffset;
                result = 1;
            } else {
                result = 2;
            }
        }
    } else {
        mGroundDistance = pos.y - heelOffset - unkB0C;
        mGroundDistance = mGroundDistance > 0.0f ? mGroundDistance : 0.0f;
        if (unkAE9 && !unkCC4) {
            f32 above = pos.y - heelOffset - mpModel->getPos().y;
            if (above < 0.0f) {
                above = 0.0f;
            }
            f32 ground = mGroundDistance;
            if (ground >= unkAF0) {
                ground = unkCC0;
            }
            pos.y = ground + above + heelOffset;
        }
        if (mGroundDistance <= heelHeight) {
            unkC8 = 1;
            info.unk60 = unkAF8;
            info.unk70.x = pos.x;
            info.unk70.y = unkB0C;
            info.unk70.z = pos.z;
            if (mGroundDistance == 0.0f) {
                pos.y = unkD0.unk70.y + heelOffset;
                result = 1;
            } else {
                result = 2;
            }
        }
    }
    return result;
}
#endif

// NON_MATCHING: the original keeps all of the inverse of parent on the stack, and here its stores are dropped.
#ifdef NON_MATCHING
bool uCnsIK::vf7C(MtMatrix& m, MtVector3& offset, MtVector3& pos, const MtVector3& up, MtVector3* axis,
                  const MtMatrix& parent, f32 pitchMin, f32 pitchMax, f32 rotMin, f32 rotMax, f32 distMin,
                  f32 distMax) {
    f32 minPitch = pitchMin * MT_DEG_TO_RAD;
    f32 maxPitch = pitchMax * MT_DEG_TO_RAD;
    MtVector3 dir = rotate(offset, inverseRigid(parent));
    dir *= 1.0f / dir.length();
    if (dir.z > sinf(-minPitch)) {
        dir.z = 0.0f;
        if (dir.lengthSq() > FLT_EPSILON) {
            dir *= cosf(-minPitch) * (1.0f / dir.length());
            dir.z = sinf(-minPitch);
        }
    } else if (dir.z < sinf(-maxPitch)) {
        dir.z = 0.0f;
        if (dir.lengthSq() > FLT_EPSILON) {
            dir *= cosf(-maxPitch) * (1.0f / dir.length());
            dir.z = sinf(-maxPitch);
        }
    }
    dir = rotate(dir, parent);
    FUN_001d4d8c(m, dir, up, parent.v[3]);
    bool result = vf80(m, parent, axis, rotMin, rotMax);
    FUN_001d4d8c(m, MtVector3(m.v[0]), up, m.v[3]);
    f32 distance = (pos.x - m.v[3].x) * m.v[0].x + (pos.y - m.v[3].y) * m.v[0].y + (pos.z - m.v[3].z) * m.v[0].z;
    if (distance < distMin) {
        distance = distMin;
    } else if (distance > distMax) {
        distance = distMax;
    }
    offset = MtVector3(m.v[0]);
    offset *= distance;
    pos = MtVector3(m.v[3]);
    pos += offset;
    return result;
}
#endif

// NON_MATCHING: the original keeps the inverse of parent on the stack twice over, and here its stores are dropped.
#ifdef NON_MATCHING
bool uCnsIK::vf80(MtMatrix& m, const MtMatrix& parent, MtVector3* axis, f32 rotMin, f32 rotMax) {
    bool result = false;
    MtMatrix inverse = inverseRigid(parent);
    MtVector3 local = rotate(MtVector3(m.v[0]), inverse);
    MtVector3 rise(0.0f, 0.0f, local.z);
    local.z = 0.0f;
    f32 length = local.length();
    MtVector3 dir = local * (1.0f / length);
    f32 minAngle = rotMin * MT_DEG_TO_RAD;
    MtVector3 minDir(cosf(minAngle), sinf(minAngle), 0.0f);
    f32 maxAngle = rotMax * MT_DEG_TO_RAD;
    MtVector3 maxDir(cosf(maxAngle), sinf(maxAngle), 0.0f);
    MtVector3 middle;
    f32 dot = MtDot(maxDir, minDir);
    if (dot > 0.9999f) {
        if (rotMin != rotMax) {
            return false;
        }
        middle = minDir;
    } else if (dot < -0.9999f) {
        middle = MtVector3(maxDir.y, -maxDir.x, 0.0f);
    } else {
        MtVector3 normal = MtCross(minDir, maxDir);
        MtVector3 sum = minDir + maxDir;
        f32 scale = 1.0f / sum.length();
        if (normal.z > 0.0f) {
            middle = sum * scale;
        } else {
            middle = -(sum * scale);
        }
    }
    if (axis && !(*axis != DAT_008edab0)) {
        *axis = maxDir;
    }
    if (MtDot(dir, middle) < MtDot(minDir, middle)) {
        MtVector3 limit;
        result = true;
        if (axis) {
            limit = *axis;
        } else if (MtDot(minDir, dir) > MtDot(maxDir, dir)) {
            limit = minDir;
        } else {
            limit = maxDir;
        }
        MtVector3 x = rotate(limit.getNormalized() * length + rise, parent);
        FUN_001d4d8c(m, x, MtVector3(m.v[2]), m.v[3]);
    } else if (axis) {
        if (MtDot(minDir, dir) > MtDot(maxDir, dir)) {
            *axis = minDir;
        } else {
            *axis = maxDir;
        }
    }
    return result;
}
#endif

// NON_MATCHING: the steps are the original's, but its small helpers are all in place, where ours calls several of
// them, and it writes the products on the way up the joints straight into the matrix.
#ifdef NON_MATCHING
void uCnsIK::vf54(uModel::Joint* joint, uModel* model) {
    if (!mEnable || !(mBlendWeight > FLT_EPSILON)) {
        return;
    }
    switch (mJointNum) {
        case 3:
            if (mJointInfo[0].mJntNo == mJointInfo[1].mJntNo || mJointInfo[0].mJntNo == mJointInfo[2].mJntNo ||
                mJointInfo[1].mJntNo == mJointInfo[2].mJntNo) {
                return;
            }
            break;
        case 4:
            if (mJointInfo[0].mJntNo == mJointInfo[1].mJntNo || mJointInfo[0].mJntNo == mJointInfo[2].mJntNo ||
                mJointInfo[0].mJntNo == mJointInfo[3].mJntNo || mJointInfo[1].mJntNo == mJointInfo[2].mJntNo ||
                mJointInfo[1].mJntNo == mJointInfo[3].mJntNo || mJointInfo[2].mJntNo == mJointInfo[3].mJntNo) {
                return;
            }
            break;
        default:
            return;
    }
    unkBC = 0;
    if (!FUN_006302c0(model, mJointInfo, mJointNum, unk16C, unk170)) {
        return;
    }

    MtMatrix base;
    {
        MtVector3 reach = MtVector3(mJointInfo[mEffNo].unk08.v[3]) - MtVector3(mJointInfo[0].unk08.v[3]);
        MtVector3 side = MtVector3(mJointInfo[0].unk08.v[2]);
        FUN_001d4d8c(base, reach, side, mJointInfo[0].unk08.v[3]);
    }

    bool useEffector = true;
    bool useUp = true;
    if (mEffectorTargetModelEnable && mUpVectorTargetModelEnable && unkCB4 == unkCBC) {
        useEffector = false;
        useUp = false;
    }
    MtVector3 effectorPos = mEffectorPos;
    if (!unkCC4 && !mEffectorTargetModelEnable) {
        mEffectorPos = MtVector3(mJointInfo[mEffNo].unk08.v[3]);
    }

    if (mEffectorControl) {
        MtMatrix m;
        if (mEffectorControl & 8) {
            uModel::Joint* parent = mJointInfo[mEffNo].getJoint();
            m = parent->FUN_00719cbc();
            while (parent->mParent != 255) {
                parent = &mpModel->unk25C[parent->mParent];
                MtMatrix local;
                m = product(m, quatTransToMatrix(parent->mQuat, parent->mTrans, local));
            }
            m = product(m, mpModel->vf4C(-1));
        } else {
            m = mJointInfo[mEffNo].unk08;
        }
        mEffectorPos = MtVector3(m.v[3]);

        if (mEffectorControl & 4) {
            MtVector3 center;
            if (mCenterRefJntNo == -1 || mpModel->getJointIndex(mCenterRefJntNo) == 255) {
                center = mpModel->getPos() + rotate(mCenterPosOffset, mpModel->vf4C(-1));
            } else {
                center = mpModel->getJoint(mCenterRefJntNo)->mTrans + rotate(mCenterPosOffset, mpModel->vf4C(-1));
            }
            MtVector3 rel = mEffectorPos - center;
            MtVector3 local = rotate(rel, inverseRigid(mpModel->vf4C(-1)));
            MtVector3 scaled(local.x * mTransScale.x, local.y * mTransScale.y, local.z * mTransScale.z);
            mEffectorPos = center + rotate(scaled, mpModel->vf4C(-1));
        }
        if (mEffectorControl & 1) {
            MtVector3 flat(mEffectorPos.x - mpModel->getPos().x, 0.0f, mEffectorPos.z - mpModel->getPos().z);
            MtVector3 turned = rotate(flat, mOffsetMat);
            MtVector3 level(turned.x, 0.0f, turned.z);
            f32 height = sqrtf(turned.lengthSq() - level.lengthSq());
            if (turned.y < 0.0f) {
                mEffectorPos.y -= height;
            } else {
                mEffectorPos.y += height;
            }
            mEffectorPos += MtVector3(mOffsetMat.v[3]);
        }
        if (mEffectorControl & 2) {
            mJointInfo[mEffNo].getJoint()->unk08 = product(m, mOffsetMat);
        } else {
            unk68 = m;
        }
    }

    if (mEffectorTargetModelEnable && useEffector && unkCB0) {
        uModel::Joint* target = unkCB0->getJoint(unkCB4);
        if (target) {
            mEffectorPos = MtVector3(target->unk08.v[3]);
        }
    }
    if (unkCC4) {
        mEffectorPos = effectorPos;
    }

    if (!unkCC6 && !mUpVectorTargetModelEnable) {
        MtVector3 reach = MtVector3(mJointInfo[mEffNo].unk08.v[3]) - MtVector3(mJointInfo[0].unk08.v[3]);
        MtVector3 side = MtVector3(mJointInfo[0].unk08.v[2]);
        FUN_001d4d8c(base, reach, side, mJointInfo[0].unk08.v[3]);
        MtVector3 axis = MtCross(side, mEffectorPos - MtVector3(mJointInfo[0].unk08.v[3]));
        axis *= 1.0f / axis.length();
        axis *= 100.0f;
        mUpVectorPos = MtVector3(mJointInfo[0].unk08.v[3]) + mEffectorPos;
        mUpVectorPos *= 0.5f;
        mUpVectorPos += axis;
    } else if (unkCC6 || useUp) {
        if (mUpVectorTargetModelEnable && useUp) {
            uModel::Joint* target = unkCB8->getJoint(unkCBC);
            if (target) {
                mUpVectorPos = MtVector3(target->unk08.v[3]);
            }
        }
        FUN_001d4c4c(base, mEffectorPos - MtVector3(mJointInfo[0].unk08.v[3]),
                     mUpVectorPos - MtVector3(mJointInfo[0].unk08.v[3]), mJointInfo[0].unk08.v[3]);
    }

    MtMatrix parent;
    if (static_cast<u8>(unkB28) == 1) {
        MtMatrix turn;
        rotationXYZ(unkB30.x, unkB30.y, unkB30.z, turn);
        MtMatrix m = product(turn, FUN_001d5594(model, mJointInfo[0].mJntNo));
        MtVector3 x;
        MtVector3 y;
        getAxis(m, unk16C, x);
        getAxis(m, unk170, y);
        FUN_001d4c4c(m, x, y, m.v[3]);
        parent = m;
    } else {
        parent = base;
    }

    if (!unkCC5) {
        unk68 = mJointInfo[mEffNo].getJoint()->unk08;
    }
    mJointInfo[mEffNo].unk48 = mJointInfo[mEffNo].unk08;
    if (mCollisionEnable && !unkB20) {
        switch (vf84(mEffectorPos, unkD0)) {
            case 1:
                unkBC |= 5;
                break;
            case 2:
                unkBC |= 4;
                break;
        }
    }

    MtVector3 pos = mEffectorPos;
    MtVector3 offset = mEffectorPos - MtVector3(base.v[3]);
    MtVector3 up = MtVector3(base.v[2]);
    unk168 = false;
    MtMatrix rot = MtMatrix::identity();
    if (mEffectorLimitEnable) {
        unk168 = vf7C(rot, offset, pos, up, unkB18 ? 0 : &unkA8, parent, mEffPitchMin, mEffPitchMax, mEffRotMin,
                      mEffRotMax, mEffDistMin * mJointInfo[0].unk198, mEffDistMax * mJointInfo[0].unk198);
    } else {
        FUN_001d4d8c(rot, offset, up, base.v[3]);
    }
    if (!unkCC4) {
        mEffectorPos = pos;
    }

    if (mJointNum == 3) {
        FUN_0062c368(&mJointInfo[0], &mJointInfo[1], &mJointInfo[2], offset, rot, parent);
    } else if (mJointNum == 4) {
        FUN_0062ce5c(&mJointInfo[0], &mJointInfo[1], &mJointInfo[2], &mJointInfo[3], offset, rot, parent);
    } else {
        for (s32 i = 0; i < mJointNum; i++) {
            mJointInfo[i].unk48 = mJointInfo[i].unk08;
        }
    }
    FUN_00631698(model, mJointInfo, mJointNum);
    mJointInfo[0].mCnsJoint.vf54(joint, model);
}
#endif

cResource* uCnsIK::vf64() {
    return mpCnsIKRes;
}

void uCnsIK::vf2C(cDraw* context) {
}

void uCnsIK::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpCnsIKRes", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsIK::vf64),
                                  static_cast<MtProperty::SetResource>(&uCnsIK::vf60)));
    list->FUN_002234b8(MtProperty(this, "UpVector", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Dir", reinterpret_cast<s32*>(&unk16C)));
    list->FUN_002234b8(MtProperty(this, "Up", reinterpret_cast<s32*>(&unk170)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "IK Option", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mUseScale", &mUseScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mJointNum", &mJointNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mEffNo", &mEffNo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Joint List", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mJointInfo", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_0062ea28,
                                  &uCnsIK::FUN_00634da4, MtProperty::ATTR_ARRAY, &uCnsIK::FUN_006324bc,
                                  &uCnsIK::FUN_006324c4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "IK Status", MtProperty::TYPE_U32, &uCnsIK::FUN_006352f4,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Effector Control", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mEffectorControl", &mEffectorControl));
    list->FUN_002234b8(MtProperty(this, "mOffsetMat", &mOffsetMat));
    list->FUN_002234b8(MtProperty(this, "mCenterRefJntNo", &mCenterRefJntNo));
    list->FUN_002234b8(MtProperty(this, "mCenterPosOffset", &mCenterPosOffset));
    list->FUN_002234b8(MtProperty(this, "mTransScale", &mTransScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Effector Pos", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "Manipulate EffectorPos", &unkCC4));
    list->FUN_002234b8(MtProperty(this, "Manipulate Up Vector", &unkCC6));
    list->FUN_002234b8(MtProperty(this, "mEffectorPos", &mEffectorPos));
    list->FUN_002234b8(MtProperty(this, "mUpVectorPos", &mUpVectorPos));
    list->FUN_002234b8(MtProperty(this, "Manipulate EffectorRot", &unkCC5));
    list->FUN_002234b8(MtProperty(this, "mEffectorRot", MtProperty::TYPE_MATRIX, &uCnsIK::FUN_00630184,
                                  &uCnsIK::FUN_00630234, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mEffectorTargetModelEnable", &mEffectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mUpVectorTargetModelEnable", &mUpVectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mpEffectorTargetModel", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_006327d8,
                                  &uCnsIK::FUN_006327e0, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mpUpVectorTargetModel", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_0071985c,
                                  &uCnsIK::FUN_006327f0, MtProperty::ATTR_10));
    list->FUN_002234b8(
        MtProperty(this, "mEffectorTargetJointNo", MtProperty::TYPE_U32, &uCnsIK::FUN_00719864, &uCnsIK::FUN_00632800));
    list->FUN_002234b8(
        MtProperty(this, "mUpVectorTargetJointNo", MtProperty::TYPE_U32, &uCnsIK::FUN_0071986c, &uCnsIK::FUN_00632808));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Limit Option", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mEffectorLimitEnable", &mEffectorLimitEnable, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mJointLimitEnable", &mJointLimitEnable, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMin", &mEffPitchMin));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMax", &mEffPitchMax));
    list->FUN_002234b8(MtProperty(this, "mEffRotMin", &mEffRotMin));
    list->FUN_002234b8(MtProperty(this, "mEffRotMax", &mEffRotMax));
    list->FUN_002234b8(MtProperty(this, "mEffDistMin", &mEffDistMin));
    list->FUN_002234b8(MtProperty(this, "mEffDistMax", &mEffDistMax));
    list->FUN_002234b8(MtProperty(this, "Effector Limit Mode", reinterpret_cast<s32*>(&unkB18), MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Joint Limit Mode", reinterpret_cast<s32*>(&unkB1C), MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Limit Coordinate", reinterpret_cast<s32*>(&unkB28)));
    list->FUN_002234b8(MtProperty(this, "Limit Coordinate Offset", &unkB30));
    list->FUN_002234b8(MtProperty(this, "Effector Behavior", reinterpret_cast<s32*>(&unkB24), MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Collision Option", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCollisionEnable", &mCollisionEnable, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Collision Mode", reinterpret_cast<s32*>(&unkB20), MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mHeelOffset", &mHeelOffset, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "mHeelHeight", &mHeelHeight, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Fit Heel", &unkAE8));
    list->FUN_002234b8(MtProperty(this, "Ground Distance Adapt", &unkAE9));
    list->FUN_002234b8(MtProperty(this, "mFitDir", &mFitDir));
    list->FUN_002234b8(MtProperty(this, "mFitUp", &mFitUp));
    list->FUN_002234b8(MtProperty(this, "Check Upper", &unkAEC, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Check Lower", &unkAF0, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Ground Level", &unkB0C, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "Ground Normal", &unkAF8, MtProperty::ATTR_800));
    list->FUN_002234b8(
        MtProperty(this, "mGroundDistance", &mGroundDistance, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "SCollision Param", MtProperty::TYPE_GROUP));
    vf88(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void uCnsIK::vf88(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "CollisionType", &unkBB0.unk00));
    list->FUN_002234b8(MtProperty(this, "CollisionFilter", &unkBB0.unk08));
    list->FUN_002234b8(MtProperty(this, "CollisionCheckGroupBit", &unkBB0.unk04));
}

void uCnsIK::FUN_00634da4(JointInfo* info, u32 index) {
    mJointInfo[index].FUN_00634dbc(info->mJntNo);
}

void uCnsIK::uCnsJoint::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mIsEffector", &mIsEffector));
}
