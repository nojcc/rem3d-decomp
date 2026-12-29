#include "engine/MtMath.h"
#include "engine/cGUIInstAnimControl.h"
#include "engine/cGUIInstAnimVariable.h"
#include "engine/cGUIInstAnimation.h"
#include "engine/cGUIInstNull.h"
#include "engine/cGUIInstRoot.h"
#include "engine/cGUIVariable.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk006f0944.h"
#include "engine/Unk0046b3d0.h"

// The original pushes lr alone: it knows the stack needs of cGUIInstance's constructor, which does not match yet.
#ifdef NON_MATCHING
cGUIInstRoot::cGUIInstRoot() {
    mFlag |= 8;
}
#endif

void cGUIInstRoot::vf38(const MtMatrix& matrix, const s32* rect) {
    if (mFlag & FLAG_DIRTY) {
        mMatrix = matrix;
    }
}

void cGUIInstRoot::vf28(f32 delta) {
}

void cGUIInstRoot::vf30(Unk0046b3d0* context) {
}

// The name is ours: the scale a member takes, at least FLT_EPSILON while flag 20 is set.
static inline f32 limitScale(f32 scale, u32 limited) {
    if (limited && scale < FLT_EPSILON) {
        scale = FLT_EPSILON;
    }
    return scale;
}

// The name is ours: the smaller of two values.
static inline f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

MtObject* cGUIInstance::MyDTI::newInstance() const {
    return 0;
}

// Close: the original holds the identity matrix in r2 and its destination in r1; here they are the other way round.
#ifdef NON_MATCHING
cGUIInstance::cGUIInstance()
    : unk48(0), unk4C(0), mId(-1), unk54(-1), mFlag(0x30003), mPriority(0), unk60(15), unk62(0), unk64(0), mpChild(0),
      mpNext(0), mpParent(0) {
    mMatrix = MtMatrix::identity();
    mFlag |= 0x100;
}
#endif

void cGUIInstance::vf18() {
}

void cGUIInstance::vf1C(MtPropertyList* list) {
}

void cGUIInstance::vf2C(Unk0046b3d0* context) {
}

void cGUIInstance::vf34(Unk0046b3d0* context) {
}

void cGUIInstance::vf48(const void* data) {
}

void cGUIInstance::vf4C(cGUIInstance* other) {
}

void* cGUIInstance::vf40(u32 size) {
    return DTI.getAllocator()->memAlloc(size, 16);
}

void cGUIInstance::vf44(void* p) {
    operator delete(p);
}

void cGUIInstance::vf20() {
    mFlag |= FLAG_DIRTY;
    if (mpParent) {
        mpParent->mFlag |= 0x20000;
    }
    cGUIObject::Unk60* entry = reinterpret_cast<cGUIObject::Unk60*>(unk64);
    MtPropertyList list;
    vf10(&list);
    for (u32 i = 0; i < unk62; i++, entry++) {
        entry->FUN_004697f8(&list);
    }
}

bool cGUIInstance::FUN_006c062c() const {
    return mFlag & 1;
}

void cGUIInstance::FUN_001ef210(bool value) {
    if (value) {
        mFlag |= 1;
    } else {
        mFlag &= ~1;
    }
}

bool cGUIInstance::FUN_006c0604() const {
    return (mFlag & 2) != 0;
}

void cGUIInstance::FUN_001eff4c(bool value) {
    if (value) {
        mFlag |= 2;
    } else {
        mFlag &= ~2;
    }
}

bool cGUIInstance::FUN_006bfc68() const {
    return (mFlag & 4) != 0;
}

void cGUIInstance::FUN_001ef9a4(bool value) {
    if (value) {
        mFlag |= 4;
    } else {
        mFlag &= ~4;
    }
}

// The image has no copy of these two; the walks clear the bits through calls like the other setters. Names are ours.
inline void cGUIInstance::setVisited(bool value) {
    if (value) {
        mFlag |= 0x80000;
    } else {
        mFlag &= ~0x80000;
    }
}

inline void cGUIInstance::setDirty(bool value) {
    if (value) {
        mFlag |= FLAG_DIRTY;
    } else {
        mFlag &= ~FLAG_DIRTY;
    }
}

