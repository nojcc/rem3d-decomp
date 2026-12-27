#ifndef ENGINE_UNK008EDCC0_H
#define ENGINE_UNK008EDCC0_H

#include "types.h"

// The object at 0x8edcc0: a MtCtrHeapAllocator with a MtCtrDeviceAllocator after it, neither declared yet. Probably
// the allocators everything starts with. The names are ours.
class Unk008edcc0 {
  public:
    static Unk008edcc0* getInstance() {
        return &mInstance;
    }

    static Unk008edcc0 mInstance;

    char unk000[0x354];
};

#endif
