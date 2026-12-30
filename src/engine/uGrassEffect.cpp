#include "engine/uGrassWind.h"

#include "engine/MtPropertyList.h"
#include "engine/sMain.h"

uGrassEffect::MyDTI uGrassEffect::DTI("uGrassEffect", dtiOf<cUnit>(), sizeof(uGrassEffect), 0, 1, 0, 0);

cResource* uGrassEffect::FUN_001f954c() {
    return mpResource;
}

void uGrassEffect::FUN_001f9554(u32 priority) {
    mPriority = priority;
}

void uGrassEffect::FUN_001f955c(cResource* resource) {
    releaseResource(mpResource);
    if (resource) {
        mpResource = static_cast<rGrassWind*>(resource);
        mpResource->FUN_00697924();
        unk34.FUN_0014b1a0(this, mpResource);
        mPriority = mpResource->unk80;
    }
}

#ifdef NON_MATCHING
// 001f95b4. The same words as the original's. What differs is only where the function is taken to end: the last
// name, "Priority", lies in the 12 bytes after it.
void uGrassEffect::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "basic", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpResource", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uGrassEffect::FUN_001f954c),
                                  reinterpret_cast<MtProperty::SetResource>(&uGrassEffect::FUN_001f955c)));
    list->FUN_002234b8(
        MtProperty(this, "Priority", MtProperty::TYPE_U32, &uGrassEffect::FUN_006c0e60, &uGrassEffect::FUN_001f9554));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

#endif

void uGrassEffect::FUN_001f9820() {
    if (mpResource) {
        unk34.FUN_0014b354(sMain::getInstance()->mDeltaTime * unk7C8);
    }
}

void uGrassEffect::vf18() {
    if (mpResource) {
        unk34.FUN_0014b1a0(this, mpResource);
    }
}

uGrassEffect::uGrassEffect(u32 priority) : mPriority(priority), mpResource(0), unk7C8(1.0f) {
}

uGrassEffect::~uGrassEffect() {
    releaseResource(mpResource);
}
