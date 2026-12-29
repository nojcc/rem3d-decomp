#ifndef ENGINE_N_DRAW_BUFFER_H
#define ENGINE_N_DRAW_BUFFER_H

#include "engine/nDrawResource.h"

// Probably what messages are printed through.
class Unk00916178 {
  public:
    static Unk00916178& get();
    void FUN_00809390(const char* message); // probably reports a failure
};

extern Unk00916178 DAT_00916178; // the only one

inline Unk00916178& Unk00916178::get() {
    return DAT_00916178;
}

namespace nDraw {

// The members' names are the property labels with m in front.
class Buffer : public Resource {
    MT_CLASS(Buffer)

    Buffer(u32 usageType = 0, u32 allocTarget = 1);
    virtual ~Buffer();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // removed from every buffer's vtable, like the next one
    virtual void vf1C();

    u32 getUsageType() const {
        return mUsageType;
    }
    u32 getAllocTarget() const {
        return mAllocTarget;
    }
    bool FUN_00716930() const; // true for some of the allocation targets

    u8 mUsageType;
    u8 mAllocTarget;
    u32 unk14;
    void* unk18; // probably the memory
};

// Only what is used is declared.
class VertexBuffer : public Buffer {
    MT_CLASS(VertexBuffer)

    VertexBuffer(u32 size, u32 usageType, u32 allocTarget);
    virtual ~VertexBuffer();

    u8* FUN_005f9690(s32 mode);  // probably locks it
    void FUN_005f96fc(s32 mode); // probably unlocks it

    u8 unk1C[0x28 - 0x1c];
};

// A buffer with memory of its own.
class DMABuffer : public Buffer {
    MT_CLASS(DMABuffer)

    DMABuffer() {
        unk1C = 0;
        unk18 = DTI.FUN_008048e0()->memAlloc(0, 16);
        unk14 = 0;
        if (unk18 == 0) {
            Unk00916178::get().FUN_00809390("DmaBuffer memAlloc Failed!!");
        }
        mRefFrame = DAT_008bfd2c + 1;
    }
    virtual ~DMABuffer();

    u32 unk1C;
};

} // namespace nDraw

#endif
