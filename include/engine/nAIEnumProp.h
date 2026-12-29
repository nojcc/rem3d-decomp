#ifndef ENGINE_N_AI_ENUM_PROP_H
#define ENGINE_N_AI_ENUM_PROP_H

#include "engine/MtString.h"

namespace nAI {

// A property whose value is chosen by name from an enumeration. The names of the members are the property names.
class EnumProp : public MtObject {
    MT_CLASS(EnumProp)

    EnumProp() : mValue(0), mName(""), mEnumName("") {
    }
    virtual ~EnumProp();
    virtual void vf10(MtPropertyList* list);

    // Sets mValue to the value that the enumeration mEnumName gives for mName, or to 0.
    void FUN_00466ad0();

    s32 mValue;
    MtString mName;
    MtString mEnumName; // the class of the enumeration
};

} // namespace nAI

#endif
