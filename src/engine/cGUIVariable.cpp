#include "engine/cGUIVariable.h"

void cGUIVarInt::vf10(MtPropertyList* list) {
    cGUIVariable::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Value", MtProperty::TYPE_S32, &cGUIVarInt::FUN_006b6258, &cGUIVarInt::FUN_00130bbc));
    list->FUN_002234b8(MtProperty(this, "OldValue", MtProperty::TYPE_S32, &cGUIVarInt::FUN_006b62cc,
                                  &cGUIVarInt::FUN_00130bd4, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "InitValue", MtProperty::TYPE_S32, &cGUIVarInt::FUN_006b62d4, &cGUIVarInt::FUN_00130bd8));
}

// Two instructions are in the other order.
#ifdef NON_MATCHING
void cGUIVarInt::vf18(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "increment", reinterpret_cast<MtProperty::Func>(&cGUIVarInt::increment),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "decrement", reinterpret_cast<MtProperty::Func>(&cGUIVarInt::decrement),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}
#endif

void cGUIVarInt::FUN_00130bbc(s32 value) {
    if (mValue != value) {
        mOldValue = mValue;
        mValue = value;
    }
}

void cGUIVarInt::FUN_00130bd4(s32 value) {
}

void cGUIVarInt::FUN_00130bd8(s32 value) {
    mInitValue = value;
}

s32 cGUIVarInt::decrement() {
    FUN_00130bbc(mValue - 1);
    return mValue;
}

s32 cGUIVarInt::increment() {
    FUN_00130bbc(mValue + 1);
    return mValue;
}

void cGUIVarFloat::vf10(MtPropertyList* list) {
    cGUIVariable::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Value", MtProperty::TYPE_F32, &cGUIVarFloat::FUN_006c0638, &cGUIVarFloat::FUN_001f0320));
    list->FUN_002234b8(MtProperty(this, "OldValue", MtProperty::TYPE_F32, &cGUIVarFloat::FUN_006c06b4,
                                  &cGUIVarFloat::FUN_001f033c, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "InitValue", MtProperty::TYPE_F32, &cGUIVarFloat::FUN_006c06bc, &cGUIVarFloat::FUN_001f0340));
}

void cGUIVarFloat::FUN_001f0320(f32 value) {
    if (mValue != value) {
        mOldValue = mValue;
        mValue = value;
    }
}

void cGUIVarFloat::FUN_001f033c(f32 value) {
}

void cGUIVarFloat::FUN_001f0340(f32 value) {
    mInitValue = value;
}

void cGUIVarFloat::vf18(MtPropertyList* list) {
}

MT_NEW_INSTANCE(cGUIVarInt)

MT_NEW_INSTANCE(cGUIVarFloat)

MtObject* cGUIVariable::MyDTI::newInstance() const {
    return 0;
}

s32 cGUIVarInt::FUN_006b6258() const {
    return mValue;
}

s32 cGUIVarInt::FUN_006b62cc() const {
    return mOldValue;
}

s32 cGUIVarInt::FUN_006b62d4() const {
    return mInitValue;
}

f32 cGUIVarFloat::FUN_006c0638() const {
    return mValue;
}

f32 cGUIVarFloat::FUN_006c06b4() const {
    return mOldValue;
}

f32 cGUIVarFloat::FUN_006c06bc() const {
    return mInitValue;
}
