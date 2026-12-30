// One original file: one static initialiser registers these classes, with cMotionSequenceSupport and
// cCollisionNodeObject, which are not here yet: the registrations follow once all of them are. The file's name
// is a guess within the length the order of the initialisers allows.
#include "engine/cCollisionNode.h"
#include "engine/cCollisionNodeGroup.h"
#include "engine/cGeometryExpansion.h"
#include "engine/cGeometryJoint.h"

#include "engine/MtPropertyList.h"
#include "engine/cResource.h"

#include <string.h>

// The two results of the exact test and the loop over the properties compile in another layout.
#ifdef NON_MATCHING
MtObject* FUN_00130d9c(MtObject* source, MtObject* dest, u32 exact) {
    if (!source || !dest) {
        return 0;
    }
    if (source->getDTI()->mID != dest->getDTI()->mID) {
        return 0;
    }
    bool copied = false;
    bool isArray = exact ? source->getDTI()->mID == MtArray::DTI.mID : source->getDTI()->isKindOf(MtArray::DTI);
    bool derived = source->getDTI()->mID != MtArray::DTI.mID;
    if (isArray) {
        MtArray* from = static_cast<MtArray*>(source);
        MtArray* to = static_cast<MtArray*>(dest);
        if (from->mAutoDelete) {
            to->mAutoDelete = true;
            u32 num = from->mLength;
            for (u32 i = 0; i < num; i++) {
                to->push(FUN_00138aac(from->mpArray[i], 0));
            }
            copied = true;
        } else if (to != from) {
            u32 num = from->mLength;
            MtArray::DTI.FUN_008048e0()->memFree(to->mpArray);
            to->mpArray = static_cast<MtObject**>(MtArray::DTI.FUN_008048e0()->memAlloc(num * sizeof(MtObject*), 16));
            memcpy(to->mpArray, from->mpArray, num * sizeof(MtObject*));
            to->mLength = num;
            to->unk08 = num;
            to->mAutoDelete = from->mAutoDelete;
        }
        if (!derived) {
            return dest;
        }
    }
    MtPropertyList list;
    MtPropertyList sourceList;
    dest->vf10(&list);
    source->vf10(&sourceList);
    MtProperty* property = list.FUN_006c353c();
    MtProperty* sourceProperty = sourceList.FUN_006c353c();
    for (; property && sourceProperty; property = property->mpNext, sourceProperty = sourceProperty->mpNext) {
        if (property->mAttr & (MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP)) {
            continue;
        }
        if (copied && static_cast<u8>(property->mType) == static_cast<u8>(sourceProperty->mType) &&
            (!strcmp(property->mName, "mAutoDelete") || !strcmp(property->mName, "mpArray"))) {
            continue;
        }
        u32 num = (sourceProperty->mAttr & MtProperty::ATTR_ARRAY) ? sourceProperty->FUN_006b3f4c() : 1;
        for (u32 i = 0; i < num; i++) {
            property->mIndex = i;
            sourceProperty->mIndex = i;
            bool copy = true;
            switch (static_cast<u8>(property->mType)) {
                case MtProperty::TYPE_CLASS: {
                    MtObject* from = sourceProperty->FUN_006b3da4();
                    MtObject* to = property->FUN_006b3da4();
                    if (!to) {
                        property->FUN_0012c5b4(FUN_00138aac(from, 0));
                    } else {
                        FUN_00130d9c(from, to, exact);
                    }
                    copy = false;
                    break;
                }
                case MtProperty::TYPE_CLASS_REF:
                    property->FUN_0012c5b4(sourceProperty->FUN_006b3da4());
                    copy = false;
                    break;
                case MtProperty::TYPE_RESOURCE: {
                    Unk0012c920* type = FUN_0012c920(static_cast<u8>(sourceProperty->mType));
                    if (type && !strncmp(type->vf08(), "resource", 8)) {
                        MtObject* resource = sourceProperty->FUN_006b3da4();
                        // The image tests MtObject's own registration (0x8f1b94, from 0x131218), not the resource's,
                        // so as written this is never true.
                        if (resource && MtObject::DTI.isKindOf(cResource::DTI) == true) {
                            property->FUN_0012c5b4(resource);
                            copy = false;
                        }
                    }
                    break;
                }
            }
            if (copy) {
                property->FUN_00127f44(*sourceProperty);
            }
        }
    }
    return dest;
}
#endif