bool cGUIInstance::FUN_006c061c() const {
    return (mFlag & 8) != 0;
}

bool cGUIInstance::FUN_006bfc58() const {
    return (mFlag & 0x100) != 0;
}

void cGUIInstance::FUN_001ef48c(bool value) {
    if (value) {
        mFlag |= 0x100;
    } else {
        mFlag &= ~0x100;
    }
}

bool cGUIInstance::FUN_006bfc48() const {
    return (mFlag & 0x200) != 0;
}

void cGUIInstance::FUN_001ef474(bool value) {
    if (value) {
        mFlag |= 0x200;
    } else {
        mFlag &= ~0x200;
    }
}

u32 cGUIInstance::FUN_006bfc40() const {
    return mPriority;
}

void cGUIInstance::FUN_001ef40c(u32 value) {
    if (mPriority != value) {
        mPriority = value < 0xffff ? value : 0xffff;
        if (mpParent) {
            mpParent->mFlag |= 0x20000;
        }
    }
}

void cGUIInstance::FUN_001ef444() {
    for (cGUIInstance* child = mpChild; child; child = child->mpNext) {
        child->mpParent = this;
        child->FUN_001ef444();
    }
}

cGUIInstance* cGUIInstance::FUN_001ef9bc(u32 id) {
    if (mId == id) {
        return this;
    }
    for (cGUIInstance* child = mpChild; child; child = child->mpNext) {
        cGUIInstance* found = child->FUN_001ef9bc(id);
        if (found) {
            return found;
        }
    }
    return 0;
}

void cGUIInstance::FUN_001eff64(cGUIInstance* child) {
    if (child) {
        child->mpParent = this;
    }
    if (!mpChild) {
        mpChild = child;
        return;
    }
    cGUIInstance* last = mpChild;
    while (cGUIInstance* next = last->mpNext) {
        last = next;
    }
    last->mpNext = child;
}

// Close: the original tests bit 19 with a shift before it reads the child, and here it is a plain test. The same
// difference is in the walk after this one.
#ifdef NON_MATCHING
void cGUIInstance::FUN_001efe7c(f32 delta) {
    cGUIInstance* instance = this;
    bool done = false; // whether its children have had their turn
    do {
        if (!done) {
            if (instance->FUN_006c061c() && instance->FUN_006c0604()) {
                instance->vf28(delta);
                instance->setVisited(true);
            }
            if (instance->isVisited() && instance->mpChild) {
                instance = instance->mpChild;
                continue;
            }
        }
        if (instance->mpNext) {
            done = false;
            instance->setVisited(false);
            instance = instance->mpNext;
        } else {
            instance->setVisited(false);
            instance = instance->mpParent;
            if (!instance) {
                break;
            }
            done = true;
        }
    } while (instance != this);
    setVisited(false);
}
#endif

// The original calls vf38 in two places.
#ifdef NON_MATCHING
void cGUIInstance::FUN_001ef4a4(const MtMatrix& matrix, const s32* rect) {
    cGUIInstance* instance = this;
    cGUIInstance* parent = mpParent;
    bool done = false;
    do {
        if (!done) {
            if (parent && (parent->mFlag & FLAG_DIRTY)) {
                instance->setDirty(true);
            }
            if (instance->mFlag & 8) {
                if (parent) {
                    instance->vf38(parent->mMatrix, rect);
                } else {
                    instance->vf38(matrix, rect);
                }
                instance->setVisited(true);
            }
            if (instance->isVisited() && instance->mpChild) {
                parent = instance;
                instance = instance->mpChild;
                continue;
            }
        }
        if (instance->mpNext) {
            done = false;
            if (instance->isVisited()) {
                instance->setDirty(false);
                instance->setVisited(false);
            }
            instance = instance->mpNext;
        } else {
            if (instance->isVisited()) {
                instance->setDirty(false);
                instance->setVisited(false);
            }
            instance = instance->mpParent;
            if (!instance) {
                break;
            }
            parent = instance->mpParent;
            done = true;
        }
    } while (instance != this);
    setVisited(false);
    setDirty(false);
}
#endif

