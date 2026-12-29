// Some functions of the two shape classes are not written yet.
#include "engine/rGeometry2.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001e6d3c.h"
#include "engine/rGeometry2Group.h"

// Whether object is a shape, and whether it is an array of them. The names are ours.
static inline bool isShape(const MtObject* object) {
    return object->getDTI()->isKindOf(rGeometry2::cGeometry::DTI);
}

static inline bool isShapeArray(const MtObject* object) {
    return object->getDTI()->isKindOf(rGeometry2::cGeometryArray::DTI);
}

void rGeometry2::cGeometry::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "WorldGeometry", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    if (getGeometry()) {
        switch (static_cast<u8>(getGeometry()->mType)) {
            case 5:
                list->FUN_002234b8(MtProperty(this, "WorldGeometry[Sphere]", MtProperty::TYPE_SPHERE,
                                              &cGeometry::FUN_0014785c, &cGeometry::FUN_00147a14,
                                              MtProperty::ATTR_GROUP));
                break;
            case 6:
                list->FUN_002234b8(MtProperty(this, "WorldGeometry[Capsule]", MtProperty::TYPE_CAPSULE,
                                              &cGeometry::FUN_00147f58, &cGeometry::FUN_0014836c,
                                              MtProperty::ATTR_GROUP));
                break;
            case 8:
                list->FUN_002234b8(MtProperty(this, "WorldGeometry[OBB]", MtProperty::TYPE_OBB,
                                              &cGeometry::FUN_001466d0, &cGeometry::FUN_00146f64,
                                              MtProperty::ATTR_GROUP));
                break;
            case 9:
                list->FUN_002234b8(MtProperty(this, "WorldGeometry[Cylinder]", MtProperty::TYPE_CYLINDER,
                                              &cGeometry::FUN_00148db0, &cGeometry::FUN_001491c4,
                                              MtProperty::ATTR_GROUP));
                break;
            case 19:
                list->FUN_002234b8(MtProperty(this, "WorldGeometry[SweptSphere]", MtProperty::TYPE_SPHERE,
                                              &cGeometry::FUN_0014a5bc, &cGeometry::FUN_0014a5e8,
                                              MtProperty::ATTR_GROUP));
                break;
        }
    }
    list->FUN_002234b8(MtProperty(this, "Scale", &mbScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "AttachInfo", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mAttachMode", &mAttachMode));
    list->FUN_002234b8(MtProperty(this, "Joint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mJointNo0", &mJointNo0));
    list->FUN_002234b8(MtProperty(this, "mJointNo1", &mJointNo1));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "AddonInfo", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Addon", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpAddonObject", &mpAddonObject, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    nCollision::cGeometry::vf10(list);
    MtProperty* shape = list->FUN_006c34a8("Geometry");
    if (shape && (shape->mAttr & 4)) {
        shape->mAttr ^= 4;
    }
    list->FUN_002234b8(
        MtProperty(this, "mpAttachGeometry", reinterpret_cast<MtObject**>(&mpAttachGeometry), MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mpAttachModel", &mpAttachModel, MtProperty::ATTR_GROUP | MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mBeforeAttachPos0", &mBeforeAttachPos0, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "ListUI(rGeometry2::cGeometry)", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "Attach", &mAttachMode, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Jnt0", &mJointNo0, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Jnt1", &mJointNo1, MtProperty::ATTR_GROUP));
    if (mpAddonObject) {
        MtPropertyList addonList;
        mpAddonObject->vf10(&addonList);
        for (MtProperty* property = addonList.FUN_006c353c(); property; property = property->mpNext) {
            property->mAttr |= MtProperty::ATTR_2000 | MtProperty::ATTR_GROUP;
            list->FUN_002234b8(*property);
        }
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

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

// One entry is not written yet.
#ifdef NON_MATCHING
void rGeometry2::cGeometryArray::vf10(MtPropertyList* list) {
    nCollision::cCollisionNode::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpAddonObject", &mpAddonObject, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "SequenceInfo", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFlgEnableSequence", &mFlgEnableSequence));
    list->FUN_002234b8(MtProperty(this, "Sequence", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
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

void rGeometry2::cGeometryArray::vf38(const nCollision::cCollisionNode* source, bool keepDTI, bool copyShapes) {
    bool other = !isShapeArray(source);
    if (other) {
        return;
    }
    const cGeometryArray* from = static_cast<const cGeometryArray*>(source);
    nCollision::cCollisionNode::vf38(source, keepDTI, copyShapes);
    if (mpAddonObject && from->mpAddonObject && mpAddonObject->getDTI()->mID == from->mpAddonObject->getDTI()->mID) {
        MtPropertyList list;
        MtPropertyList sourceList;
        mpAddonObject->vf10(&list);
        from->mpAddonObject->vf10(&sourceList);
        MtProperty* property = list.FUN_006c353c();
        MtProperty* sourceProperty = sourceList.FUN_006c353c();
        while (property && sourceProperty) {
            property->FUN_00127f44(*sourceProperty);
            property = property->mpNext;
            sourceProperty = sourceProperty->mpNext;
        }
    } else {
        if (mpAddonObject) {
            delete mpAddonObject;
            mpAddonObject = 0;
        }
        if (from->mpAddonObject) {
            mpAddonObject = FUN_00138aac(from->mpAddonObject, 0);
        }
    }
    mFlgEnableSequence = from->mFlgEnableSequence;
    mMotionListIndex = from->mMotionListIndex;
    mSequenceIndex = from->mSequenceIndex;
    mTargetSequenceBitIndex = from->mTargetSequenceBitIndex;
    unk5C = from->unk5C;
    unk60 = from->unk60;
}

void rGeometry2::cGeometryArray::vf34(bool active) {
    if (!vf30() && active) {
        u32 num = FUN_006b648c();
        for (u32 i = 0; i < num; i++) {
            cGeometry* geometry = static_cast<cGeometry*>(FUN_00131a04(i));
            if (geometry) {
                geometry->FUN_0014640c();
            }
        }
    }
    nCollision::cCollisionNode::vf34(active);
}

void rGeometry2::cGeometryArray::FUN_00144ed4(MtObject* model) {
    unk54 = model;
    u32 num = FUN_006b648c();
    for (u32 i = 0; i < num; i++) {
        cGeometry* geometry = static_cast<cGeometry*>(FUN_00131a04(i));
        if (geometry) {
            geometry->mpAttachModel = model;
        }
    }
}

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

void rGeometry2::cGeometry::vf2C(const MtObject* source) {
    bool other = !isShape(source);
    if (other) {
        return;
    }
    const cGeometry* from = static_cast<const cGeometry*>(source);
    nCollision::cGeometry::vf2C(source);
    if (from->mpGeometry) {
        if (!mpAttachGeometry || mpAttachGeometry->getDTI()->mID != from->mpGeometry->getDTI()->mID) {
            if (mpAttachGeometry) {
                delete mpAttachGeometry;
                mpAttachGeometry = 0;
            }
            mpAttachGeometry = static_cast<MtGeometry*>(from->mpGeometry->getDTI()->newInstance());
        }
        mpAttachGeometry->vf30(from->mpAttachGeometry ? *from->mpAttachGeometry : *from->mpGeometry);
    } else if (mpAttachGeometry) {
        delete mpAttachGeometry;
        mpAttachGeometry = 0;
    }
    mAttachMode = from->mAttachMode;
    mJointNo0 = from->mJointNo0;
    mJointNo1 = from->mJointNo1;
    mbScale = from->mbScale;
    if (mpAddonObject && from->mpAddonObject && mpAddonObject->getDTI()->mID == from->mpAddonObject->getDTI()->mID) {
        MtPropertyList list;
        MtPropertyList sourceList;
        mpAddonObject->vf10(&list);
        from->mpAddonObject->vf10(&sourceList);
        MtProperty* property = list.FUN_006c353c();
        MtProperty* sourceProperty = sourceList.FUN_006c353c();
        while (property && sourceProperty) {
            property->FUN_00127f44(*sourceProperty);
            property = property->mpNext;
            sourceProperty = sourceProperty->mpNext;
        }
    } else {
        if (mpAddonObject) {
            delete mpAddonObject;
            mpAddonObject = 0;
        }
        if (from->mpAddonObject) {
            mpAddonObject = FUN_00138aac(from->mpAddonObject, 0);
        }
    }
    mpAttachModel = from->mpAttachModel;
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

void rGeometry2::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mVersion", &mVersion, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpGeometry", &mpGeometry, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpParentResource", "resource", &mpParentResource,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP, 0));
}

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