namespace nCollision {

// Defined before the factories: the group's factory inlines it.
cCollisionNodeGroup::cCollisionNodeGroup() : mGroupNodeArray(false) {
    mAreaAABB.min = DAT_008edb20;
    mAreaAABB.max = DAT_008edb10;
    unk3C = 0;
}

MT_NEW_INSTANCE(cCollisionNodeGroup)
MT_NEW_INSTANCE(cObjectBase)
MT_NEW_INSTANCE(cGeometry)
MT_NEW_INSTANCE(cGeometryExpansion)
MT_NEW_INSTANCE_ARGS(cCollisionNode, (&cGeometry::DTI))
MT_NEW_INSTANCE_ARGS(cGeometryJointGroup, (&cGeometryJoint::DTI))

MT_NEW_INSTANCE(cGeometryJoint)

// The property lists are right but for the offsets into the file's constant table, which the classes not yet here
// fill first.
#ifdef NON_MATCHING
void cObjectBase::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Active", &mbActive));
}

void cCollisionNode::vf10(MtPropertyList* list) {
    cObjectBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "EditDTI", MtProperty::TYPE_STRING, &cCollisionNode::FUN_006b6464,
                                  &cCollisionNode::FUN_00131404, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "GeometryArrayGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "GeometryArray", mGeometryArray));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "BoundingAABBPage", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "BoundingAABBGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "BoundingAABB", &mBoundingAABB, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

void cCollisionNodeGroup::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mAreaAABB", &mAreaAABB));
    list->FUN_002234b8(MtProperty(this, "mGroupNodeArray", mGroupNodeArray));
}
#endif

bool cObjectBase::vf30() const {
    return mbActive;
}

void cObjectBase::vf34(bool active) {
    mbActive = active;
}

void cGeometry::FUN_0013d08c() {
    if (mbLocalAllocate) {
        if (mpGeometry) {
            delete mpGeometry;
            mpGeometry = 0;
        }
    } else {
        mpGeometry = 0;
    }
    mbLocalAllocate = false;
}

cGeometry::~cGeometry() {
    FUN_0013d08c();
}

cGeometry::cGeometry() {
    mpGeometry = 0;
    mbLocalAllocate = false;
    mGeometryAABB = DAT_00916648;
}

#ifdef NON_MATCHING
void cGeometry::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Type", MtProperty::TYPE_U32, &cGeometry::FUN_006b711c, MtProperty::ATTR_GROUP,
                                  MtProperty::Func()));
    list->FUN_002234b8(MtProperty(this, "Active", &mbActive));
    list->FUN_002234b8(MtProperty(this, "LocalAllocate", &mbLocalAllocate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "GeometryAABB", &mGeometryAABB, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "Geometry", MtProperty::TYPE_CLASS_REF, &cGeometry::getGeometry,
                                  &cGeometry::setGeometry, MtProperty::ATTR_4));
}
#endif

// Which shape geometry is, as far as its users compare it. The name is ours.
static inline u8 getType(const MtGeometry* geometry) {
    return geometry->mType;
}