// Not placed: the constants of both property lists are part of one table with those of functions not written yet.
// cGUIInstance's words differ only in four offsets into it.
#ifdef NON_MATCHING
void cGUIInstance::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Instance Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mId", &mId, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Visible", MtProperty::TYPE_BOOL, &cGUIInstance::FUN_006c062c, &cGUIInstance::FUN_001ef210));
    list->FUN_002234b8(
        MtProperty(this, "DrawUpper", MtProperty::TYPE_BOOL, &cGUIInstance::FUN_006bfc58, &cGUIInstance::FUN_001ef48c));
    list->FUN_002234b8(
        MtProperty(this, "DrawLower", MtProperty::TYPE_BOOL, &cGUIInstance::FUN_006bfc48, &cGUIInstance::FUN_001ef474));
    list->FUN_002234b8(
        MtProperty(this, "Play", MtProperty::TYPE_BOOL, &cGUIInstance::FUN_006c0604, &cGUIInstance::FUN_001eff4c));
    list->FUN_002234b8(MtProperty(this, "Mouse Reaction", MtProperty::TYPE_BOOL, &cGUIInstance::FUN_006bfc68,
                                  &cGUIInstance::FUN_001ef9a4));
    list->FUN_002234b8(
        MtProperty(this, "Priority", MtProperty::TYPE_U32, &cGUIInstance::FUN_006bfc40, &cGUIInstance::FUN_001ef40c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

// Close: the class test is branched differently, and the registers around it.
#ifdef NON_MATCHING
void cGUIInstNull::vf10(MtPropertyList* list) {
    cGUIInstance::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Null Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    bool kind = DTI.isKindOf(*getDTI());
    if (kind) {
        list->FUN_002234b8(
            MtProperty(this, "DrawPass", MtProperty::TYPE_U32, &cGUIInstNull::getDrawPass, &cGUIInstNull::setDrawPass));
        list->FUN_002234b8(MtProperty(this, "DepthState", MtProperty::TYPE_U32, &cGUIInstNull::getDepthState,
                                      &cGUIInstNull::setDepthState));
    }
    list->FUN_002234b8(
        MtProperty(this, "Alignment", MtProperty::TYPE_U32, &cGUIInstNull::getAlignment, &cGUIInstNull::setAlignment));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Position", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "PosX", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfa44, &cGUIInstNull::FUN_001ed47c));
    list->FUN_002234b8(
        MtProperty(this, "PosY", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfa4c, &cGUIInstNull::FUN_001ed4a0));
    list->FUN_002234b8(
        MtProperty(this, "PosZ", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfa54, &cGUIInstNull::FUN_001ed4c4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Scale", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "SclX", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfb34, &cGUIInstNull::FUN_001ee0cc));
    list->FUN_002234b8(
        MtProperty(this, "SclY", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfb3c, &cGUIInstNull::FUN_001ee10c));
    list->FUN_002234b8(
        MtProperty(this, "SclZ", MtProperty::TYPE_F32, &cGUIInstNull::FUN_006bfb44, &cGUIInstNull::FUN_001ee14c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Rotation ", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "RotationX", MtProperty::TYPE_F32, &cGUIInstNull::getRotationX, &cGUIInstNull::setRotationX));
    list->FUN_002234b8(
        MtProperty(this, "RotationY", MtProperty::TYPE_F32, &cGUIInstNull::getRotationY, &cGUIInstNull::setRotationY));
    list->FUN_002234b8(
        MtProperty(this, "RotationZ", MtProperty::TYPE_F32, &cGUIInstNull::getRotationZ, &cGUIInstNull::setRotationZ));
    list->FUN_002234b8(
        MtProperty(this, "Rotation", MtProperty::TYPE_F32, &cGUIInstNull::getRotationZ, &cGUIInstNull::setRotationZ));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "ColorControl Property", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ColorControl", MtProperty::TYPE_U32, &cGUIInstNull::getColorControl,
                                  &cGUIInstNull::setColorControl));
    list->FUN_002234b8(MtProperty(this, "ColorScale", MtProperty::TYPE_VECTOR4, &cGUIInstNull::getColorScale,
                                  &cGUIInstNull::setColorScale));
    list->FUN_002234b8(MtProperty(this, "AmbientColor", MtProperty::TYPE_COLOR, &cGUIInstNull::getAmbientColor,
                                  &cGUIInstNull::setAmbientColor));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGUIInstNull::setDrawPass(u32 pass) {
    mDrawPass = pass;
}

void cGUIInstNull::FUN_001ed28c(const MtVector4& pos) {
    if (mPos != pos) {
        mPos = pos;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setAlignment(u32 alignment) {
    if (mAlignment != alignment) {
        mAlignment = alignment;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::vf30(Unk0046b3d0* context) {
    FUN_001ed338(context);
}

#ifdef NON_MATCHING
void cGUIInstNull::FUN_001ed338(Unk0046b3d0* context) {
    u32 pass = mDrawPass;
    if (pass != context->mDrawPass) {
        switch (pass) {
            case 1:
                context->unk2C = 2;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
            case 2:
                context->unk2C = 12;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
            case 3:
                context->unk2C = 6;
                context->unk04->FUN_0048d374(context->unk2C);
                break;
        }
        context->mDrawPass = pass;
    }
    if (mFlag & FLAG_20) {
        return;
    }
    u32 depth = mDepthState;
    if (depth == 0 || depth >= 5) {
        return;
    }
    context->mDepthState = depth;
    Unk0048d374* device = context->unk04;
    u32 state = device->unk228[DAT_008bfddc[context->mDepthState][context->unk08_16] & 0xfff];
    u8 ref = context->unk18_18 + context->unk18_2;
    if (device->unk17C != state || device->unk174_0 != ref) {
        device->unk17C = state;
        device->unk174_0 = ref;
        device->unk174_30 = 1;
    }
}
#endif

void cGUIInstNull::FUN_001ed47c(f32 x) {
    if (mPos.x != x) {
        mPos.x = x;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ed4a0(f32 y) {
    if (mPos.y != y) {
        mPos.y = y;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ed4c4(f32 z) {
    if (mPos.z != z) {
        mPos.z = z;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationX(f32 degrees) {
    f32 old = mRotation.x;
    f32 x = degrees * MT_DEG_TO_RAD;
    if (old != x) {
        mRotation.x = x;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationY(f32 degrees) {
    f32 old = mRotation.y;
    f32 y = degrees * MT_DEG_TO_RAD;
    if (old != y) {
        mRotation.y = y;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setRotationZ(f32 degrees) {
    f32 old = mRotation.z;
    f32 z = degrees * MT_DEG_TO_RAD;
    if (old != z) {
        mRotation.z = z;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::setColorScale(const MtVector4& scale) {
    mColorScale.x = smaller(scale.x, 2.0f);
    mColorScale.y = smaller(scale.y, 2.0f);
    mColorScale.z = smaller(scale.z, 2.0f);
    mColorScale.w = smaller(scale.w, 2.0f);
}

void cGUIInstNull::setDepthState(u32 state) {
    mDepthState = state;
}

void cGUIInstNull::setAmbientColor(const MtColor& color) {
    mAmbientColor = color;
}

void cGUIInstNull::setColorControl(u32 control) {
    if (mColorControl != control) {
        mColorControl = control;
    }
}

void cGUIInstNull::vf28(f32 delta) {
}

u32 cGUIInstNull::getColorControl() const {
    return mColorControl;
}

void cGUIInstNull::vf34(Unk0046b3d0* context) {
    switch (mColorControl) {
        case 0:
            context->FUN_0046b3d0();
            break;
    }
}

void cGUIInstNull::vf2C(Unk0046b3d0* context) {
    switch (mColorControl) {
        case 0: {
            MtColor color = mAmbientColor;
            context->FUN_0046b5e8(mColorScale,
                                  MtVector4((color.rgba & 0xff) / 255.0f, ((color.rgba >> 8) & 0xff) / 255.0f,
                                            ((color.rgba >> 16) & 0xff) / 255.0f, (color.rgba >> 24) / 255.0f));
            break;
        }
    }
}

void cGUIInstNull::FUN_001ee0cc(f32 x) {
    if (mScale.x != x) {
        mScale.x = limitScale(x, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ee10c(f32 y) {
    if (mScale.y != y) {
        mScale.y = limitScale(y, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstNull::FUN_001ee14c(f32 z) {
    if (mScale.z != z) {
        mScale.z = limitScale(z, (mFlag & FLAG_20) >> 20);
        mFlag |= FLAG_DIRTY;
    }
}

#ifdef NON_MATCHING
cGUIInstNull::cGUIInstNull()
    : mDrawPass(0), mDepthState(0), mAlignment(0), mColorControl(2), mAmbientColor(0, 0, 0, 0) {
    mColorScale = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mPos = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mScale = MtVector3(1.0f, 1.0f, 1.0f);
    mRotation = MtVector3(0.0f, 0.0f, 0.0f);
}
#endif

cGUIInstNull::~cGUIInstNull() {
}

u32 cGUIInstNull::getDrawPass() const {
    return mDrawPass;
}

u32 cGUIInstNull::getAlignment() const {
    return mAlignment;
}

f32 cGUIInstNull::FUN_006bfa44() const {
    return mPos.x;
}

f32 cGUIInstNull::FUN_006bfa4c() const {
    return mPos.y;
}

f32 cGUIInstNull::FUN_006bfa54() const {
    return mPos.z;
}

f32 cGUIInstNull::getRotationX() const {
    return mRotation.x * MT_RAD_TO_DEG;
}

f32 cGUIInstNull::getRotationY() const {
    return mRotation.y * MT_RAD_TO_DEG;
}

f32 cGUIInstNull::getRotationZ() const {
    return mRotation.z * MT_RAD_TO_DEG;
}

MtVector4 cGUIInstNull::getColorScale() const {
    return mColorScale;
}

u32 cGUIInstNull::getDepthState() const {
    return mDepthState;
}

MtColor cGUIInstNull::getAmbientColor() const {
    return mAmbientColor;
}

MT_NEW_INSTANCE(cGUIInstNull)

f32 cGUIInstNull::FUN_006bfb34() const {
    return mScale.x;
}

f32 cGUIInstNull::FUN_006bfb3c() const {
    return mScale.y;
}

f32 cGUIInstNull::FUN_006bfb44() const {
    return mScale.z;
}

static inline bool isMatrixChanged(const cGUIObject* object) {
    return (object->mFlag & cGUIObject::FLAG_MATRIX_CHANGED) != 0;
}

MT_NEW_INSTANCE(cGUIInstAnimation)

cGUIInstAnimation::~cGUIInstAnimation() {
    if (mpObject) {
        delete mpObject;
        mpObject = 0;
    }
    if (mpObjectList) {
        cGUIInstance::operator delete(mpObjectList);
        mpObjectList = 0;
    }
}

void cGUIInstAnimation::vf38(const MtMatrix& matrix, const s32* rect) {
    cGUIInstNull::vf38(matrix, rect);
    if (mpObject) {
        if (isDirty() || isMatrixChanged(mpObject)) {
            mpObject->mFlag &= ~cGUIObject::FLAG_MATRIX_CHANGED;
            if (mFlag & FLAG_20) {
                switch (mBillboard) {
                    case 0:
                        mpObject->FUN_0012f968(mMatrix, isDirty());
                        break;
                    case 1:
                    case 2:
                        mpObject->FUN_0012f968(MtMatrix::identity(), isDirty());
                        break;
                }
            } else {
                mpObject->FUN_0012f968(mMatrix, isDirty());
            }
        }
    }
}

void cGUIInstAnimation::FUN_00268770(f32 frame, bool force) {
    cGUIObject* object = mpObject;
    if (object) {
        mFrame = frame;
        FUN_00268f80(object, force, frame);
        mpObject->FUN_0013062c(0.0f);
        mFlag |= 2;
    }
}

void cGUIInstAnimation::FUN_002687fc(u32 mask) {
    mMask = mask;
}

void cGUIInstAnimation::FUN_00268814(u32 billboard) {
    if (mBillboard != billboard) {
        mBillboard = billboard;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstAnimation::FUN_00268848(s32 id) {
    if (mResourceId != id) {
        mResourceId = id;
        s32 animation = mAnimationId;
        FUN_00268b80(-1);
        FUN_00268b80(animation);
    }
}

cGUIObject* cGUIInstAnimation::FUN_00268f64(u32 id) {
    return mpObject ? mpObject->vf18(id) : 0;
}

void cGUIInstAnimation::FUN_00268f80(cGUIObject* object, bool force, f32 frame) {
    object->FUN_0012fe74(force, frame);
    if (!(object->mFlag & cGUIObject::FLAG_400000)) {
        for (cGUIObject* child = object->mpChild; child; child = child->mpNext) {
            FUN_00268f80(child, force, frame);
        }
    }
}

void cGUIInstAnimation::FUN_00268fe4(f32 frame, bool force) {
    cGUIObject* object = mpObject;
    if (object && mFrame != frame) {
        mFrame = frame;
        FUN_00268f80(object, force, frame);
    }
}

void cGUIInstAnimation::FUN_00269060() {
    FUN_00268fe4(0.0f, false);
}

void cGUIInstAnimation::vf20() {
    mFlag |= FLAG_DIRTY;
    if (mpParent) {
        mpParent->mFlag |= 0x20000;
    }
    cGUIObject::Unk60* entry = reinterpret_cast<cGUIObject::Unk60*>(unk64);
    {
        MtPropertyList list;
        vf10(&list);
        for (u32 i = 0; i < unk62; i++, entry++) {
            entry->FUN_004697f8(&list);
        }
    }
    mFrame = -1.0f;
    mStopFrame = -1.0f;
    if (mpObject) {
        mpObject->FUN_001305f0();
    }
}

void cGUIInstAnimation::vf28(f32 delta) {
    if (mpObject && (mpObject->mFlag & cGUIObject::FLAG_ANIMATION)) {
        f32 step = mSpeed * delta;
        mFrame = mFrame > 0.0f ? mFrame : 0.0f;
        if (mFrame < 65535.0f) {
            mFrame += step;
        }
        f32 stop = mStopFrame;
        if (stop > 0.0f && mFrame >= stop) {
            cGUIObject* object = mpObject;
            FUN_00268f80(object, false, stop);
            mpObject->FUN_0013062c(0.0f);
            mFlag &= ~2;
            mStopFrame = -1.0f;
        } else {
            mpObject->FUN_0013062c(step);
        }
    }
}

void cGUIInstAnimation::vf34(Unk0046b3d0* context) {
    switch (mMask) {
        case 1:
        case 2:
            context->FUN_0046aac0();
            return;
    }
    cGUIInstNull::vf34(context);
}

void cGUIInstAnimation::vf2C(Unk0046b3d0* context) {
    switch (mMask) {
        case 1:
        case 2:
            context->FUN_0046acc4();
            return;
    }
    cGUIInstNull::vf2C(context);
}

u32 cGUIInstAnimation::FUN_006cb38c() const {
    return mMask;
}

u32 cGUIInstAnimation::FUN_006cb398() const {
    return mBillboard;
}

u32 cGUIInstAnimation::FUN_006cb3a8() const {
    return mpObject ? mpObject->mFrameNum : 0;
}

s32 cGUIInstAnimation::FUN_006cb3bc() const {
    return mResourceId;
}

s32 cGUIInstAnimation::FUN_006cb3c4() const {
    return mAnimationId;
}

bool cGUIInstAnimation::FUN_006cb3cc() const {
    if (mpObject) {
        if (mStopFrame > 0.0f) {
            return !(mFrame < mStopFrame);
        }
        return !(mpObject->mFrameNum > mFrame);
    }
    return true;
}

MT_NEW_INSTANCE(cGUIInstAnimVariable)

// The words differ only in offsets into the table of member pointers that the file's property lists share.
#ifdef NON_MATCHING
void cGUIInstAnimVariable::vf10(MtPropertyList* list) {
    cGUIInstAnimation::vf10(list);
    list->FUN_002234b8(MtProperty(this, "AnimVariable Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Variable", MtProperty::TYPE_U32, &cGUIInstAnimVariable::FUN_006d3afc,
                                  &cGUIInstAnimVariable::vf58));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGUIInstAnimVariable::vf20() {
    mFlag |= FLAG_DIRTY;
    if (mpParent) {
        mpParent->mFlag |= 0x20000;
    }
    cGUIObject::Unk60* entry = reinterpret_cast<cGUIObject::Unk60*>(unk64);
    {
        MtPropertyList list;
        vf10(&list);
        for (u32 i = 0; i < unk62; i++, entry++) {
            entry->FUN_004697f8(&list);
        }
    }
    mFrame = -1.0f;
    mStopFrame = -1.0f;
    if (mpObject) {
        mpObject->FUN_001305f0();
    }
    FUN_00268fe4(-1.0f, false);
}

#ifdef NON_MATCHING
// Close: the frame and the zero are in each other's registers. The two calls of the value's getters are single
// loads in the original, which its linker put in their place.
void cGUIInstAnimVariable::vf28(f32 delta) {
    cGUIObject* object = mpObject;
    if (object && mpVariable) {
        f32 frame = 0.0f;
        bool isInt = mpVariable->getDTI()->isKindOf(cGUIVarInt::DTI);
        if (isInt) {
            frame = static_cast<f32>(static_cast<cGUIVarInt*>(mpVariable)->FUN_006b6258());
        } else {
            bool isFloat = mpVariable->getDTI()->isKindOf(cGUIVarFloat::DTI);
            if (isFloat) {
                frame = static_cast<cGUIVarFloat*>(mpVariable)->FUN_006c0638();
            }
        }
        if (frame < 0.0f) {
            frame = 0.0f;
        }
        if (mFrame != frame) {
            FUN_00268fe4(frame, false);
            object->FUN_0013062c(0.0f);
        }
    }
}
#endif

bool cGUIInstAnimVariable::FUN_006cb3cc() const {
    return true;
}

void cGUIInstAnimVariable::vf58(u32 id) {
    mVariableId = id;
    mpVariable = 0;
    if (unk48) {
        mpVariable = unk48->FUN_006f0944(id);
    }
}

u32 cGUIInstAnimVariable::FUN_006d3afc() const {
    return mVariableId;
}

MT_NEW_INSTANCE(cGUIInstAnimControl)

void cGUIInstAnimControl::vf10(MtPropertyList* list) {
    cGUIInstAnimVariable::vf10(list);
}

void cGUIInstAnimControl::vf48(const void* data) {
    const u32* words = static_cast<const u32*>(data);
    mSequenceCount = *words++;
    mpSequences = reinterpret_cast<Sequence*>(const_cast<u32*>(words));
}

void cGUIInstAnimControl::vf4C(cGUIInstance* other) {
    cGUIInstAnimControl* control = static_cast<cGUIInstAnimControl*>(other);
    control->mSequenceCount = mSequenceCount;
    control->mpSequences = mpSequences;
}

void cGUIInstAnimControl::FUN_00269060() {
    vf5C();
}

// The original calls cGUIInstAnimVariable::vf20, which is inlined here.
#ifdef NON_MATCHING
void cGUIInstAnimControl::vf20() {
    cGUIInstAnimVariable::vf20();
    mValue = -1;
}
#endif

// Close: the original tests the number again before the search's loop. It also calls cGUIInstAnimation::vf28,
// which is inlined here.
#ifdef NON_MATCHING
void cGUIInstAnimControl::vf28(f32 delta) {
    if (!mpVariable) {
        return;
    }
    s32 value = static_cast<cGUIVarInt*>(mpVariable)->mValue;
    if (mValue != value) {
        mValue = value;
        mpCurrent = findSequence(value);
        if (!mpCurrent) {
            return;
        }
        FUN_00268770(mpCurrent->mStartFrame, false);
    }
    if (mpCurrent) {
        f32 step = mSpeed * delta;
        f32 frame = mFrame + step;
        if (frame <= mpCurrent->mEndFrame) {
            // The step already has the speed in it, and vf28 applies the speed again: so does the original.
            cGUIInstAnimation::vf28(step);
        } else if (mpCurrent->mFlag & 1) {
            FUN_00268770(frame + mpCurrent->mStartFrame - mpCurrent->mEndFrame, false);
        } else {
            FUN_00268770(mpCurrent->mEndFrame, false);
            mpCurrent = 0;
        }
    }
}

void cGUIInstAnimControl::vf5C() {
    if (!mpCurrent) {
        mpCurrent = findSequence(mValue);
        if (!mpCurrent) {
            return;
        }
    }
    FUN_00268770(mpCurrent->mStartFrame, false);
}
#endif

bool cGUIInstAnimControl::FUN_006cb3cc() const {
    return !mpCurrent;
}
