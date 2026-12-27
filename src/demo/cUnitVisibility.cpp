#include "demo/cUnitVisibility.h"

#include "engine/MtPropertyList.h"

namespace app {

#ifdef NON_MATCHING
void cUnitVisibility::FUN_00448a28(bool visible) {
    FUN_00448a34(0, visible);
}
#endif

void cUnitVisibility::FUN_00448a34(u32 i, bool visible) {
    if (visible) {
        mVisible.set(i);
    } else {
        mVisible.reset(i);
    }
}

#ifdef NON_MATCHING
void cUnitVisibility::FUN_00448a64(bool visible) {
    FUN_00448a34(1, visible);
}

void cUnitVisibility::FUN_00448a70(bool visible) {
    FUN_00448a34(2, visible);
}

void cUnitVisibility::FUN_00448a7c(bool visible) {
    FUN_00448a34(3, visible);
}

void cUnitVisibility::FUN_00448a88(bool visible) {
    FUN_00448a34(4, visible);
}

void cUnitVisibility::FUN_00448a94(bool visible) {
    FUN_00448a34(5, visible);
}

void cUnitVisibility::FUN_00448aa0(bool visible) {
    FUN_00448a34(6, visible);
}

void cUnitVisibility::FUN_00448aac(bool visible) {
    FUN_00448a34(7, visible);
}

void cUnitVisibility::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Name", &mName));
    list->FUN_002234b8(MtProperty(this, "visible", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(
        MtProperty(this, "+Z", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed4e4, &cUnitVisibility::FUN_00448a28));
    list->FUN_002234b8(MtProperty(this, "+Z+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed4f4,
                                  &cUnitVisibility::FUN_00448a64));
    list->FUN_002234b8(
        MtProperty(this, "+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed504, &cUnitVisibility::FUN_00448a70));
    list->FUN_002234b8(MtProperty(this, "-Z+X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed514,
                                  &cUnitVisibility::FUN_00448a7c));
    list->FUN_002234b8(
        MtProperty(this, "-Z", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed524, &cUnitVisibility::FUN_00448a88));
    list->FUN_002234b8(MtProperty(this, "-Z-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed534,
                                  &cUnitVisibility::FUN_00448a94));
    list->FUN_002234b8(
        MtProperty(this, "-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed544, &cUnitVisibility::FUN_00448aa0));
    list->FUN_002234b8(MtProperty(this, "+Z-X", MtProperty::TYPE_BOOL, &cUnitVisibility::FUN_006ed554,
                                  &cUnitVisibility::FUN_00448aac));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void cUnitVisibility::vf18() {
    mName = "";
    mVisible.clear();
}

cUnitVisibility::~cUnitVisibility() {
}

bool cUnitVisibility::FUN_006ed4e4() const {
    return isVisible(0);
}

bool cUnitVisibility::FUN_006ed4f4() const {
    return isVisible(1);
}

bool cUnitVisibility::FUN_006ed504() const {
    return isVisible(2);
}

bool cUnitVisibility::FUN_006ed514() const {
    return isVisible(3);
}

bool cUnitVisibility::FUN_006ed524() const {
    return isVisible(4);
}

bool cUnitVisibility::FUN_006ed534() const {
    return isVisible(5);
}

bool cUnitVisibility::FUN_006ed544() const {
    return isVisible(6);
}

bool cUnitVisibility::FUN_006ed554() const {
    return isVisible(7);
}

MT_NEW_INSTANCE(cUnitVisibility)

} // namespace app
