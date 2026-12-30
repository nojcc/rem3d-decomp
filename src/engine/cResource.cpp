#include "engine/cResource.h"
#include "engine/MtPropertyList.h"
#include "engine/sResource.h"

cResource::~cResource() {
}

void cResource::FUN_00697924() {
    sResource::mpInstance->FUN_006a4cac(this);
}

void cResource::FUN_00697960() {
    sResource::mpInstance->vf3C(this);
}

const char* cResource::FUN_0071f9dc() const {
    return mPath;
}

void cResource::FUN_0069797c(const char*) {
}

u32 cResource::FUN_0071f9d0() const {
    return mTag;
}

void cResource::FUN_00697940(u32 tag) {
    mTag = tag;
}

u32 cResource::FUN_00697980() const {
    return mState;
}

void cResource::FUN_0069798c(u32 state) {
    mState = state;
}

u32 cResource::FUN_0071f9a0() const {
    return mQuality;
}

void cResource::FUN_00697538(u32 quality) {
    mQuality = quality;
}

void cResource::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mPath", MtProperty::TYPE_CSTRING, &cResource::FUN_0071f9dc,
                                  &cResource::FUN_0069797c, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Desc", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mID", &mID, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mRefCount", &mRefCount, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mSize", &mSize, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mAttr", &mAttr, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mTag", MtProperty::TYPE_U32, &cResource::FUN_0071f9d0,
                                  &cResource::FUN_00697940, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mState", MtProperty::TYPE_U32, &cResource::FUN_00697980,
                                  &cResource::FUN_0069798c, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mQuality", MtProperty::TYPE_U32, &cResource::FUN_0071f9a0,
                                  &cResource::FUN_00697538, MtProperty::ATTR_10 | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
