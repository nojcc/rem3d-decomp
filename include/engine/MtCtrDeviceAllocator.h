#ifndef ENGINE_MT_CTR_DEVICE_ALLOCATOR_H
#define ENGINE_MT_CTR_DEVICE_ALLOCATOR_H

#include "engine/MtCtrPhysicalAllocator.h"

class MtCtrDeviceAllocator : public MtCtrPhysicalAllocator {
    MT_CLASS(MtCtrDeviceAllocator)

    virtual ~MtCtrDeviceAllocator();

    char unk70[0x240];
};

#endif
