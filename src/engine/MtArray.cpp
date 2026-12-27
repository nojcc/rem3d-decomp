#include "engine/MtArray.h"

void MtArray::FUN_0064dab0(s32 index) {
    if (mAutoDelete && mpArray[index]) {
        delete mpArray[index];
    }
    for (u32 i = index + 1; (s32)i < (s32)mLength; i++) {
        mpArray[i - 1] = mpArray[i];
    }
    mLength--;
}
