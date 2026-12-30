#include "engine/sCollision.h"
#include "engine/MtPropertyList.h"

void sCollision::SbcObject::FUN_0017ffcc() {
    for (u32 i = 0; i < 32; i++) {
        unk20[i].FUN_003013e4();
        unkA20[i].FUN_003013e4();
    }
}

void sCollision::SbcObject::FUN_00180004() {
    for (u32 i = 0, num = unk08.mLength; i < num; i++) {
        Unk0031c738* element = static_cast<Unk0031c738*>(unk08.mpArray[i]);
        if (element) {
            element->FUN_0031c738();
        }
    }
}

#ifdef NON_MATCHING
// The original has the lock's constructor in place; here it is a call to it.
sCollision::SbcObject::SbcObject() : unk08(false) {
    unk04 = true;
    unk142C = false;
}
#endif

// The two pages are called, in Japanese, the dynamic AABB trees for the placed and for the moving basic shapes.
void sCollision::SbcObject::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFlgActive", &unk04));
    list->FUN_002234b8(MtProperty(this, "RegistGeometryArray", unk08, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "\x90\xdd\x92u\x8a\xee\x96{\x8c`\x8f\xf3SCR\x97p\x93\xae\x93IAABB\x83\x63\x83\x8a\x81[",
                   MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "TreeGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "DynamicBVH(Stop)", unk20[0], MtProperty::ATTR_GROUP | MtProperty::ATTR_ARRAY, 32));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(
        MtProperty(this, "\x88\xda\x93\xae\x8a\xee\x96{\x8c`\x8f\xf3SCR\x97p\x93\xae\x93IAABB\x83\x63\x83\x8a\x81[",
                   MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "TreeGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "DynamicBVH(Move)", unkA20[0], MtProperty::ATTR_GROUP | MtProperty::ATTR_ARRAY, 32));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

sCollision::SbcObject::~SbcObject() {
}
