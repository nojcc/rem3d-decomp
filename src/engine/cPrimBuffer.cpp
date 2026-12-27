#include "engine/cPrimBuffer.h"

#include "engine/sLtPrimitive.h"

cPrimBuffer::MyDTI cPrimBuffer::DTI("cPrimBuffer", dtiOf<cPrimObj>(), sizeof(cPrimBuffer));

MT_NEW_INSTANCE(cPrimBuffer)
MT_ALIGNED_NEW(cPrimBuffer)

cPrimBuffer::cPrimBuffer() : unk04(0), unk08(0), unk0C(0), unk10(0), unk14(0) {
}

void cPrimBuffer::vf10(MtPropertyList* list) {
}

void cPrimBuffer::FUN_001ca380() {
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    unk14 = 0;
}

cPrimBuffer::Result cPrimBuffer::FUN_001ca3a0(u32 used) {
    if (used && unk04) {
        unk08 += unk04;
        unk10 += unk04;
        unk0C -= unk04;
        unk04 = 0;
        return RESULT_OK;
    }
    return RESULT_NOT_STARTED;
}

void cPrimBuffer::FUN_001ca3ec(u32 num) {
    unk0C = sLtPrimitive::getInstance()->mpBufferManager->take(num, &unk08, &unk14, &unk10);
    if (unk0C == 0) {
        unk08 = 0;
        unk14 = 0;
        unk10 = 0;
    }
}