void cGeometry::FUN_0013cf64(MtGeometry* geometry, bool localAllocate) {
    if (!geometry) {
        FUN_0013d08c();
    } else if (!localAllocate) {
        FUN_0013d08c();
        mpGeometry = geometry;
    } else {
        if (!mbLocalAllocate || getType(mpGeometry) != getType(geometry)) {
            FUN_0013d08c();
            mpGeometry = static_cast<MtGeometry*>(geometry->getDTI()->newInstance());
            mpGeometry->vf30(*geometry);
            vf3C();
            mbLocalAllocate = true;
        } else {
            mpGeometry->vf30(*geometry);
            mbLocalAllocate = true;
        }
    }
}

MtGeometry* cGeometry::getGeometry() {
    return mpGeometry;
}

void cGeometry::vf38() {
    if (mpGeometry) {
        mpGeometry->vf20(&mGeometryAABB);
    }
}

void cGeometry::setGeometry(MtGeometry* geometry) {
    if (mbLocalAllocate && geometry) {
        mpGeometry = geometry;
        mbLocalAllocate = true;
    }
}

void cGeometry::vf3C() {
}

void cGeometry::FUN_0013e108(u32 type) {
    vf40(type);
}

void cGeometry::vf2C(const MtObject* source) {
    const MtDTI* dti = source->getDTI();
    const cGeometry* geometry = static_cast<const cGeometry*>(source);
    bool other = !dti->isKindOf(cGeometry::DTI);
    if (other) {
        return;
    }
    mbActive = geometry->mbActive;
    FUN_0013cf64(geometry->mpGeometry, geometry->mbLocalAllocate);
    mGeometryAABB = geometry->mGeometryAABB;
}

void cGeometry::vf20() {
    if (mbActive) {
        vf38();
    }
}

u32 cGeometry::FUN_006b711c() const {
    return mpGeometry ? static_cast<u8>(mpGeometry->mType) : 0;
}

bool cGeometry::FUN_006b7130(const cGeometry* other) const {
    const MtGeometry* mine = mpGeometry;
    const MtGeometry* theirs = other->mpGeometry;
    if (mine && theirs) {
        const MtAABB& a = mGeometryAABB;
        const MtAABB& b = other->mGeometryAABB;
        if (a.min.x > b.max.x || a.max.x < b.min.x || a.min.z > b.max.z || a.max.z < b.min.z || a.min.y > b.max.y ||
            a.max.y < b.min.y) {
            return false;
        }
        return true;
    }
    return false;
}

void cGeometryJoint::setAttachMode(u8 mode) {
    mAttachMode = mode;
}

void cGeometryJoint::vf3C() {
    if (mpAttachGeometry) {
        delete mpAttachGeometry;
        mpAttachGeometry = 0;
    }
    MtGeometry* geometry = mpGeometry;
    if (geometry) {
        mpAttachGeometry = static_cast<MtGeometry*>(geometry->getDTI()->newInstance());
        mpAttachGeometry->vf30(*geometry);
    }
}

void cGeometryJoint::vf40(u32 type) {
    if (!mbLocalAllocate || static_cast<u8>(mpGeometry->mType) != static_cast<u8>(type)) {
        FUN_0013d08c();
        mpGeometry = FUN_002441dc(type);
        mbLocalAllocate = true;
        vf3C();
    } else {
        mbLocalAllocate = true;
    }
}

void cGeometryJoint::vf20() {
    // The original tests both without a branch between them.
    if (!mbActive | !mpGeometry) {
        return;
    }
    FUN_001339c8();
    vf38();
}

void cGeometryJoint::vf44(const cGeometryJoint* source, bool copyFree, bool copyFreeObject) {
    vf2C(source);
    if (copyFree) {
        mFree = source->mFree;
    }
    if (copyFreeObject) {
        if (mpFreeObject) {
            delete mpFreeObject;
            mpFreeObject = 0;
        }
        mpFreeObject = FUN_00138aac(source->mpFreeObject, 0);
    }
    unk68 = source->unk68;
}

void cGeometryJoint::vf34(bool active) {
    if (!vf30() && active) {
        FUN_001339c8();
    }
    mbActive = active;
}

