#include "game/uCnsWaistControl.h"
#include "engine/MtPropertyList.h"
#include "game/Unk005f205c.h"
#include <algorithm>
#include <functional>

// The path of this file in the original's build, which its assertions pass.
extern const char DAT_008135e0[];

namespace mercs {

// The vector turned into the matrix's axes. The name is ours.
inline MtVector3 rotate(const MtVector3& v, const MtMatrix& m) {
    return MtVector3(m.v[0].x * v.x + m.v[1].x * v.y + m.v[2].x * v.z, m.v[0].y * v.x + m.v[1].y * v.y + m.v[2].y * v.z,
                     m.v[0].z * v.x + m.v[1].z * v.y + m.v[2].z * v.z);
}

// Calls f on each constraint of the array. The name is ours.
template <class F> F forEachConstraint(MtArray& array, F f) {
    uCnsBase** begin = reinterpret_cast<uCnsBase**>(array.mpArray);
    return std::for_each(begin, begin + array.mLength, f);
}

// Calls a function of two numbers on each constraint. The name is ours.
struct Unk005117d4 {
    Unk005117d4(void (uConstraint::*fn)(f32, f32), f32 a, f32 b) : unk00(fn), unk08(a), unk0C(b) {
    }
    void operator()(uConstraint* cns) const {
        (cns->*unk00)(unk08, unk0C);
    }

    void (uConstraint::*unk00)(f32, f32);
    f32 unk08;
    f32 unk0C;
};

uCnsWaistControl::MyDTI uCnsWaistControl::DTI("uCnsWaistControl", dtiOf<uConstraint>(), sizeof(uCnsWaistControl), 0, 0,
                                              0, 1);
uCnsBase::MyDTI uCnsBase::DTI("uCnsBase", dtiOf<uConstraint>(), sizeof(uCnsBase), 0, 3, 0, 1);
uCnsRotateBase::MyDTI uCnsRotateBase::DTI("uCnsRotateBase", dtiOf<uCnsBase>(), sizeof(uCnsRotateBase), 0, 1, 0, 1);
uCnsRotate::MyDTI uCnsRotate::DTI("uCnsRotate", dtiOf<uCnsRotateBase>(), sizeof(uCnsRotate), 0, 0, 0, 1);
uCnsRotateY::MyDTI uCnsRotateY::DTI("uCnsRotateY", dtiOf<uCnsRotateBase>(), sizeof(uCnsRotateY), 0, 0, 0, 1);
uCnsRotateZ::MyDTI uCnsRotateZ::DTI("uCnsRotateZ", dtiOf<uCnsRotateBase>(), sizeof(uCnsRotateZ), 0, 0, 0, 1);
uCnsOffset::MyDTI uCnsOffset::DTI("uCnsOffset", dtiOf<uCnsBase>(), sizeof(uCnsOffset), 0, 0, 0, 1);

// The array's last flag is stored at another point.
#ifdef NON_MATCHING
uCnsWaistControl::uCnsWaistControl() : mRotateX(0.0f), unk80(false) {
}
#endif

uCnsWaistControl::~uCnsWaistControl() {
}

// The constructor inside it is not matching yet.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(uCnsWaistControl)
#endif

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsWaistControl::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    MtProperty* prop = list->FUN_006c34a8("mBlend");
    if (prop) {
        list->FUN_00223160(MtProperty(this, prop->mName, static_cast<MtProperty::Type>(prop->mType & 0xff),
                                      &uCnsWaistControl::FUN_00700464, &uCnsWaistControl::FUN_00510fdc),
                           prop);
        list->FUN_002232e4(prop);
    }
    prop = list->FUN_006c34a8("mBlendSpeed");
    if (prop) {
        list->FUN_00223160(MtProperty(this, prop->mName, static_cast<MtProperty::Type>(prop->mType & 0xff),
                                      &uCnsWaistControl::FUN_0070046c, &uCnsWaistControl::FUN_005113b4),
                           prop);
        list->FUN_002232e4(prop);
    }
    list->FUN_002234b8(MtProperty(this, "uCnsWaistControl", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mRotateX", &mRotateX));
    list->FUN_002234b8(MtProperty(this, "mResource", "resource", reinterpret_cast<cResource**>(&mResource.mp), 0, 0));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mConstraints", mConstraints));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsWaistControl::vf18() {
    uConstraint::vf18();
    forEachConstraint(mConstraints, std::mem_fun(&uCnsBase::vf18));
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::vf20() {
    if (unk80) {
        uConstraint::vf20();
        forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::FUN_0055cbd0), mRotateX));
        forEachConstraint(mConstraints, std::mem_fun(&uCnsBase::vf20));
        if (mBlendWeight <= 0.0f && mBlend <= 0.0f) {
            vf5C();
        }
    }
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::vf2C(cDraw* context) {
    forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::vf2C), context));
}
#endif

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsWaistControl::vf3C() {
    uConstraint::vf3C();
    forEachConstraint(mConstraints, std::mem_fun(&uCnsBase::vf3C));
}
#endif

