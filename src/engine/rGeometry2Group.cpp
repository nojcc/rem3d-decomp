#include "engine/rGeometry2Group.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001e6d3c.h"
#include "engine/rGeometry2.h"

MT_NEW_INSTANCE(rGeometry2Group)

rGeometry2Group::MyDTI rGeometry2Group::DTI("rGeometry2Group", dtiOf<cResource>(), sizeof(rGeometry2Group));

void rGeometry2Group::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mVersion", &mVersion, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mGeometryResourceArrayGroup", MtProperty::TYPE_GROUP,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGeometryResourceArray", mGeometryResourceArray, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}

// The loop keeps this and the count in other registers, and copies this before storing it.
#ifdef NON_MATCHING
bool rGeometry2Group::vf2C(MtStream& stream) {
    vf3C();
    stream.vf34(&mMagic, sizeof(mMagic));
    stream.vf34(&mVersion, sizeof(mVersion));
    if (mMagic != 0x676f6567 || mVersion != 0x0bfb7b00) { // "geog"
        return false;
    }
    Unk001e6d3c reader;
    bool loaded = reader.FUN_001e6d3c(stream, 0, this, 0);
    if (!loaded) {
        return false;
    }
    u32 num = mGeometryResourceArray.mLength;
    for (u32 i = 0; i < num; i++) {
        rGeometry2* resource = static_cast<rGeometry2*>(mGeometryResourceArray.mpArray[i]);
        if (resource) {
            resource->mpParentResource = this;
        }
    }
    return true;
}
#endif

rGeometry2* rGeometry2Group::FUN_006c88b4(u32 index) const {
    return static_cast<rGeometry2*>(mGeometryResourceArray.mpArray[index]);
}

void rGeometry2Group::vf3C() {
    mGeometryResourceArray.deleteAll();
}

rGeometry2Group::~rGeometry2Group() {
    vf3C();
}