void cGeometryJoint::vf2C(const MtObject* source) {
    bool other = !isA<cGeometryJoint>(source);
    if (other) {
        return;
    }
    const cGeometryJoint* joint = static_cast<const cGeometryJoint*>(source);
    cGeometry::vf2C(source);
    if (joint->mpGeometry) {
        if (!mpAttachGeometry || mpAttachGeometry->getDTI()->mID != joint->mpGeometry->getDTI()->mID) {
            if (mpAttachGeometry) {
                delete mpAttachGeometry;
                mpAttachGeometry = 0;
            }
            mpAttachGeometry = static_cast<MtGeometry*>(joint->mpGeometry->getDTI()->newInstance());
        }
        mpAttachGeometry->vf30(joint->mpAttachGeometry ? *joint->mpAttachGeometry : *joint->mpGeometry);
    } else if (mpAttachGeometry) {
        delete mpAttachGeometry;
        mpAttachGeometry = 0;
    }
    mAttachMode = joint->mAttachMode;
    mJointNo[0] = joint->mJointNo[0];
    mJointNo[1] = joint->mJointNo[1];
    unk40 = joint->unk40;
    if (mpFreeObject && joint->mpFreeObject && mpFreeObject->getDTI()->mID == joint->mpFreeObject->getDTI()->mID) {
        MtPropertyList list;
        MtPropertyList sourceList;
        mpFreeObject->vf10(&list);
        joint->mpFreeObject->vf10(&sourceList);
        MtProperty* property = list.FUN_006c353c();
        MtProperty* sourceProperty = sourceList.FUN_006c353c();
        while (property && sourceProperty) {
            property->FUN_00127f44(*sourceProperty);
            property = property->mpNext;
            sourceProperty = sourceProperty->mpNext;
        }
    } else {
        if (mpFreeObject) {
            delete mpFreeObject;
            mpFreeObject = 0;
        }
        if (joint->mpFreeObject) {
            mpFreeObject = FUN_00138aac(joint->mpFreeObject, 0);
        }
    }
    unk68 = joint->unk68;
}

u8 cGeometryJoint::getAttachMode() const {
    return mAttachMode;
}

f32 cGeometryJoint::FUN_00134e14() {
    if (!unk68 || !unk40) {
        return 1.0f;
    }
    f32 x = unk68->unk60;
    f32 y = unk68->unk64;
    f32 z = unk68->unk68;
    f32 scale = x > y ? x : y;
    return z < scale ? scale : z;
}

bool cGeometryJoint::vf30() const {
    return mbActive;
}

void cGeometryExpansion::vf20() {
    if (mbActive) {
        vf38();
    }
}

void cGeometryExpansion::FUN_00138b00(MtObject* userPtr) {
    if (mpUserPtr != userPtr) {
        releaseUserPtr();
        mpUserPtr = userPtr;
    }
}

// The original also compares the pointer with zero and uses nothing of it.
#ifdef NON_MATCHING
u32 cGeometryExpansion::FUN_00138e18() {
    return mpUserPtr ? reinterpret_cast<u32>(mpUserPtr) : 0;
}
#endif

void cGeometryExpansion::vf2C(const MtObject* source) {
    bool other = !isA<cGeometryExpansion>(source);
    if (other) {
        return;
    }
    const cGeometryExpansion* geometry = static_cast<const cGeometryExpansion*>(source);
    cGeometry::vf2C(source);
    mAttribute = geometry->mAttribute;
    mUserID = geometry->mUserID;
    mpUserPtr = geometry->mpUserPtr;
}

// The array's members and the result of the class check are stored and tested in another order.
#ifdef NON_MATCHING
cCollisionNode::cCollisionNode(const MtDTI* geometryDTI) {
    mpEditDTI = geometryDTI && geometryDTI->isKindOf(cGeometry::DTI) ? geometryDTI : 0;
    mGeometryArray.mAutoDelete = true;
    mBoundingAABB.min = DAT_008edab0;
    mBoundingAABB.max = DAT_008edac0;
    unk48 = DAT_008b6488;
}
#endif

