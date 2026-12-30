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
    // An empty list with room for num elements.
    MtArray(u32 num, bool autoDelete) : mLength(0), unk08(num), mAutoDelete(autoDelete) {
        mpArray = static_cast<MtObject**>(DTI.FUN_008048e0()->memAlloc(num * sizeof(MtObject*), 16));
        memset(mpArray, 0, num * sizeof(MtObject*));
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
            DTI.FUN_008048e0()->memFree(mpArray);
        }
        mpArray = 0;
        unk08 = 0;
        mLength = 0;
    }
    // The element at index, or null past the end. It has no address: the name is ours.
    MtObject* get(u32 index) const {
        if (index >= mLength) {
            return 0;
        }
        MtObject* element = mpArray[index];
        if (!element) {
            return 0;
        }
        return element;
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
        MtObject** array = static_cast<MtObject**>(DTI.FUN_008048e0()->memAlloc(num * sizeof(MtObject*), 16));
        memset(array, 0, num * sizeof(MtObject*));
        memcpy(array, mpArray, mLength * sizeof(MtObject*));
        DTI.FUN_008048e0()->memFree(mpArray);
        mpArray = array;
        unk08 = num;
    }
    // Puts element at the end, as push does, out of line.
    void FUN_0064d7a4(MtObject* element);
    // Takes out the element at index, deleting it if the array owns its elements.
    void FUN_0064dab0(s32 index);
    // Takes out the element at index as FUN_0064dab0 does, inline.
    void erase(s32 index) {
        if (mAutoDelete && mpArray[index]) {
            delete mpArray[index];
        }
        for (u32 i = index + 1; (s32)i < (s32)mLength; i++) {
            mpArray[i - 1] = mpArray[i];
        }
        mLength--;
    }
    // Takes out the first element that is object, deleting it if the array owns its elements.
    void eraseElement(MtObject* object) {
        for (u32 i = 0; i < mLength; i++) {
            if (mpArray[i] == object) {
                if (mAutoDelete && object) {
                    delete object;
                }
                for (u32 j = i + 1; j < mLength; j++) {
                    mpArray[j - 1] = mpArray[j];
                }
                mLength--;
                break;
            }
        }
    }
    // Sets the length: new entries are empty, and those past the new length are taken out.
    void resize(u32 num) {
        if (unk08 < num) {
            reserve(num);
        }
        if (mLength < num) {
            for (u32 i = mLength; i < num; i++) {
                mpArray[i] = 0;
            }
            mLength = num;
        } else {
            while (mLength > num) {
                s32 last = mLength - 1;
                erase(last);
            }
        }
    }

    u32 mLength;
    u32 unk08;
    bool mAutoDelete;
    MtObject** mpArray;
};

#endif
