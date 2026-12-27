#ifndef ENGINE_C_PRIM_BUFFER_MANAGER_H
#define ENGINE_C_PRIM_BUFFER_MANAGER_H

#include "engine/cPrimBuffer.h"
#include "engine/sLtRender.h"

// Probably owns the vertex memory of the primitives.
class cPrimBufferManager : public cPrimObj {
    MT_CLASS(cPrimBufferManager)

    cPrimBufferManager() {
    }
    cPrimBufferManager(u32 size0, u32 size1);
    virtual ~cPrimBufferManager() {
    }
    virtual void vf10(MtPropertyList* list);

    // The names are ours. Gives the elements for up to num of them, and says how many.
    u32 take(u32 num, cPrimBuffer::Element** elements, u32* base, u32* index) {
        if (unk1C == 0) {
            u8* memory = sLtRender::getInstance()->FUN_0069e94c(unk0C, &unk04);
            unk1C = memory;
            if (memory == 0) {
                return 0;
            }
            unk30 = 0;
            unk24 = reinterpret_cast<u32>(memory) - reinterpret_cast<u32>(sLtRender::getInstance()->mpBuffer6bd8);
            unk28 = 0;
            unk14 = 0;
        }
        u32 size = num * sizeof(cPrimBuffer::Element);
        if (unk14 + size > unk04) {
            size = unk04 - unk14;
        }
        u8* at = unk1C;
        if (unk30 + num >= 0xffff) {
            unk24 += unk30 * sizeof(cPrimBuffer::Element);
            unk28 = 0;
            unk30 = 0;
        }
        u8* next = at + size;
        *elements = reinterpret_cast<cPrimBuffer::Element*>(at);
        unk1C = next;
        *base = unk24;
        *index = unk28;
        unk28 += num;
        unk14 += size;
        return size / sizeof(cPrimBuffer::Element);
    }

    void reset() {
        unk1C = 0;
        unk20 = 0;
        unk04 = 0;
        unk08 = 0;
    }

    u32 unk04;
    u32 unk08;
    u32 unk0C; // the constructor's first size
    u32 unk10; // the constructor's second size
    u32 unk14;
    u32 unk18;
    u8* unk1C; // where the next elements go
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
};

#endif