// The array's members and the shapes' class check are compiled with other registers and one word less.
#ifdef NON_MATCHING
// to, if there is one and from is of the class dti; else a new shape of that class.
static inline cGeometry* matchShape(cGeometry* to, const cGeometry* from, const MtDTI* dti) {
    if (to) {
        bool other = !from->getDTI()->isKindOf(*dti);
        if (other) {
            if (to) {
                delete to;
            }
            to = static_cast<cGeometry*>(dti->newInstance());
        }
    } else {
        to = static_cast<cGeometry*>(dti->newInstance());
    }
    return to;
}

void cCollisionNode::vf38(const cCollisionNode* source, bool keepDTI, bool copyShapes) {
    bool other = !isA<cCollisionNode>(source);
    if (other || source == this) {
        return;
    }
    mbActive = source->mbActive;
    if (!keepDTI) {
        mpEditDTI = source->mpEditDTI;
    }
    u32 num = mGeometryArray.mLength;
    u32 sourceNum = source->mGeometryArray.mLength;
    if (num < sourceNum) {
        u32 add = sourceNum - num;
        for (u32 i = 0; i < add; i++) {
            if (const_cast<cCollisionNode*>(source)->FUN_00131a04(i + num) != 0) {
                MtObject* added = mpEditDTI->newInstance();
                mGeometryArray.push(added);
            }
        }
    } else {
        u32 extra = num - sourceNum;
        for (u32 i = 0; i < extra; i++) {
            mGeometryArray.erase(mGeometryArray.mLength - 1);
        }
    }
    if (copyShapes) {
        for (u32 i = 0; i < sourceNum; i++) {
            cGeometry* from = const_cast<cCollisionNode*>(source)->FUN_00131a04(i);
            cGeometry* to = FUN_00131a04(i);
            if (from) {
                // A replacement is not stored back into the array: the image does not either.
                to = matchShape(to, from, mpEditDTI);
                to->vf2C(from);
            }
        }
    }
    mBoundingAABB = source->mBoundingAABB;
    unk48 = source->unk48;
    unk4C = source->unk4C;
}
#endif

cCollisionNode::~cCollisionNode() {
    vf5C();
}

void cCollisionNode::FUN_00131404(const char* name) {
}

const char* cCollisionNode::FUN_006b6464() const {
    return mpEditDTI ? mpEditDTI->mName : "NoRegist";
}

u32 cCollisionNode::FUN_006b648c() const {
    return mGeometryArray.mLength;
}

// This and FUN_00131a04 write MtArray::get out: with the call each is one word longer than the original.
const cGeometry* cCollisionNode::FUN_006b6494(u32 index) const {
    u32 num = mGeometryArray.mLength;
    if (index >= num) {
        return 0;
    }
    MtObject* object = mGeometryArray.mpArray[index];
    if (!object) {
        return 0;
    }
    return static_cast<const cGeometry*>(object);
}

cGeometry* cCollisionNode::FUN_00131a04(u32 index) {
    u32 num = mGeometryArray.mLength;
    if (index >= num) {
        return 0;
    }
    MtObject* object = mGeometryArray.mpArray[index];
    if (!object) {
        return 0;
    }
    return static_cast<cGeometry*>(object);
}

u32 cCollisionNode::vf44(MtGeometry* geometry, bool localAllocate) {
    cGeometry* added;
    if (!mpEditDTI || !(added = static_cast<cGeometry*>(mpEditDTI->newInstance()))) {
        return 0xffffffff;
    }
    added->FUN_0013cf64(geometry, localAllocate);
    u32 num = mGeometryArray.mLength;
    u32 index;
    for (index = 0; index < num; index++) {
        if (!mGeometryArray.mpArray[index]) {
            break;
        }
    }
    if (index < num) {
        mGeometryArray.mpArray[index] = added;
    } else {
        mGeometryArray.FUN_0064d7a4(added);
    }
    return index;
}

