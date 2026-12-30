#include "engine/uCnsTinyChain.h"

#include "engine/MtIntersect.h"
#include "engine/MtPropertyList.h"
#include "engine/cResource.h"

MT_NEW_INSTANCE(uCnsTinyChain::cChainNode)
MT_NEW_INSTANCE(uCnsTinyChain::cChainGroup)
MT_NEW_INSTANCE(uCnsTinyChain)

uCnsTinyChain::cChainNode::MyDTI uCnsTinyChain::cChainNode::DTI("uCnsTinyChain::cChainNode", dtiOf<uCnsGroup::cNode>(),
                                                                sizeof(cChainNode));
uCnsTinyChain::cChainGroup::MyDTI uCnsTinyChain::cChainGroup::DTI("uCnsTinyChain::cChainGroup",
                                                                  dtiOf<uCnsGroup::cGroup>(), sizeof(cChainGroup));
uCnsTinyChain::MyDTI uCnsTinyChain::DTI("uCnsTinyChain", dtiOf<uCnsGroup>(), sizeof(uCnsTinyChain));

void uCnsTinyChain::cChainNode::vf10(MtPropertyList* list) {
    cNode::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Joint Parameter", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mAttach", MtProperty::TYPE_U32, &cChainNode::FUN_0020d0a8, &cChainNode::FUN_0020d0b8));
    list->FUN_002234b8(
        MtProperty(this, "mRotMode", MtProperty::TYPE_U32, &cChainNode::FUN_0020c50c, &cChainNode::FUN_0020c518));
    list->FUN_002234b8(
        MtProperty(this, "mRefJntNo", MtProperty::TYPE_U32, &cChainNode::FUN_0020c58c, &cChainNode::FUN_0020c638));
    list->FUN_002234b8(
        MtProperty(this, "TargetPos", MtProperty::TYPE_VECTOR3, &cChainNode::FUN_0020c52c, &cChainNode::FUN_0020c55c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Chain Parameter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mAttr", MtProperty::TYPE_U32, &cChainNode::FUN_0020cf5c, &cChainNode::FUN_0020d014));
    list->FUN_002234b8(MtProperty(this, "mMass", &mMass));
    list->FUN_002234b8(MtProperty(this, "mElasticCoef", &mElasticCoef));
    list->FUN_002234b8(MtProperty(this, "mWindEff", &mWindEff));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Collision", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "ShapeObject", MtProperty::TYPE_U32, &cChainNode::FUN_0020cea0, &cChainNode::FUN_0020cebc));
    list->FUN_002234b8(
        MtProperty(this, "ShapeScroll", MtProperty::TYPE_U32, &cChainNode::FUN_0020ceb0, &cChainNode::FUN_0020ced0));
    list->FUN_002234b8(MtProperty(this, "mR", &mR));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Angle Limit", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mAngleMode", MtProperty::TYPE_U32, &cChainNode::FUN_0020c520, &cChainNode::FUN_0020c554));
    list->FUN_002234b8(
        MtProperty(this, "mAngleLimit", MtProperty::TYPE_F32, &cChainNode::FUN_0020c578, &cChainNode::FUN_0020c59c));
    list->FUN_002234b8(MtProperty(this, "mAngleAxisEdit", MtProperty::TYPE_MATRIX, &cChainNode::FUN_0020cf6c,
                                  &cChainNode::FUN_0020d01c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mAngleAxis", &mAngleAxis));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Node Info", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mLen", MtProperty::TYPE_F32, &cChainNode::FUN_0020cedc,
                                  &cChainNode::FUN_0020cee4, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mMat", &mMat, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

f32 uCnsTinyChain::cChainNode::FUN_0020cedc() {
    return mLen;
}

uCnsTinyChain::cChainNode::cChainNode(cChainGroup* group, u32 no)
    : mAttr(0), mAttach(0), mRotMode(0), mAngleMode(1), mRefJntNo(0), mShapeObject(1), mShapeScroll(1), mR(5.0f),
      mAngleAxis(MtMatrix::identity()), mAngleLimit(MT_PI / 4.0f), mMass(1.0f), mElasticCoef(1.0f), mWindEff(1.0f),
      mpGroup(group), mMat(MtMatrix::identity()), unkF8(0) {
    if (no == 0) {
        mAttach = 1;
    }
    unk108 = DAT_008edab0;
}

uCnsGroup::cNode* uCnsTinyChain::cChainGroup::vf38(u32 no) {
    return new cChainNode(this, no);
}

void uCnsTinyChain::cChainGroup::vf3C() {
    mpChainNodes = reinterpret_cast<cChainNode**>(mpNodes);
}

u32 uCnsTinyChain::cChainGroup::vf28(u32 no) {
    if (no == 0) {
        return mpOwner->vf48();
    }
    return 0;
}

void uCnsTinyChain::cChainGroup::vf34() {
    mpChainOwner->vf7C();
}

// NON_MATCHING: the original loads normal's x and z before its y and orders the float instructions differently;
// 0x20f9f0, same size, 35 words off.
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_0020f9f0(const MtVector3& from, MtVector3& pos, const MtVector3& normal) {
    MtVector3 dir = from - pos;
    MtVector3 n = normal;
    f32 lenSq = dir.lengthSq();
    f32 normalLenSq = n.lengthSq();
    if (lenSq > 0.0f && normalLenSq > 0.0f) {
        f32 len = sqrtf(lenSq);
        f32 normalLen = sqrtf(normalLenSq);
        dir *= 1.0f / len;
        n *= 1.0f / normalLen;
        f32 slide = 1.0f - fabsf(MtDot(dir, n));
        if (slide > 0.0f) {
            MtVector3 along = MtCross(MtCross(dir, n), n);
            along *= mFrictionCoef * slide * (normalLen * len);
            pos -= along;
        }
    }
}
#endif

void uCnsTinyChain::cChainGroup::vf10(MtPropertyList* list) {
    cGroup::vf10(list);
    list->FUN_002234b8(MtProperty(this, "AttrCollision", MtProperty::TYPE_U32, &cChainGroup::FUN_0021192c,
                                  &cChainGroup::FUN_00211938));
    list->FUN_002234b8(
        MtProperty(this, "AttrForce", MtProperty::TYPE_U32, &cChainGroup::FUN_0020ed28, &cChainGroup::FUN_0020ed40));
    list->FUN_002234b8(MtProperty(this, "Chain Parameter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGravity", &mGravity));
    list->FUN_002234b8(MtProperty(this, "mDamping", &mDamping));
    list->FUN_002234b8(MtProperty(this, "mTransForceCoef", &mTransForceCoef));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_SEPARATOR));
    list->FUN_002234b8(MtProperty(this, "Option Parameter", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFrictionCoef", &mFrictionCoef));
    list->FUN_002234b8(MtProperty(this, "mReflectCoef", &mReflectCoef));
    list->FUN_002234b8(MtProperty(this, "mSpringCoef", &mSpringCoef));
    list->FUN_002234b8(MtProperty(this, "mWindCoef", &mWindCoef));
    list->FUN_002234b8(MtProperty(this, "mLimitForce", &mLimitForce));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Collider", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mColAttribute", &mColAttribute));
    list->FUN_002234b8(MtProperty(this, "mColGroup", &mColGroup));
    list->FUN_002234b8(MtProperty(this, "mColType", &mColType));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

// The turn that takes one direction of length 1 to another. The name is ours.
static inline MtQuaternion rotationBetween(const MtVector3& from, const MtVector3& to) {
    MtQuaternion q;
    f32 dot = MtDot(to, from);
    if (dot < -0.999f) {
        // half a turn about any axis square to from
        const MtVector3 other = fabsf(from.x) < 0.01f   ? DAT_008edae0
                                : fabsf(from.y) < 0.01f ? DAT_008edaf0
                                                        : DAT_008edb00;
        MtVector3 axis = MtCross(from, other);
        axis *= 1.0f / axis.length();
        const f32 half = MT_PI * 0.5f;
        q.w = cosf(half);
        const f32 s = sinf(half);
        q.x = axis.x * s;
        q.y = axis.y * s;
        q.z = axis.z * s;
    } else {
        const f32 s = sqrtf((dot + 1.0f) * 2.0f);
        const MtVector3 axis = MtCross(from, to);
        const f32 scale = 1.0f / s;
        q.x = axis.x * scale;
        q.y = axis.y * scale;
        q.z = axis.z * scale;
        q.w = s * 0.5f;
    }
    return q;
}

// NON_MATCHING: the original has the whole product of the two matrices in place, where ours calls rowTimes, picks the
// axis for a half turn with branches and keeps other values in other registers (0x20f3b4).
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_0020f3b4() {
    if (!unk18) {
        return;
    }
    for (u32 i = 1; i < mNodeNum; i++) {
        cChainNode* node = mpChainNodes[i - 1];
        if (node->mRotMode != 0) {
            continue;
        }
        cChainNode* next = mpChainNodes[i];
        MtVector3 dir = MtVector3(next->mMat.v[3]) - MtVector3(node->mMat.v[3]);
        next->unkF4 = dir.length();
        MtQuaternion q;
        if (next->unkF4 > FLT_EPSILON) {
            MtVector3 rest = rotate(node->unkE0, unk68);
            rest *= 1.0f / rest.length();
            dir *= 1.0f / next->unkF4;
            q = rotationBetween(rest, dir);
        } else {
            q = DAT_008edca0;
        }
        const MtVector4 pos = node->mMat.v[3];
        quatToMatrix(q, node->mMat);
        node->mMat = product(unk68, node->mMat);
        node->mMat.v[3] = pos;
    }
    if (mNodeNum >= 2) {
        cChainNode* last = mpChainNodes[mNodeNum - 1];
        if (last->mRotMode == 0) {
            last->mMat.v[0] = mpChainNodes[mNodeNum - 2]->mMat.v[0];
            last->mMat.v[1] = mpChainNodes[mNodeNum - 2]->mMat.v[1];
            last->mMat.v[2] = mpChainNodes[mNodeNum - 2]->mMat.v[2];
        }
    }
}
#endif

// NON_MATCHING: ours inlines FUN_002165cc and FUN_00216238, which the original calls (0x210068). Where they are
// called, mR is loaded after the centre's z is stored, not before it.
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_00210068(u32 no) {
    MtRayHit hit;
    MtSphere sphere;
    cChainNode* node = mpChainNodes[no];
    MtVector3 center(node->mMat.v[3]);
    sphere.set(center, node->mR);
    u32 num = mpChainOwner->mpModelColRes ? mpChainOwner->mpModelColRes->mColInfoNum : 0;
    for (u32 i = 0; i < num; i++) {
        const Unk00623d0c::Info* info = mpChainOwner->mpModelColRes->getInfo(i);
        switch (info->mType) {
            case 0:
                Unk001a0bcc::FUN_001b5a20(sphere, mpChainOwner->FUN_002165cc(*info), &hit, 0);
                break;
            case 1:
                Unk001a0bcc::FUN_001b67e0(mpChainOwner->FUN_0020d310(*info), sphere, 0, &hit);
                break;
            case 3:
                Unk001a0bcc::FUN_001ad978(mpChainOwner->FUN_00216238(*info), sphere, 0, &hit);
                break;
            default:
                hit.unk28 = false;
                break;
        }
        if (hit.unk28) {
            node->unk170 |= 2;
            MtVector3& push = hit.normal;
            push *= hit.unk20;
            if (node->mAttach == 0) {
                FUN_0020ed58(MtVector3(node->mMat.v[3]), node->unkB0, push);
                node->mMat.v[3] += MtVector4(push.x, push.y, push.z, 0.0f);
                FUN_0020f9f0(MtVector3(node->mMat.v[3]), node->unkB0, push);
            }
        }
    }
}
#endif

// NON_MATCHING: the original keeps the values in other float registers throughout and stores the inverse of m in
// another order; the size is the same (0x20ed58).
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_0020ed58(const MtVector3& from, MtVector3& pos, const MtVector3& normal) {
    MtVector3 back = from - pos;
    if (MtDot(normal, back) < 0.0f) {
        MtMatrix inv;
        MtMatrix m = DAT_008edb80;
        MtVector3 n = normal.getNormalized();
        MtVector3 t = MtCross(back, n).getNormalized();
        MtVector3 b = MtCross(t, n);
        m.v[0] = MtVector4(b.x, b.y, b.z, 0.0f);
        m.v[1] = MtVector4(n.x, n.y, n.z, 0.0f);
        m.v[2] = MtVector4(t.x, t.y, t.z, 0.0f);
        MtVector3 moved = pos - from;
        inv = inverseRigid(m);
        MtVector3 local = rotate(moved, inv);
        MtVector3 mirrored = rotate(MtVector3(local.x, -local.y, local.z), m);
        MtVector3 along = rotate(MtVector3(0.0f, local.y, 0.0f), m);
        pos = from + mirrored + normal + along * (1.0f - mReflectCoef * mpChainOwner->mReflectScaling);
    }
}
#endif

// NON_MATCHING: the original saves only r4 where ours saves r4, r5 and d8 (0x20f09c), loads the two positions in
// another order and uses other float registers; ours is one word shorter.
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_0020f088() {
    for (u32 i = 1; i < mNodeNum; i++) {
        cChainNode* parent = mpChainNodes[i - 1];
        cChainNode* node = mpChainNodes[i];
        MtVector3 d = MtVector3(parent->mMat.v[3]) - MtVector3(node->mMat.v[3]);
        f32 lenSq = parent->mLen * parent->mLen;
        d *= lenSq / (d.lengthSq() + lenSq) - 0.5f;
        d *= parent->mElasticCoef;
        MtVector4 move(d.x, d.y, d.z, 0.0f);
        MtVector4 toParent = move;
        MtVector4 toNode = move;
        if (parent->mAttach != 0) {
            if (node->mAttach == 0) {
                node->mMat.v[3] -= toParent;
                node->mMat.v[3] -= toNode;
            }
        } else if (node->mAttach != 0) {
            parent->mMat.v[3] += toParent;
            parent->mMat.v[3] += toNode;
        } else if (mAttr & 0x1000) {
            node->mMat.v[3] -= toParent;
            node->mMat.v[3] -= toNode;
        } else {
            f32 mass = parent->mMass + node->mMass;
            if (mass != 0.0f) {
                toParent = move * (node->mMass * 2.0f / mass);
                toNode = move * (parent->mMass * 2.0f / mass);
            }
            if (mAttr & 0x400) {
                parent->unkB0 -= MtVector3(toParent);
                node->mMat.v[3] -= move * 2.0f;
                node->unkB0 -= MtVector3(toParent);
            } else {
                parent->mMat.v[3] += toParent;
                node->mMat.v[3] -= toNode;
            }
        }
    }
}
#endif

// NON_MATCHING: ours has the three shape functions in place, as this is their only caller here; where they are called,
// only registers and the order of two loads differ (0x2114e4).
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_002114e4(u32 no) {
    if (no == mNodeNum - 1) {
        return;
    }
    MtRayHit hit;
    cChainNode* node = mpChainNodes[no];
    cChainNode* next = mpChainNodes[no + 1];
    MtCapsule capsule(MtVector3(node->mMat.v[3]), MtVector3(next->mMat.v[3]), node->mR);
    f32 rr = node->mR * node->mR;
    u32 num = mpChainOwner->mpModelColRes ? mpChainOwner->mpModelColRes->mColInfoNum : 0;
    for (u32 i = 0; i < num; i++) {
        const Unk00623d0c::Info* info = mpChainOwner->mpModelColRes->getInfo(i);
        switch (info->mType) {
            case 0:
                Unk001a0bcc::FUN_001b67e0(capsule, mpChainOwner->FUN_002165cc(*info), &hit, 0);
                break;
            case 1:
                Unk001a0bcc::FUN_001b6e74(capsule, mpChainOwner->FUN_0020d310(*info), &hit, 0);
                break;
            case 3:
                Unk001a0bcc::FUN_001ae2d0(mpChainOwner->FUN_00216238(*info), capsule, 0, &hit);
                break;
            default:
                hit.unk28 = false;
                break;
        }
        if (hit.unk28) {
            node->unk170 |= 2;
            MtVector3& normal = hit.normal;
            normal *= hit.unk20;
            f32 a = (hit.pos - MtVector3(node->mMat.v[3])).lengthSq() - rr;
            f32 b = (hit.pos - MtVector3(next->mMat.v[3])).lengthSq() - rr;
            if (a < 0.0f) {
                a = 0.0f;
            }
            if (b < 0.0f) {
                b = 0.0f;
            }
            if (a == 0.0f && b == 0.0f) {
                continue;
            }
            if (a > 1.0f) {
                a = 1.0f;
            }
            if (b > 1.0f) {
                b = 1.0f;
            }
            if (node->mAttach == 0) {
                MtVector3 push = normal * (b / (a + b));
                FUN_0020ed58(MtVector3(node->mMat.v[3]), node->unkB0, push);
                node->mMat.v[3] += MtVector4(push.x, push.y, push.z, 0.0f);
                FUN_0020f9f0(MtVector3(node->mMat.v[3]), node->unkB0, push);
            }
            if (next->mAttach == 0) {
                MtVector3 push = normal * (a / (a + b));
                FUN_0020ed58(MtVector3(next->mMat.v[3]), next->unkB0, push);
                next->mMat.v[3] += MtVector4(push.x, push.y, push.z, 0.0f);
                FUN_0020f9f0(MtVector3(next->mMat.v[3]), next->unkB0, push);
            }
        }
    }
}
#endif

// NON_MATCHING: the original stores mColGroup through the node's address, as where a call was (0x2103d8), and sets
// r0 before r1 for the call of FUN_0013a618 (0x2103e0).
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::FUN_002102bc() {
    if (mAttr & 0x30) {
        if (unk180) {
            unk180 = false;
            mNode.vf5C();
            for (u32 i = 0; i < mNodeNum; i++) {
                cChainNode* node = mpChainNodes[i];
                switch (node->mShapeObject) {
                    case 2:
                        if (i != mNodeNum - 1) {
                            mNode.FUN_00139ffc(&node->unk118, -1, -1, 0, 0, 0);
                        }
                        break;
                    case 1:
                        mNode.FUN_00139ffc(&node->unk150, -1, -1, 0, 0, 0);
                        break;
                    default:
                        mNode.FUN_00139ffc(0, -1, -1, 0, 0, 0);
                        break;
                }
            }
        }
        mNode.setUnk60(mColAttribute);
        mNode.unk5C = mColGroup;
        mNode.FUN_0013a618(this);
        for (u32 i = 0; i < mNodeNum; i++) {
            cChainNode* node = mpChainNodes[i];
            switch (node->mShapeObject) {
                case 2:
                    if (i != mNodeNum - 1) {
                        cChainNode* next = mpChainNodes[i + 1];
                        node->unk108 = DAT_008edab0;
                        next->unk108 = DAT_008edab0;
                        node->unk118.mCapsule.p0 = node->mMat.v[3];
                        node->unk118.mCapsule.p1 = next->mMat.v[3];
                        node->unk118.mCapsule.r = node->mR;
                    }
                    break;
                case 1:
                    node->unk108 = DAT_008edab0;
                    node->unk150.mSphere.pos.x = node->mMat.v[3].x;
                    node->unk150.mSphere.pos.y = node->mMat.v[3].y;
                    node->unk150.mSphere.pos.z = node->mMat.v[3].z;
                    node->unk150.mSphere.r = node->mR;
                    break;
            }
        }
        mpChainOwner->vf90(this);
    }
}
#endif

// NON_MATCHING: the original gives the two unions of the sine and cosine lookups one stack slot, ours two, and
// it loads joint->mOffset without first taking its address (0x213df0).
#ifdef NON_MATCHING
void uCnsTinyChain::cChainGroup::vf30() {
    uModel* model = mpChainOwner->vf68();
    if (model && unk18) {
        unkE8 = 0.0f;
        for (u32 i = 0; i < mNodeNum; i++) {
            cChainNode* node = mpChainNodes[i];
            uModel::Joint* joint = model->getJoint(node->mJointNo);
            if (joint) {
                node->mMat = joint->unk08;
                mpChainNodes[i]->unkB0 = MtVector3(joint->unk08.v[3]);
                if (i != 0) {
                    mpChainNodes[i - 1]->FUN_0020cee4(joint->mTrans.length());
                    unkE8 += mpChainNodes[i - 1]->mLen;
                }
                if (i < mNodeNum - 1) {
                    uModel::Joint* next = model->getJoint(mpChainNodes[i + 1]->mJointNo);
                    mpChainNodes[i]->unkE0 = next->mOffset.getNormalized();
                }
            }
        }
    }
}
#endif

uCnsTinyChain::cChainGroup::cChainGroup(uCnsTinyChain* owner, u32 no)
    : cGroup(owner), mAttr(0), mColAttribute(-1), mColGroup(1), mColType(1), mGravity(0.0f, -980.0f, 0.0f),
      mDamping(0.02f), mTransForceCoef(1.0f), mSpringCoef(0.015f), mWindCoef(1.0f), mLimitForce(100.0f),
      mFrictionCoef(0.0f), mReflectCoef(0.1f), mpChainOwner(owner), mpChainNodes(0), mNode(0, -1, -1, 0) {
    unk180 = true;
}

uCnsTinyChain::cGroup* uCnsTinyChain::vf80(u32 no) {
    return new cChainGroup(this, no);
}

cResource* uCnsTinyChain::vf64() {
    return mpCnsTinyChainRes;
}

// NON_MATCHING: the original keeps the two addresses that isA reads in r3 and r2, ours in r2 and r3; 8 words off.
#ifdef NON_MATCHING
void uCnsTinyChain::vf60(cResource* res) {
    if (res && isA<rCnsTinyChain>(res)) {
        FUN_00215a68(static_cast<rCnsTinyChain*>(res));
    } else {
        FUN_00215a68(0);
    }
}
#endif

void uCnsTinyChain::vf84() {
    mpChainGroups = reinterpret_cast<cChainGroup**>(mpGroups);
}

void uCnsTinyChain::vf10(MtPropertyList* list) {
    uCnsGroup::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mAttr", &mAttr));
    list->FUN_002234b8(MtProperty(this, "Global Setting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGravityScaling", &mGravityScaling));
    list->FUN_002234b8(MtProperty(this, "mGlobalDamping", &mGlobalDamping));
    list->FUN_002234b8(MtProperty(this, "mGlobalTransForceCoef", &mGlobalTransForceCoef));
    list->FUN_002234b8(MtProperty(this, "mSpringScaling", &mSpringScaling));
    list->FUN_002234b8(MtProperty(this, "mWindScaling", &mWindScaling));
    list->FUN_002234b8(MtProperty(this, "mReflectScaling", &mReflectScaling));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Solver Setting", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mStabilizeNum", &mStabilizeNum));
    list->FUN_002234b8(MtProperty(this, "mStepTime", &mStepTime));
    list->FUN_002234b8(MtProperty(this, "mSolveStrNum", &mSolveStrNum));
    list->FUN_002234b8(MtProperty(this, "mSolveAngNum", &mSolveAngNum));
    list->FUN_002234b8(MtProperty(this, "mSolveSelColNum", &mSolveSelColNum));
    list->FUN_002234b8(MtProperty(this, "mSolveChnColNum", &mSolveChnColNum));
    list->FUN_002234b8(MtProperty(this, "mSolveMdlColNum", &mSolveMdlColNum));
    list->FUN_002234b8(MtProperty(this, "mSolveScrColNum", &mSolveScrColNum));
    list->FUN_002234b8(MtProperty(this, "Reset", static_cast<MtProperty::Func>(&uCnsTinyChain::vf7C),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Model Collision", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpModelCol", reinterpret_cast<MtObject**>(&mpModelCol), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mpModelColRes", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsTinyChain::FUN_0021596c),
                                  reinterpret_cast<MtProperty::SetResource>(&uCnsTinyChain::FUN_002159dc)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Scroll Trans", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpParent", &mpParent, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParentMat", &mParentMat));
    list->FUN_002234b8(MtProperty(this, "mBlendParent", &mBlendParent));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

Unk00623d0c* uCnsTinyChain::FUN_0021596c() {
    return mpModelColRes;
}

// NON_MATCHING: the original moves its two arguments to their registers in the other order and lowers the stack
// pointer later; 5 words off.
#ifdef NON_MATCHING
void uCnsTinyChain::vf90(cChainGroup* group) {
    u32 type = group->mColType;
    sCollision::Node* node = &group->mNode;
    sCollision::getInstance()->FUN_0017d70c(node, type);
    sCollision::getInstance()->FUN_0015c184(node, group->mColType, this,
                                            static_cast<sCollision::NodeFunc>(&uCnsTinyChain::FUN_00215e0c), 0, 3);
}
#endif

void uCnsTinyChain::FUN_002159dc(Unk00623d0c* res) {
    releaseResource(mpModelColRes);
    mpModelColRes = res;
    if (res) {
        res->FUN_00697924();
    }
}

uModel::Joint* uCnsTinyChain::vf4C(u32 no) {
    if (unk1F0[no] == 0xff) {
        return 0;
    }
    return &vf68()->jointAt(unk1F0[no]);
}

void uCnsTinyChain::FUN_00215a68(rCnsTinyChain* res) {
    if (mpCnsTinyChainRes != res) {
        releaseResource(mpCnsTinyChainRes);
        mpCnsTinyChainRes = res;
        if (res) {
            res->FUN_00697924();
            uConstraint::vf60(res);
            u32 no = 0;
            mAttr = res->unk70.mAttr;
            mStepTime = res->unk70.mStepTime;
            mGravityScaling = res->unk70.mGravityScaling;
            mGlobalDamping = res->unk70.mGlobalDamping;
            mSpringScaling = res->unk70.mSpringScaling;
            mWindScaling = res->unk70.mWindScaling;
            mSolveStrNum = res->unk70.mSolveStrNum;
            mSolveAngNum = res->unk70.mSolveAngNum;
            mSolveMdlColNum = res->unk70.mSolveMdlColNum;
            mSolveScrColNum = res->unk70.mSolveScrColNum;
            mSolveSelColNum = res->unk70.mSolveSelColNum;
            mSolveChnColNum = res->unk70.mSolveChnColNum;
            FUN_006a9e20(res->unk70.mGroupNum);
            for (u32 i = 0; i < mGroupNum; i++) {
                cChainGroup* group = mpChainGroups[i];
                const rCnsTinyChain::Unk98& info = res->unk98[i];
                group->FUN_006aa344(info.mNodeNum);
                group->mAttr = info.mAttr;
                group->mColAttribute = info.mColAttribute;
                group->mColGroup = info.mColGroup;
                group->mColType = info.mColType;
                group->mGravity = info.mGravity;
                group->mDamping = info.mDamping;
                group->mTransForceCoef = info.mTransForceCoef;
                group->mSpringCoef = info.mSpringCoef;
                group->mWindCoef = info.mWindCoef;
                group->mLimitForce = info.mLimitForce;
                group->mFrictionCoef = info.mFrictionCoef;
                group->mReflectCoef = info.mReflectCoef;
                for (u32 j = 0; j < info.mNodeNum; j++) {
                    cChainNode* node = group->mpChainNodes[j];
                    const rCnsTinyChain::Unk9C& data = res->unk9C[no++];
                    node->mJointNo = data.mJointNo;
                    node->mAttr = data.mAttr;
                    node->mAttach = data.mAttach;
                    node->mRotMode = data.mRotMode;
                    node->mAngleMode = data.mAngleMode;
                    node->mRefJntNo = data.mRefJntNo;
                    node->mShapeObject = data.mShapeObject;
                    node->mShapeScroll = data.mShapeScroll;
                    node->mR = data.mR;
                    node->mAngleAxis = data.mAngleAxis;
                    node->mAngleLimit = data.mAngleLimit;
                    node->mMass = data.mMass;
                    node->mElasticCoef = data.mElasticCoef;
                }
            }
        }
    }
}

u32 uCnsTinyChain::vf48() {
    return unk1EC;
}

// NON_MATCHING: the original returns before it saves any register and then keeps hit and no in r4 and r5; ours needs
// no saved register. 48 words off.
#ifdef NON_MATCHING
void uCnsTinyChain::FUN_00215e0c(u32 other, nCollision::cCollisionNodeObject* object, nCollision::cCollisionNode* node,
                                 const MtRayHit* hit, u32 unk1, u32 unk2, u32 no, u32 unk3, u32 unk4) {
    if (other) {
        return;
    }
    cChainGroup* group = static_cast<cChainGroup*>(object->unk7C);
    if (no < group->mNodeNum) {
        MtVector3 push = hit->normal * hit->unk20;
        cChainNode* joint = group->mpChainNodes[no];
        switch (joint->mShapeObject) {
            case 2:
                group->mpChainNodes[no + 1]->unk108 -= push;
            case 1:
                joint->unk108 -= push;
                break;
        }
    }
}
#endif

void uCnsTinyChain::vf2C(cDraw* context) {
}

void uCnsTinyChain::vf20() {
    uCnsGroup::vf20();
    if (mpModelCol && !(mpModelCol->mBeFlag == 2 || mpModelCol->mBeFlag == 1)) {
        mpModelCol = 0;
    }
}

// NON_MATCHING: the original branches around the store for the first joint's parent (0x216028) and around the
// loop over the shapes (0x2160b8), where ours uses conditional instructions, and it reads unk06 without masking
// it to its 12 bits.
#ifdef NON_MATCHING
void uCnsTinyChain::vf7C() {
    uModel* model = vf68();
    if (model) {
        model->unkC89 = true;
        for (u32 i = 0; i < mGroupNum; i++) {
            cChainGroup* group = mpChainGroups[i];
            bool fixed = false;
            for (s32 j = group->mNodeNum - 1; j >= 0; j--) {
                cChainNode* node = group->mpChainNodes[j];
                if (fixed) {
                    node->unkF8 = 1;
                } else if (node->mAttach == 1) {
                    fixed = true;
                    node->unkF8 = 1;
                }
            }
        }
        u8 used[256];
        memset(used, 0, sizeof(used));
        for (u32 i = 0; i < mGroupNum; i++) {
            cChainGroup* group = mpChainGroups[i];
            if (group->mNodeNum) {
                uModel::Joint* joint = model->getJoint(group->mpChainNodes[0]->mJointNo);
                if (joint && joint->FUN_00719d9c() != 255) {
                    used[joint->FUN_00719d9c()] = 1;
                }
                for (u32 j = 0; j < group->mNodeNum; j++) {
                    cChainNode* node = group->mpChainNodes[j];
                    if (node->mAttach == 3 && model->getJoint(node->mJointNo)) {
                        used[model->getJointIndex(node->mRefJntNo)] = 1;
                    }
                }
            }
        }
        if (mpModelColRes) {
            u32 num = mpModelColRes->mColInfoNum;
            for (u32 i = 0; i < num; i++) {
                if (mpModelColRes->getInfo(i)->mType == 1) {
                    used[model->getJointIndex(mpModelColRes->getInfo(i)->unk06)] = 1;
                }
                used[model->getJointIndex(mpModelColRes->getInfo(i)->mJointNo)] = 1;
            }
        }
        unk1EC = 0;
        for (u32 i = 0; i < 256; i++) {
            if (used[i]) {
                unk1EC++;
            }
        }
        if (unk1F0) {
            DTI.FUN_008048e0()->memFree(unk1F0);
        }
        if (unk1EC) {
            unk1F0 = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(unk1EC, 16));
            u32 num = 0;
            for (u32 i = 0; i < 256; i++) {
                if (used[i]) {
                    unk1F0[num++] = i;
                }
            }
        } else {
            unk1F0 = 0;
        }
    }
}
#endif

void uCnsTinyChain::vf54(uModel::Joint* joint, uModel* model) {
}

// NON_MATCHING: the original loads the seven numbers of the shape before it stores any, and adds the terms of the
// two transforms in other pairs (0x20d344).
#ifdef NON_MATCHING
MtCapsule uCnsTinyChain::FUN_0020d310(const Unk00623d0c::Info& info) {
    uModel::Joint* joint = mpModelCol->getJoint(info.mJointNo);
    uModel::Joint* other = mpModelCol->getJoint(info.unk06);
    MtCapsule capsule;
    capsule.p0 = info.unk10;
    capsule.p1 = info.unk20;
    capsule.r = info.unk2C;
    if (joint) {
        capsule.p0 = transform(joint->unk08, capsule.p0);
    }
    if (other) {
        capsule.p1 = transform(other->unk08, capsule.p1);
    }
    return capsule;
}
#endif

// NON_MATCHING: the original has the whole matrix product inline (0x216238); ours calls rowTimes.
#ifdef NON_MATCHING
MtOBB uCnsTinyChain::FUN_00216238(const Unk00623d0c::Info& info) {
    uModel::Joint* joint = mpModelCol->getJoint(info.mJointNo);
    MtMatrix coord;
    rotationXYZ(info.unk30.x, info.unk30.y, info.unk30.z, coord);
    coord.v[3] = MtVector4(info.unk10.x, info.unk10.y, info.unk10.z, 0.0f);
    if (joint) {
        coord = product(coord, joint->unk08);
    }
    MtOBB box;
    box.extent = info.unk20;
    box.coord = coord;
    return box;
}
#endif

// NON_MATCHING: the loads and the sums of the transform are ordered differently (0x2165cc).
#ifdef NON_MATCHING
MtSphere uCnsTinyChain::FUN_002165cc(const Unk00623d0c::Info& info) {
    uModel::Joint* joint = mpModelCol->getJoint(info.mJointNo);
    f32 x = info.unk10.x, y = info.unk10.y, z = info.unk10.z;
    if (joint) {
        const MtMatrix& m = joint->unk08;
        f32 px = m.v[3].x + m.v[0].x * x + (m.v[1].x * y + m.v[2].x * z);
        f32 py = m.v[3].y + m.v[0].y * x + (m.v[1].y * y + m.v[2].y * z);
        f32 pz = m.v[3].z + m.v[0].z * x + (m.v[1].z * y + m.v[2].z * z);
        x = px;
        y = py;
        z = pz;
    }
    MtSphere sphere;
    sphere.pos.x = x;
    sphere.pos.y = y;
    sphere.pos.z = z;
    sphere.r = info.unk2C;
    return sphere;
}
#endif

uCnsTinyChain::uCnsTinyChain()
    : mAttr(0), mStepTime(0.016666f), mGravityScaling(1.0f), mGlobalTransForceCoef(1.0f), mGlobalDamping(0.0f),
      mSpringScaling(1.0f), mWindScaling(1.0f), mReflectScaling(1.0f), mSolveStrNum(1), mSolveAngNum(1),
      mSolveMdlColNum(1), mSolveSelColNum(1), mSolveScrColNum(1), mSolveChnColNum(1), mpCnsTinyChainRes(0),
      mpChainGroups(0), mStabilizeNum(0), mpModelColRes(0), mpModelCol(0), mpParent(0), mParentMat(DAT_008edb80),
      mBlendParent(1.0f), unk140(1.0f), unk144(1.0f), unk150(0.0f) {
    unk1C4 = 0;
    unk1C8 = 0.0f;
    unk1EC = 0;
    unk1F0 = 0;
    memset(unk1B0, 0, sizeof(unk1B0));
    memset(unk160, 0, sizeof(unk160));
    unk13C = 0.0f;
}

uCnsTinyChain::~uCnsTinyChain() {
    vf5C();
    releaseResource(mpCnsTinyChainRes);
    releaseResource(mpModelColRes);
    if (unk1F0) {
        DTI.FUN_008048e0()->memFree(unk1F0);
    }
}