void uCnsWaistControl::vf54(uModel::Joint* joint, uModel* model) {
}

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsWaistControl::vf58() {
    forEachConstraint(mConstraints, std::mem_fun(&uCnsBase::vf58));
    unk80 = true;
}
#endif

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsWaistControl::vf5C() {
    forEachConstraint(mConstraints, std::mem_fun(&uCnsBase::vf5C));
    unk80 = false;
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::vf6C(uModel* model) {
    uConstraint::vf6C(model);
    forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::vf6C), model));
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::FUN_005117d4(f32 blend, f32 speed) {
    mBlend = blend;
    mBlendSpeed = speed;
    forEachConstraint(mConstraints, Unk005117d4(&uConstraint::FUN_001d5c9c, blend, speed));
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::FUN_00510fdc(f32 blend) {
    mBlend = blend;
    forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::FUN_0055ca80), blend));
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::FUN_005113b4(f32 speed) {
    mBlendSpeed = speed;
    forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::FUN_0055cbd8), speed));
}
#endif

// The original passes the bound function through more copies.
#ifdef NON_MATCHING
void uCnsWaistControl::FUN_00511424(f32 weight) {
    mBlendWeight = weight;
    forEachConstraint(mConstraints, std::bind2nd(std::mem_fun(&uCnsBase::FUN_0055cbe0), weight));
}
#endif

cResource* uCnsWaistControl::vf64() {
    return mResource.mp;
}

// Not matching yet.
#ifdef NON_MATCHING
void uCnsWaistControl::FUN_00510db8(rCnsWaistControl* res) {
    vf5C();
    if (mResource.mp != res) {
        if (res) {
            res->FUN_00697924();
        }
        cResource* old = mResource.mp;
        mResource.mp = res;
        if (old) {
            old->FUN_00697960();
        }
    }
    if (mConstraints.mAutoDelete) {
        for (u32 i = 0; i < mConstraints.mLength; i++) {
            delete mConstraints.mpArray[i];
        }
        memset(mConstraints.mpArray, 0, mConstraints.mLength * sizeof(MtObject*));
    }
    mConstraints.mLength = 0;
    if (mResource) {
        const rCnsWaistControl* data = mResource.mp;
        for (const Unk0055ca64* p = data->unk68; p != data->unk68 + data->unk6C; ++p) {
            uCnsBase* cns = static_cast<uCnsBase*>(FUN_00478c4c(p->unk00)->newInstance());
            cns->vf7C(*p);
            mConstraints.push(cns);
        }
    }
    vf6C(vf68());
    FUN_005117d4(mBlend, mBlendSpeed);
    vf58();
}
#endif

// Another register holds the array.
#ifdef NON_MATCHING
uCnsBase* uCnsWaistControl::FUN_0051104c(s32 jointNo) {
    for (u32 i = 0; i < mConstraints.mLength; i++) {
        uCnsBase* cns = static_cast<uCnsBase*>(mConstraints.mpArray[i]);
        if (cns->mJointNo == jointNo) {
            return cns;
        }
    }
    return 0;
}
#endif

// Another register holds one side of the comparison.
#ifdef NON_MATCHING
f32 uCnsWaistControl::FUN_00511984(s32 jointNo) {
    for (u32 i = 0; i < mConstraints.mLength; i++) {
        uCnsRotate* cns = static_cast<uCnsRotate*>(mConstraints.mpArray[i]);
        if (cns->mJointNo == jointNo && cns->getDTI()->mID == uCnsRotate::DTI.mID) {
            f32 rotate = cns->mParentRotateX;
            return (rotate < 0.0f ? cns->unk74 : cns->unk70) * rotate * cns->mBlendWeight;
        }
    }
    return 0.0f;
}
#endif

f32 uCnsWaistControl::FUN_00700464() const {
    return mBlend;
}

f32 uCnsWaistControl::FUN_0070046c() const {
    return mBlendSpeed;
}