// Seven words off: the inlined element access takes other registers.
#ifdef NON_MATCHING
u32 cCollisionNode::vf48(MtGeometry* geometry, u32 index, bool localAllocate) {
    if (!mpEditDTI) {
        return 0xffffffff;
    }
    cGeometry* current = FUN_00131a04(index);
    if (current) {
        current->FUN_0013cf64(geometry, localAllocate);
    } else {
        vf44(geometry, localAllocate);
    }
    return index;
}
#endif

MtGeometry* cCollisionNode::vf50(u32 index) {
    cGeometry* geometry = FUN_00131a04(index);
    return geometry ? geometry->mpGeometry : 0;
}

bool cCollisionNode::FUN_001315f8(u32 set) {
    if (unk4C) {
        return false;
    }
    if (set) {
        unk4C = true;
    }
    return true;
}

void cCollisionNode::vf5C() {
    mGeometryArray.deleteAll();
}

static inline f32 lesser(f32 a, f32 b) {
    if (b > a) {
        return a;
    }
    return b;
}

static inline f32 greater(f32 a, f32 b) {
    if (b < a) {
        return a;
    }
    return b;
}

// Makes box hold nothing.
static inline void resetBox(MtAABB& box) {
    box.min = DAT_008edb20;
    box.max = DAT_008edb10;
}

// Grows box to take in other.
static inline void addBox(MtAABB& box, const MtAABB& other) {
    box.min = MtVector3(lesser(box.min.x, other.min.x), lesser(box.min.y, other.min.y), lesser(box.min.z, other.min.z));
    box.max =
        MtVector3(greater(box.max.x, other.max.x), greater(box.max.y, other.max.y), greater(box.max.z, other.max.z));
}

// The boxes are grown with other registers.
#ifdef NON_MATCHING
void cCollisionNode::vf20() {
    if (vf30()) {
        u32 num = mGeometryArray.mLength;
        resetBox(mBoundingAABB);
        for (u32 i = 0; i < num; i++) {
            cGeometry* geometry = static_cast<cGeometry*>(mGeometryArray.mpArray[i]);
            if (geometry) {
                geometry->vf20();
                addBox(mBoundingAABB, geometry->mGeometryAABB);
            }
        }
    }
}

void cCollisionNode::FUN_00131a28() {
    u32 num = mGeometryArray.mLength;
    resetBox(mBoundingAABB);
    for (u32 i = 0; i < num; i++) {
        cGeometry* geometry = static_cast<cGeometry*>(mGeometryArray.mpArray[i]);
        if (geometry) {
            geometry->vf38();
            addBox(mBoundingAABB, geometry->mGeometryAABB);
        }
    }
}
#endif

// The test of the parent unit's state and the two pointers is compiled with branches, not conditional code.
#ifdef NON_MATCHING
void cGeometryJointGroup::vf20() {
    if (unk64) {
        u32 flag = unk64->getBeFlag();
        if (flag != 2 && flag != 1) {
            FUN_00139878(0);
        }
    }
    bool support = unk64 && mpMotionSequenceSupport;
    if (support) {
        vf34(static_cast<Unk0013b3ac*>(mpMotionSequenceSupport)->FUN_0013b3ac());
    }
    cCollisionNode::vf20();
}
#endif

