// The shape class's property list and some other functions of the two shape classes are not written yet.
#include "engine/rGeometry2.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001e6d3c.h"
#include "engine/rGeometry2Group.h"

rGeometry2::cGeometryArray::cGeometryArray(const MtDTI* geometryDTI) : nCollision::cCollisionNode(geometryDTI) {
    mpAddonObject = 0;
    unk54 = 0;
    mFlgEnableSequence = false;
    mMotionListIndex = 0;
    mSequenceIndex = 0;
    mTargetSequenceBitIndex = 0;
    unk5C = 0xffff;
    unk60 = 0;
}

MT_NEW_INSTANCE(rGeometry2::cGeometry)
MT_NEW_INSTANCE_ARGS(rGeometry2::cGeometryArray, (&cGeometry::DTI))
MT_NEW_INSTANCE(rGeometry2)

rGeometry2::cGeometry::MyDTI rGeometry2::cGeometry::DTI("rGeometry2::cGeometry", dtiOf<nCollision::cGeometry>(),
                                                        sizeof(rGeometry2::cGeometry));
rGeometry2::cGeometryArray::MyDTI rGeometry2::cGeometryArray::DTI("rGeometry2::cGeometryArray",
                                                                  dtiOf<nCollision::cCollisionNode>(),
                                                                  sizeof(rGeometry2::cGeometryArray));
rGeometry2::MyDTI rGeometry2::DTI("rGeometry2", dtiOf<cResource>(), sizeof(rGeometry2));

// The original calls the property's constructors by type and by number, which are inlined here until the
// file has the shape class's property list too.
#ifdef NON_MATCHING
void rGeometry2::cGeometryArray::vf10(MtPropertyList* list) {
    nCollision::cCollisionNode::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpAddonObject", &mpAddonObject, 4));
    list->FUN_002234b8(MtProperty(this, "SequenceInfo", MtProperty::TYPE_PAGE_BEGIN, 4));
    list->FUN_002234b8(MtProperty(this, "mFlgEnableSequence", &mFlgEnableSequence));
    list->FUN_002234b8(MtProperty(this, "Sequence", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mMotionListIndex", &mMotionListIndex));
    list->FUN_002234b8(MtProperty(this, "mSequenceIndex", &mSequenceIndex));
    list->FUN_002234b8(MtProperty(this, "mTargetSequenceBitIndex", &mTargetSequenceBitIndex));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    // One entry, a page's beginning, is not written yet.
    list->FUN_002234b8(MtProperty(this, "UseSequence", &mFlgEnableSequence, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Index(Motion)", &mMotionListIndex, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Index(Sequence)", &mSequenceIndex, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Bit(Sequence)", &mTargetSequenceBitIndex, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void rGeometry2::cGeometryArray::vf2C(const MtObject* source) {
    vf38(static_cast<const nCollision::cCollisionNode*>(source), false, true);
}

// The original branches around the loop, where this is predicated.
#ifdef NON_MATCHING
void rGeometry2::cGeometryArray::vf34(bool active) {
    if (!vf30() && active) {
        u32 num = mGeometryArray.mLength;
        for (u32 i = 0; i < num; i++) {
            cGeometry* geometry = static_cast<cGeometry*>(FUN_00131a04(i));
            if (geometry) {
                geometry->FUN_0014640c();
            }
        }
    }
    nCollision::cCollisionNode::vf34(active);
}
#endif

// The original loads the count to another register first.
#ifdef NON_MATCHING
void rGeometry2::cGeometryArray::FUN_00144ed4(MtObject* model) {
    unk54 = model;
    u32 num = mGeometryArray.mLength;
    for (u32 i = 0; i < num; i++) {
        cGeometry* geometry = static_cast<cGeometry*>(FUN_00131a04(i));
        if (geometry) {
            geometry->mpAttachModel = model;
        }
    }
}
#endif

rGeometry2::cGeometryArray::~cGeometryArray() {
    if (mpAddonObject) {
        delete mpAddonObject;
        mpAddonObject = 0;
    }
}

void rGeometry2::cGeometry::vf20() {
    if (mbActive) {
        FUN_0014640c();
        vf38();
    }
}

void rGeometry2::cGeometry::vf34(bool active) {
    if (!vf30() && active) {
        FUN_0014640c();
    }
    nCollision::cGeometry::vf34(active);
}

void rGeometry2::cGeometry::vf3C() {
    if (mpAttachGeometry) {
        delete mpAttachGeometry;
        mpAttachGeometry = 0;
    }
    MtGeometry* geometry = getGeometry();
    if (geometry) {
        mpAttachGeometry = static_cast<MtGeometry*>(geometry->getDTI()->newInstance());
        mpAttachGeometry->vf30(*geometry);
    }
}

void rGeometry2::cGeometry::vf40(u32 type) {
    if (!mbLocalAllocate || static_cast<u8>(mpGeometry->mType) != static_cast<u8>(type)) {
        FUN_0013d08c();
        mpGeometry = FUN_002441dc(type);
        mbLocalAllocate = true;
        vf3C();
    } else {
        mbLocalAllocate = true;
    }
}

rGeometry2::cGeometry::~cGeometry() {
    if (mpAttachGeometry) {
        delete mpAttachGeometry;
        mpAttachGeometry = 0;
    }
    if (mpAddonObject) {
        delete mpAddonObject;
        mpAddonObject = 0;
    }
}

// Its constants are part of the file's, which wait for the shape class's property list.
#ifdef NON_MATCHING
void rGeometry2::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mVersion", &mVersion, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpGeometry", &mpGeometry, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpParentResource", "resource", &mpParentResource,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP, 0));
}
#endif

bool rGeometry2::vf2C(MtStream& stream) {
    vf3C();
    mMagic = 0x326f6567; // "geo2"
    mVersion = 0x0bfb81a4;
    stream.vf34(&mMagic, sizeof(mMagic));
    stream.vf34(&mVersion, sizeof(mVersion));
    if (mMagic != 0x326f6567 || mVersion != 0x0bfb81a4) {
        return false;
    }
    Unk001e6d3c reader;
    return reader.FUN_001e6d3c(stream, 0, this, 0);
}

void rGeometry2::vf3C() {
    if (mpGeometry) {
        delete mpGeometry;
        mpGeometry = 0;
    }
}

rGeometry2::~rGeometry2() {
    vf3C();
}
