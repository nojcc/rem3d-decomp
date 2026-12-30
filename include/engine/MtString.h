#ifndef ENGINE_MT_STRING_H
#define ENGINE_MT_STRING_H

#include "engine/MtObject.h"
#include "engine/Unk00804524.h"
#include <string.h>

extern MtAllocator* DAT_008be710; // Probably the strings' allocator

// Decrements a count atomically and returns it.
s32 FUN_00804508(s32* count);

// Probably a string shared between its copies. Its functions have no address: the names of the class, of its
// members and of its functions are ours.
class MtString {
  public:
    struct Data {
        s32 mRefCount;
        u32 mLength;
        char mStr[1];
    };

    MtString() : mpData(0) {
    }
    MtString(const char* str) {
        assign(str);
    }
    ~MtString() {
        release();
    }

    MtString& operator=(const char* str) {
        release();
        u32 length = strlen(str);
        if (length == 0) {
            mpData = 0;
        } else {
            mpData = static_cast<Data*>(DAT_008be710->memAlloc(length + 12, 16));
            mpData->mRefCount = 1;
            mpData->mLength = length;
            strcpy(mpData->mStr, str);
        }
        return *this;
    }

    MtString& operator=(const MtString& other) {
        if (this != &other) {
            release();
            mpData = other.mpData;
            if (mpData) {
                FUN_00804524(&mpData->mRefCount);
            }
        }
        return *this;
    }

    // The characters, or an empty string.
    const char* c_str() const {
        return mpData ? mpData->mStr : "";
    }

    // Whether there are any characters. The name is ours.
    bool hasText() const {
        return mpData && mpData->mLength;
    }

    // Probably formats the string as printf does.
    MtString& FUN_0066e700(const char* format, ...);

    // Assigns, and takes a null pointer too: the body of FUN_0066e958, for a file that has it inline. Defining that
    // function here inlines it in the constructors of cAIFSMNode and rAIFSM, which call it. The name is ours.
    void set(const char* str) {
        release();
        assign(str);
    }
    // Assigns, and takes a null pointer too. The original keeps it out of line where a file assigns often.
    void FUN_0066e958(const char* str);
    // Probably appends.
    void FUN_0066ea0c(const char* str);
    // The name is ours.
    bool equals(const char* str) const {
        return (mpData ? strcmp(str, mpData->mStr) : strcmp(str, "")) == 0;
    }

    Data* mpData;

  private:
    void release() {
        if (mpData && FUN_00804508(&mpData->mRefCount) == 0) {
            DAT_008be710->memFree(mpData);
        }
    }
    // The body of the constructor.
    void assign(const char* str) {
        if (str) {
            u32 length = strlen(str);
            if (length != 0) {
                mpData = static_cast<Data*>(DAT_008be710->memAlloc(length + 12, 16));
                mpData->mRefCount = 1;
                mpData->mLength = length;
                strcpy(mpData->mStr, str);
                return;
            }
        }
        mpData = 0;
    }
};

#endif
