#ifndef ENGINE_UNK008EDCC0_H
#define ENGINE_UNK008EDCC0_H

#include "engine/MtCtrDeviceAllocator.h"
#include "engine/MtCtrHeapAllocator.h"

// The two allocators at 0x8edcc0, which one initialiser constructs. Probably the ones everything starts with. That
// they are one object, and its name, are ours.
class Unk008edcc0 {
  public:
    static Unk008edcc0* getInstance() {
        return &mInstance;
    }

    static Unk008edcc0 mInstance;

    MtCtrHeapAllocator unk000;
    MtCtrDeviceAllocator unkA4;
};

#endif
