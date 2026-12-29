#include "game/cPlaneVisibility.h"
#include "game/cUnitVisibility.h"
#include "game/rScrollVisibility.h"

#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
// The original tail-calls FUN_005ca110 from these; here it is inlined.
void cUnitVisibility::FUN_005ca104(bool visible) {
    FUN_005ca110(0, visible);
}
#endif

void cUnitVisibility::FUN_005ca110(u32 i, bool visible) {
    if (visible) {
        mVisible.set(i);
    } else {
        mVisible.reset(i);
    }
}

#ifdef NON_MATCHING
// The original tail-calls FUN_005ca110 from these; here it is inlined.
void cUnitVisibility::FUN_005ca140(bool visible) {
    FUN_005ca110(1, visible);
}

void cUnitVisibility::FUN_005ca14c(bool visible) {
    FUN_005ca110(2, visible);
}

void cUnitVisibility::FUN_005ca158(bool visible) {
    FUN_005ca110(3, visible);
}

void cUnitVisibility::FUN_005ca164(bool visible) {
    FUN_005ca110(4, visible);
}

void cUnitVisibility::FUN_005ca170(bool visible) {
    FUN_005ca110(5, visible);
}

void cUnitVisibility::FUN_005ca17c(bool visible) {
    FUN_005ca110(6, visible);
}

void cUnitVisibility::FUN_005ca188(bool visible) {
    FUN_005ca110(7, visible);
}
#endif

void cUnitVisibility::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Name", &mName));
    list->FUN_002234b8(MtProperty(this, "visible", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "+Z", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_00713370, &cUnitVisibility::FUN_005ca104));
    list->FUN_002234b8(MtProperty(this, "+Z+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_00713380,
                                  &cUnitVisibility::FUN_005ca140));
    list->FUN_002234b8(
        MtProperty(this, "+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_00713390, &cUnitVisibility::FUN_005ca14c));
    list->FUN_002234b8(MtProperty(this, "-Z+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_007133a0,
                                  &cUnitVisibility::FUN_005ca158));
    list->FUN_002234b8(
        MtProperty(this, "-Z", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_007133b0, &cUnitVisibility::FUN_005ca164));
    list->FUN_002234b8(MtProperty(this, "-Z-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_007133c0,
                                  &cUnitVisibility::FUN_005ca170));
    list->FUN_002234b8(
        MtProperty(this, "-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_007133d0, &cUnitVisibility::FUN_005ca17c));
    list->FUN_002234b8(MtProperty(this, "+Z-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_007133e0,
                                  &cUnitVisibility::FUN_005ca188));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void cUnitVisibility::vf18() {
    mName = "";
    mVisible.clear();
}

cUnitVisibility::~cUnitVisibility() {
}

void cPlaneVisibility::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "PlaneNo", &mPlaneNo));
    list->FUN_002234b8(MtProperty(this, "UnitList", mUnitList));
}

#ifdef NON_MATCHING
// The original reads the empty string from beside the file's constant table; here it is in the code.
cUnitVisibility* cPlaneVisibility::FUN_005ca7f8(const char* name) {
    cUnitVisibility* result = 0;
    for (u32 i = 0; i < mUnitList.mLength; i++) {
        cUnitVisibility* unit = static_cast<cUnitVisibility*>(mUnitList.mpArray[i]);
        if (strcmp(unit->mName.c_str(), name) == 0) {
            result = unit;
            break;
        }
    }
    return result;
}
#endif

#ifdef NON_MATCHING
// Two registers are swapped in the inlined push.
bool cPlaneVisibility::FUN_005ca860(Unk001de250& in) {
    vf18();
    u32 magic = in.vf0C();
    Unk005e4824 version(in.vf0C());
    Unk005e4824 current(0, 2);
    if (magic != 0x4e414c50 /* "PLAN" */ || version != current) {
        return false;
    }
    mPlaneNo = in.vf0C();
    u32 num = in.vf0C();
    for (u32 i = 0; i < num; i++) {
        cUnitVisibility* unit = new cUnitVisibility;
        bool ok = unit->load(in);
        if (!ok) {
            delete unit;
            vf18();
            return false;
        }
        mUnitList.push(unit);
    }
    return true;
}
#endif

void cPlaneVisibility::vf18() {
    mPlaneNo = 0xffffffff;
    mUnitList.deleteAll();
}

cUnitVisibility* cPlaneVisibility::FUN_005cacb0(u32 index) {
    // The test is the original's: it lets index == num through.
    u32 num = mUnitList.mLength;
    if (index > num) {
        return 0;
    }
    return static_cast<cUnitVisibility*>(mUnitList.mpArray[index]);
}

cPlaneVisibility::~cPlaneVisibility() {
    mUnitList.deleteAll();
}

void rScrollVisibility::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Plane List", mPlaneList));
}

cPlaneVisibility* rScrollVisibility::FUN_005cae84(u32 planeNo) {
    cPlaneVisibility* result = 0;
    for (u32 i = 0; i < mPlaneList.mLength; i++) {
        cPlaneVisibility* plane = static_cast<cPlaneVisibility*>(mPlaneList.mpArray[i]);
        if (plane->getPlaneNo() == planeNo) {
            result = plane;
            break;
        }
    }
    return result;
}

bool rScrollVisibility::vf2C(MtStream& stream) {
    vf3C();
    Unk001de250 in(&stream, 0x1000);
    u32 magic = in.vf0C();
    Unk005e4824 version(in.vf0C());
    Unk005e4824 current(0, 2);
    if (magic != 0x445653 /* "SVD" */ || version != current) {
        return false;
    }
    u32 num = in.vf0C();
    for (u32 i = 0; i < num; i++) {
        cPlaneVisibility* plane = new cPlaneVisibility;
        if (!plane->FUN_005ca860(in)) {
            delete plane;
            vf3C();
            return false;
        }
        mPlaneList.push(plane);
    }
    return true;
}

void rScrollVisibility::vf3C() {
    mPlaneList.deleteAll();
}

cPlaneVisibility* rScrollVisibility::FUN_005cb1ac(u32 index) {
    // The test is the original's: it lets index == num through.
    u32 num = mPlaneList.mLength;
    if (index > num) {
        return 0;
    }
    return static_cast<cPlaneVisibility*>(mPlaneList.mpArray[index]);
}

rScrollVisibility::~rScrollVisibility() {
    mPlaneList.deleteAll();
}

bool cUnitVisibility::FUN_00713370() const {
    return isVisible(0);
}

bool cUnitVisibility::FUN_00713380() const {
    return isVisible(1);
}

bool cUnitVisibility::FUN_00713390() const {
    return isVisible(2);
}

bool cUnitVisibility::FUN_007133a0() const {
    return isVisible(3);
}

bool cUnitVisibility::FUN_007133b0() const {
    return isVisible(4);
}

bool cUnitVisibility::FUN_007133c0() const {
    return isVisible(5);
}

bool cUnitVisibility::FUN_007133d0() const {
    return isVisible(6);
}

bool cUnitVisibility::FUN_007133e0() const {
    return isVisible(7);
}

MT_NEW_INSTANCE(cUnitVisibility)
MT_NEW_INSTANCE(cPlaneVisibility)
MT_NEW_INSTANCE(rScrollVisibility)

} // namespace mercs
