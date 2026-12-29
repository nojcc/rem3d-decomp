#ifndef ENGINE_C_GUI_VARIABLE_H
#define ENGINE_C_GUI_VARIABLE_H

#include "engine/MtPropertyList.h"

// A value of a GUI layout that has an id.
class cGUIVariable : public MtObject {
    MT_CLASS(cGUIVariable)

    cGUIVariable() : mId(0xffffffff), unk08(0) {
    }
    virtual void vf10(MtPropertyList* list);
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf18(MtPropertyList* list);
    virtual void vf1C();
    virtual void vf20();

    u32 mId;
    u16 unk08;
};

inline void cGUIVariable::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Id", &mId, MtProperty::ATTR_READ_ONLY));
}

// The members' names are the property labels with m in front.
class cGUIVarInt : public cGUIVariable {
    MT_CLASS(cGUIVarInt)

    cGUIVarInt() : mValue(0), mOldValue(0), mInitValue(0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list); // adds the events

    // The properties' accessors: the link order rules out names such as getValue.
    s32 FUN_006b6258() const; // Value
    void FUN_00130bbc(s32 value);
    s32 FUN_006b62cc() const;     // OldValue
    void FUN_00130bd4(s32 value); // empty
    s32 FUN_006b62d4() const;     // InitValue
    void FUN_00130bd8(s32 value);
    s32 increment();
    s32 decrement();

    s32 mValue;
    s32 mOldValue; // the value before the last change
    s32 mInitValue;
};

// The members' names are the property labels with m in front.
class cGUIVarFloat : public cGUIVariable {
    MT_CLASS(cGUIVarFloat)

    cGUIVarFloat() : mValue(0.0f), mOldValue(0.0f), mInitValue(0.0f) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list); // adds nothing

    // The properties' accessors: the link order rules out names such as getValue.
    f32 FUN_006c0638() const; // Value
    void FUN_001f0320(f32 value);
    f32 FUN_006c06b4() const;     // OldValue
    void FUN_001f033c(f32 value); // empty
    f32 FUN_006c06bc() const;     // InitValue
    void FUN_001f0340(f32 value);

    f32 mValue;
    f32 mOldValue;
    f32 mInitValue;
};

#endif
