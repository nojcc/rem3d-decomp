#ifndef ENGINE_MT_ARRAY_CUSTOM_H
#define ENGINE_MT_ARRAY_CUSTOM_H

#include "engine/MtArray.h"

namespace MtCollisionUtil {

// An MtArray with two members more.
class MtArrayCustom : public MtArray {
    MT_CLASS(MtArrayCustom)

    MtArrayCustom() : MtArray(false), unk14(0), unk18(false) {
    }
    virtual ~MtArrayCustom();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtObject* element, u32 index); // sets an element
    virtual MtObject* vf1C(u32 index);               // an element

    MtObject* unk14; // deleted with the array
    bool unk18;
};

} // namespace MtCollisionUtil

#endif