// The constant table is laid out otherwise, and the compiler still inlines a constructor that the image calls.
#ifdef NON_MATCHING
void cGeometryJointGroup::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpMotionSequenceSupport", &mpMotionSequenceSupport, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpFreeObject", &mpFreeObject, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "DetailProperty", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ID ", &mID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "FreeInfo", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "FreeFlag", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Free0", &mFree.mFree0));
    list->FUN_002234b8(MtProperty(this, "Free1", &mFree.mFree1));
    list->FUN_002234b8(MtProperty(this, "Free2", &mFree.mFree2));
    list->FUN_002234b8(MtProperty(this, "Free3", &mFree.mFree3));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "UniqueIDTable", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "UniqueID", MtProperty::TYPE_U32, &cGeometryJointGroup::getUniqueID,
                                  &cGeometryJointGroup::setUniqueID, 0, &cGeometryJointGroup::FUN_00139a2c,
                                  &cGeometryJointGroup::FUN_00139a34));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    cCollisionNode::vf10(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGeometryJointGroup::vf70(const cGeometryJointGroup* source, bool copyShapes, bool copyFree, bool copyFreeObject) {
    bool other = !isA<cGeometryJointGroup>(source);
    if (other) {
        return;
    }
    cCollisionNode::vf38(source, true, false);
    unk64 = source->unk64;
    if (copyShapes) {
        u32 num = mGeometryArray.mLength;
        for (u32 i = 0; i < num; i++) {
            cGeometryJoint* from =
                static_cast<cGeometryJoint*>(const_cast<cGeometryJointGroup*>(source)->FUN_00131a04(i));
            cGeometryJoint* to = static_cast<cGeometryJoint*>(FUN_00131a04(i));
            if (from) {
                if (!to) {
                    to = static_cast<cGeometryJoint*>(mpEditDTI->newInstance());
                }
                to->vf44(from, copyFree, copyFreeObject);
            }
        }
    }
    FUN_00139a34(source->mUniqueIDNum);
    for (u32 i = 0; i < mUniqueIDNum; i++) {
        setUniqueID(source->mUniqueIDNum <= i ? 0xffffffff : source->mpUniqueID[i], i);
    }
}

cGeometryJointGroup::cGeometryJointGroup(const MtDTI* geometryDTI) : cCollisionNode(geometryDTI) {
    mpFreeObject = 0;
    unk64 = 0;
    memset(&mFree, 0, sizeof(mFree));
    mID = 0xffffffff;
    mpUniqueID = 0;
    mUniqueIDNum = 0;
    mpMotionSequenceSupport = 0;
}

// 00139ee4. The original calls the destructor of cCollisionNode; here it is in place. It is compiled all the same,
// because the class's virtual table and getDTI come with it.
cGeometryJointGroup::~cGeometryJointGroup() {
    if (mpFreeObject) {
        delete mpFreeObject;
    }
    u32* table = mpUniqueID;
    if (table) {
        cObjectBase::DTI.FUN_008048e0()->memFree(table);
    }
    if (mpMotionSequenceSupport) {
        delete mpMotionSequenceSupport;
    }
}

bool cGeometryJointGroup::vf30() const {
    return mbActive;
}

MtObject* cGeometryJointGroup::getFreeObject() const {
    return mpFreeObject;
}

u32 cGeometryJointGroup::getUniqueID(u32 index) {
    return mpUniqueID[index];
}

void cGeometryJointGroup::setUniqueID(u32 id, u32 index) {
    if (mUniqueIDNum > index) {
        mpUniqueID[index] = id;
    }
}

u32 cGeometryJointGroup::FUN_00139a2c() {
    return mUniqueIDNum;
}

void cGeometryJointGroup::FUN_00139a34(u32 number) {
    if (mUniqueIDNum != number) {
        u32* old = mpUniqueID;
        if (old) {
            cObjectBase::DTI.FUN_008048e0()->memFree(old);
            mpUniqueID = 0;
        }
        u32 size = number * sizeof(u32);
        mpUniqueID = static_cast<u32*>(cObjectBase::DTI.FUN_008048e0()->memAlloc(size, 16));
        mUniqueIDNum = number;
    }
}

cCollisionNodeGroup::~cCollisionNodeGroup() {
    mGroupNodeArray.release();
}

MT_ALIGNED_NEW(cCollisionNodeGroup)

} // namespace nCollision
