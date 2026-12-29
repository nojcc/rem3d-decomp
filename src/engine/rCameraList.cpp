#include "engine/rCameraList.h"

MT_NEW_INSTANCE(rCameraList)

#ifdef NON_MATCHING
// 001cdb24. Five words off: two registers are swapped in the first loop.
bool rCameraList::vf2C(MtStream& stream) {
    u32 size = stream.vf48();
    mpHeader = static_cast<Header*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    stream.vf34(mpHeader, size);
    Header* header = mpHeader;
    if (header->mMagic != 0x4d434c || header->mVersion != 3) {
        return false;
    }
    u32 num = header->mMotionNum;
    for (u32 i = 0; i < num; i++) {
        if (mpHeader->mpMotion[i]) {
            mpHeader->mpMotion[i] = reinterpret_cast<Motion*>(reinterpret_cast<u8*>(mpHeader) +
                                                              reinterpret_cast<u32>(mpHeader->mpMotion[i]));
        }
    }
    for (u32 i = 0; i < num; i++) {
        Motion* motion = mpHeader->mpMotion[i];
        if (motion) {
            for (u32 j = 0; j < 4; j++) {
                motion->mpData[j] = reinterpret_cast<u8*>(mpHeader) + reinterpret_cast<u32>(motion->mpData[j]);
            }
        }
    }
    return true;
}
#endif

rCameraList::~rCameraList() {
    operator delete(mpHeader);
    mpHeader = 0;
}
