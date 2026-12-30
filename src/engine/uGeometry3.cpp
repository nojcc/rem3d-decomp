#include "engine/uGeometry3.h"

#include "engine/MtPropertyList.h"
#include "engine/cGeometryExpansion.h"
#include "engine/cGeometryJoint.h"
#include "engine/rGeometry3.h"

MT_NEW_INSTANCE(uGeometry3)

uGeometry3::MyDTI uGeometry3::DTI("uGeometry3", dtiOf<cUnit>(), sizeof(uGeometry3));

void uGeometry3::FUN_00139870(cUnit* model) {
    mGeometryGroup.FUN_00139878(model);
}

#ifdef NON_MATCHING
// 00188be0. Our compiler puts FUN_001891e8 in place here; the original calls it.
void uGeometry3::FUN_00188be0(u32 id) {
    if (id == mUseGroupID || !mpRGeometry) {
        return;
    }
    bool found = mpRGeometry->FUN_0014ae98(id) != 0;
    if (found) {
        mUseGroupID = id;
        if (mFlgUseGroupID) {
            FUN_001891e8();
        }
    }
}
#endif

void uGeometry3::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "AttachModel", MtProperty::TYPE_CLASS, &uGeometry3::FUN_006b6ba4,
                                  &uGeometry3::FUN_00139870, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpRGeometry", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGeometry3::FUN_00188ff4),
                                  reinterpret_cast<MtProperty::SetResource>(&uGeometry3::FUN_00188ffc)));
    list->FUN_002234b8(MtProperty(this, "mGeometryGroup", mGeometryGroup));
    list->FUN_002234b8(MtProperty(this, "mpColliderNode", reinterpret_cast<MtObject**>(&mpColliderNode)));
    list->FUN_002234b8(MtProperty(this, "mFlgUseGroupID", &mFlgUseGroupID));
    list->FUN_002234b8(MtProperty(this, "mUserPtrUseMode", &mUserPtrUseMode));
    list->FUN_002234b8(
        MtProperty(this, "mUseGroupID", MtProperty::TYPE_U32, &uGeometry3::FUN_006bc964, &uGeometry3::FUN_00188be0));
    list->FUN_002234b8(
        MtProperty(this, "mUseGroupIndex", MtProperty::TYPE_U32, &uGeometry3::FUN_006bc96c, &uGeometry3::FUN_00189048));
    list->FUN_002234b8(MtProperty(this, "RestoreGeometry", static_cast<MtProperty::Func>(&uGeometry3::FUN_001891e8),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}

rGeometry3* uGeometry3::FUN_00188ff4() {
    return mpRGeometry;
}

#ifdef NON_MATCHING
// 00188ffc. Our compiler puts FUN_001891e8 in place here; the original calls it.
void uGeometry3::FUN_00188ffc(rGeometry3* resource) {
    if (mpRGeometry != resource) {
        setResource(mpRGeometry, resource);
        FUN_001891e8();
    }
}
#endif

#ifdef NON_MATCHING
// 00189048. Our compiler puts FUN_001891e8 in place here; the original calls it.
void uGeometry3::FUN_00189048(u32 index) {
    if (index == mUseGroupIndex || !mpRGeometry) {
        return;
    }
    bool found = mpRGeometry->FUN_0014af38(index) != 0;
    if (found) {
        mUseGroupIndex = index;
        if (!mFlgUseGroupID) {
            FUN_001891e8();
        }
    }
}
#endif

#ifdef NON_MATCHING
// 001890a0. Our compiler puts FUN_001890c0 in place here; the original calls it.
void uGeometry3::vf20() {
    mGeometryGroup.vf20();
    FUN_001890c0(mpColliderNode);
}
#endif

void uGeometry3::FUN_001890c0(nCollision::cCollisionNodeObject* node) {
    if (!node) {
        return;
    }
    u32 num = mGeometryGroup.FUN_006b648c();
    for (u32 i = 0; i < num; i++) {
        nCollision::cGeometry* shape = mGeometryGroup.FUN_00131a04(i);
        if (shape) {
            MtGeometry* geometry = mGeometryGroup.FUN_006b6bb4(i);
            if (geometry && node->vf48(geometry, i, false) != 0xffffffff) {
                nCollision::cGeometryExpansion* dest =
                    static_cast<nCollision::cGeometryExpansion*>(node->FUN_00131a04(i));
                switch (mUserPtrUseMode) {
                    case 0:
                        dest->FUN_00138b00(shape);
                        break;
                    case 1:
                        break;
                    case 2:
                        dest->FUN_00138b00(mGeometryGroup.FUN_001399e0(i));
                        break;
                }
            }
        }
    }
    switch (mUserPtrUseMode) {
        case 0:
            node->FUN_0013a618(&mGeometryGroup);
            break;
        case 1:
            break;
        case 2:
            node->FUN_0013a618(mGeometryGroup.getFreeObject());
            break;
    }
}

void uGeometry3::FUN_001891e8() {
    if (!mpRGeometry) {
        return;
    }
    nCollision::cGeometryJointGroup* source =
        mFlgUseGroupID ? mpRGeometry->FUN_0014ae98(mUseGroupID) : mpRGeometry->FUN_0014af38(mUseGroupIndex);
    if (source) {
        cUnit* model = mGeometryGroup.FUN_006b6bac();
        mGeometryGroup.vf70(source, true, true, true);
        mGeometryGroup.FUN_00139878(model);
    }
}

void uGeometry3::vf2C(cDraw* context) {
}

void uGeometry3::vf28() {
}

#ifdef NON_MATCHING
// 00189284. The instructions are the original's, but the destructor of cGeometryJointGroup that it calls has that of
// cCollisionNode in place here.
uGeometry3::~uGeometry3() {
    releaseResource(mpRGeometry);
    if (mpColliderNode) {
        delete mpColliderNode;
        mpColliderNode = 0;
    }
}
#endif

cUnit* uGeometry3::FUN_006b6ba4() const {
    return mGeometryGroup.FUN_006b6bac();
}

u32 uGeometry3::FUN_006bc964() const {
    return mUseGroupID;
}

u32 uGeometry3::FUN_006bc96c() const {
    return mUseGroupIndex;
}
