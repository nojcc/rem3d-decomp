#include "game/cUnitVisibility.h"

#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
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

void cUnitVisibility::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Name", &mName));
    list->FUN_002234b8(MtProperty(this, "visible", MtProperty::TYPE_GROUP, 4));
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
#endif

void cUnitVisibility::vf18() {
    mName = "";
    mVisible.clear();
}

cUnitVisibility::~cUnitVisibility() {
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

} // namespace mercs
