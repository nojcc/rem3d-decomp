#include "engine/rGeometry3.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001e6d3c.h"
#include "engine/cCollisionNode.h"

#ifdef NON_MATCHING
// 006b7700. Our compiler loads mAttr's value two instructions early.
MT_NEW_INSTANCE(rGeometry3)
#endif

rGeometry3::MyDTI rGeometry3::DTI("rGeometry3", dtiOf<cResource>(), sizeof(rGeometry3));

#ifdef NON_MATCHING
// 0014aa40. Our compiler keeps other constants in registers.
void rGeometry3::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "GroupArray", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGroupArray", mGroupArray));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "ID Table", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "UniqueIDTable", MtProperty::TYPE_U32, &rGeometry3::FUN_0014ae80,
                                  &rGeometry3::FUN_0014ae8c, MtProperty::ATTR_READ_ONLY, &rGeometry3::FUN_0014aec8,
                                  &rGeometry3::FUN_0014aed0));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mFlgEnableMotionSequence", &mFlgEnableMotionSequence));
}
#endif

u32 rGeometry3::FUN_0014ae80(u32 index) {
    return mpUniqueID[index];
}

void rGeometry3::FUN_0014ae8c(u32 value, u32 index) {
    mpUniqueID[index] = value;
}

nCollision::cGeometryJointGroup* rGeometry3::FUN_0014ae98(u32 id) {
    if (mUniqueIDNum <= id) {
        return 0;
    }
    return FUN_0014af38(FUN_0014ae80(id));
}

u32 rGeometry3::FUN_0014aec8() {
    return mUniqueIDNum;
}

#ifdef NON_MATCHING
// 0014aed0. Our compiler swaps the registers of the old table and the number.
void rGeometry3::FUN_0014aed0(u32 number) {
    releaseUniqueIDTable();
    u32 size = number * sizeof(u32);
    mpUniqueID = static_cast<u32*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    mUniqueIDNum = number;
}
#endif

nCollision::cGeometryJointGroup* rGeometry3::FUN_0014af38(u32 index) {
    if (index >= mGroupArray.mLength) {
        return 0;
    }
    return static_cast<nCollision::cGeometryJointGroup*>(mGroupArray.mpArray[index]);
}

bool rGeometry3::vf2C(MtStream& stream) {
    u32 magic;
    u32 version;
    stream.vf34(&magic, sizeof(magic));
    stream.vf34(&version, sizeof(version));
    if (magic != 0x336f6567 || version != 0x77cfdf9c) { // "geo3"
        return false;
    }
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 0, this, 0)) {
        return false;
    }
    return true;
}

rGeometry3::~rGeometry3() {
    releaseUniqueIDTable();
}
