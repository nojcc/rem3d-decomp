#include "engine/uGeometry2.h"
#include "engine/MtPropertyList.h"

uGeometry2::MyDTI uGeometry2::DTI("uGeometry2", dtiOf<uGeometry2Base>(), sizeof(uGeometry2));

void uGeometry2::FUN_00145034(MtObject* owner) {
    mOwnerSystem.FUN_0022f68c(owner);
    mGeometryArray.FUN_00144ed4(owner);
    if (mpRGeometry2) {
        mGeometryArray.FUN_00144f18();
    }
    mGeometryArray.vf20();
}

void uGeometry2::FUN_001883b4(u32 num) {
}

bool uGeometry2::FUN_001883b8(rGeometry2* resource) {
    changeGeometry(resource);
    return true;
}

void uGeometry2::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "OwnerInfo", mOwnerSystem, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "rGeometry2", "resource", reinterpret_cast<MtProperty::GetResource>(&uGeometry2::FUN_00188a04),
                   static_cast<MtProperty::SetResource>(&uGeometry2::FUN_00188a0c), MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Geometry", mGeometryArray, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Parent", reinterpret_cast<MtObject**>(&mpGeometryGroupUnit),
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "Serialize Property", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mGeometryArray", mGeometryArray));
    list->FUN_002234b8(MtProperty(this, "mOwnerSystem", mOwnerSystem));
    list->FUN_002234b8(MtProperty(this, "mpRGeometry2", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGeometry2::FUN_00188a04),
                                  static_cast<MtProperty::SetResource>(&uGeometry2::FUN_00188a0c)));
    list->FUN_002234b8(MtProperty(this, "mpGeometryGroupUnit", reinterpret_cast<MtObject**>(&mpGeometryGroupUnit)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "ListUI", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "Active", MtProperty::TYPE_BOOL, &uGeometry2::FUN_006bc8e4,
                                  &uGeometry2::FUN_00188a88, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Disp", MtProperty::TYPE_BOOL, &uGeometry2::FUN_006b63ec,
                                  &uGeometry2::FUN_0013140c, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Num", MtProperty::TYPE_U32, &uGeometry2::FUN_006b6484,
                                  &uGeometry2::FUN_001883b4, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

void uGeometry2::vf40() {
    if (mpRGeometry2 && mpRGeometry2->getGeometry()) {
        mGeometryArray.vf2C(mpRGeometry2->getGeometry());
        mGeometryArray.FUN_00144ed4(mOwnerSystem.getOwner());
        mGeometryArray.FUN_00144f18();
        mGeometryArray.vf20();
    }
}

cResource* uGeometry2::FUN_00188a04() {
    return mpRGeometry2;
}

void uGeometry2::FUN_00188a0c(cResource* resource) {
    changeGeometry(static_cast<rGeometry2*>(resource));
}

void uGeometry2::FUN_00188a88(bool active) {
    mGeometryArray.vf34(active);
}

void uGeometry2::vf2C(cDraw* context) {
}

void uGeometry2::vf20() {
    if (mOwnerSystem.FUN_006c5124()) {
        mGeometryArray.vf20();
    } else {
        vf3C();
    }
}

void uGeometry2::vf28() {
}

const char* uGeometry2::getName() {
    return DTI.mName;
}

void uGeometry2::vf24() {
}

uGeometry2::uGeometry2() : mGeometryArray(&rGeometry2::cGeometry::DTI), mpRGeometry2(0), mpGeometryGroupUnit(0) {
}

uGeometry2::~uGeometry2() {
    releaseGeometry();
}

void uGeometry2::vf18() {
    cUnit::vf18();
}

void uGeometry2::FUN_0013140c(bool disp) {
    mGeometryArray.FUN_00131414(disp);
}

bool uGeometry2::FUN_006b63ec() const {
    return mGeometryArray.FUN_006b63f4();
}

u32 uGeometry2::FUN_006b6484() const {
    return mGeometryArray.FUN_006b648c();
}

bool uGeometry2::FUN_006bc8e4() const {
    return mGeometryArray.vf30();
}

MT_NEW_INSTANCE(uGeometry2)
