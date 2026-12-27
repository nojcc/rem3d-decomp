#ifndef ENGINE_MT_ARRAY_H
#define ENGINE_MT_ARRAY_H

#include "engine/MtObject.h"
#include <string.h>

class MtArray : public MtObject {
    MT_CLASS(MtArray)

    virtual void vf10(MtPropertyList* list);

    MtArray() : mLength(0), unk08(0) {
        mpArray = 0;
        mAutoDelete = true;
    }
    explicit MtArray(bool autoDelete) : mLength(0), unk08(0), mAutoDelete(autoDelete) {
        mpArray = 0;
    }
    virtual ~MtArray() {
        if (mAutoDelete) {
            deleteAll();
        }
        release();
    }
    // Deletes the elements and frees the list. The inline functions here have no address: their
    // names are ours.
    void deleteAll() {
        for (u32 i = 0; i < mLength; i++) {
            if (mpArray[i]) {
                delete mpArray[i];
            }
        }
        release();
    }
    // Frees the list without deleting the elements.
    void release() {
        if (mpArray) {
            DTI.getAllocator()->free(mpArray);
        }
        mpArray = 0;
        unk08 = 0;
        mLength = 0;
    }
    // Adds element at the end, making room for 16 more when the list is full.
    void push(MtObject* element) {
        if (mLength < unk08) {
            mpArray[mLength++] = element;
        } else {
            reserve(unk08 + 16);
            mpArray[mLength++] = element;
        }
    }
    // Moves the elements to an array with room for num of them.
    void reserve(u32 num) {
        MtObject** array = static_cast<MtObject**>(DTI.getAllocator()->alloc(num * sizeof(MtObject*), 16));
        memset(array, 0, num * sizeof(MtObject*));
        memcpy(array, mpArray, mLength * sizeof(MtObject*));
        DTI.getAllocator()->free(mpArray);
        mpArray = array;
        unk08 = num;
    }
    // Takes out the element at index, deleting it if the array owns its elements.
    void FUN_0064dab0(s32 index);

    u32 mLength;
    u32 unk08;
    bool mAutoDelete;
    MtObject** mpArray;
};

#endif
