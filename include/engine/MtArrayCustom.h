#ifndef ENGINE_MT_ARRAY_CUSTOM_H
#define ENGINE_MT_ARRAY_CUSTOM_H

#include "engine/MtArray.h"
#include "engine/MtCollisionUtil.h"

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

    // Sets the class of the elements, which the array then deletes. The name is ours.
    void setElementType(MtDTI* type) {
        mAutoDelete = true;
        if (!unk14) {
            unk14 = new (16) MtDtiObject;
        }
        unk14->unk04 = type;
        unk18 = true;
    }

    MtDtiObject* unk14; // the class of the elements, deleted with the array
    bool unk18;         // whether that is set
};

} // namespace MtCollisionUtil

#endif