MtObject* uCnsBase::MyDTI::newInstance() const {
    return 0;
}

MtObject* uCnsRotateBase::MyDTI::newInstance() const {
    return 0;
}

MT_NEW_INSTANCE(uCnsRotate)
MT_NEW_INSTANCE(uCnsRotateY)
MT_NEW_INSTANCE(uCnsRotateZ)
MT_NEW_INSTANCE(uCnsOffset)

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsOffset::vf10(MtPropertyList* list) {
    uCnsBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "uCnsOffset", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "+Rotate", &unk70));
    list->FUN_002234b8(MtProperty(this, "-Rotate", &unk74));
    list->FUN_002234b8(MtProperty(this, "+Offset", &unk78));
    list->FUN_002234b8(MtProperty(this, "-Offset", &unk88));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void uCnsOffset::vf3C() {
    uConstraint::vf3C();
}

void uCnsOffset::vf20() {
    unk60 = vf68()->mDeltaTime;
    uConstraint::vf20();
}

void uCnsOffset::vf18() {
    uConstraint::vf18();
}

// The order in which the matrix is loaded differs.
#ifdef NON_MATCHING
void uCnsOffset::vf54(uModel::Joint* joint, uModel* model) {
    if (!mEnable || mBlendWeight <= 0.0f) {
        return;
    }
    if (!joint) {
        FUN_005f205c(DAT_008135e0, 1064, "pJoint != nullptr");
    }
    if (!model) {
        FUN_005f205c(DAT_008135e0, 1065, "pModel != nullptr");
    }
    const MtMatrix& m = model->unkB0;
    MtVector3 offset;
    if (mParentRotateX >= 0.0f) {
        offset = unk78 * unk70;
    } else {
        offset = unk88 * unk74;
    }
    offset *= mParentRotateX;
    MtVector3 move = rotate(offset, m);
    if (mBlendWeight < 1.0f) {
        move *= mBlendWeight;
    }
    joint->unk08.v[3].x += move.x;
    joint->unk08.v[3].y += move.y;
    joint->unk08.v[3].z += move.z;
    joint->unk08.v[3].w += move.pad;
}
#endif

void uCnsOffset::vf5C() {
    FUN_001d4bb4();
}

void uCnsOffset::vf58() {
    u32 no = mJointNo;
    FUN_001d442c(vf68(), no);
}

void uCnsOffset::vf7C(const Unk0055ca64& param) {
    mJointNo = param.unk04;
    unk70 = param.unk08;
    unk74 = param.unk0C;
    unk78 = param.unk10;
    unk88 = param.unk1C;
}

// The file's constants begin with a word whose source is not known, so the offsets into them differ.
#ifdef NON_MATCHING
void uCnsRotateBase::vf10(MtPropertyList* list) {
    uCnsBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "uCnsRotateBase", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "+Rotate", &unk70));
    list->FUN_002234b8(MtProperty(this, "-Rotate", &unk74));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void uCnsRotateBase::vf3C() {
    uConstraint::vf3C();
    vf5C();
}

void uCnsRotateBase::vf20() {
    unk60 = vf68()->mDeltaTime;
    uConstraint::vf20();
}

void uCnsRotateBase::vf18() {
    uConstraint::vf18();
}

void uCnsRotateBase::vf5C() {
    FUN_001d4bb4();
}

void uCnsRotateBase::vf58() {
    u32 no = mJointNo;
    FUN_001d442c(vf68(), no);
}

void uCnsRotateBase::vf7C(const Unk0055ca64& param) {
    mJointNo = param.unk04;
    unk70 = param.unk08;
    unk74 = param.unk0C;
}

// The original keeps this function's strings with it; here they go with the file's constants.
#ifdef NON_MATCHING
void uCnsBase::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "uCnsBase", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mJointNo", &mJointNo));
    list->FUN_002234b8(MtProperty(this, "mParentRotateX", &mParentRotateX, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void uCnsBase::FUN_0055ca80(f32 blend) {
    mBlend = blend;
}

void uCnsBase::FUN_0055cbd0(f32 rotate) {
    mParentRotateX = rotate;
}

void uCnsBase::FUN_0055cbd8(f32 speed) {
    mBlendSpeed = speed;
}

void uCnsBase::FUN_0055cbe0(f32 weight) {
    mBlendWeight = weight;
}

void uCnsBase::vf2C(cDraw* context) {
}

} // namespace mercs
