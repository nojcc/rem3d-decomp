#ifndef ENGINE_MT_ARRAY_H
#define ENGINE_MT_ARRAY_H

#include "engine/MtObject.h"

class MtArray : public MtObject {
    MT_CLASS(MtArray)

    virtual void vf10(MtPropertyList* list);

    MtArray() : mLength(0), unk08(0) {
        mpArray = 0;
        mAutoDelete = true;
    }
    // Takes out the element at index, deleting it if the array owns its elements.
    void FUN_0064dab0(s32 index);

    u32 mLength;
    u32 unk08;
    bool mAutoDelete;
    MtObject** mpArray;
};

#endif
