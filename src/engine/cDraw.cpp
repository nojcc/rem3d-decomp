#include "engine/cDraw.h"
#include "engine/sLtRender.h"
#include "engine/sLtShader.h"
#include "engine/uFog.h"

extern const char DAT_00840084[]; // probably what a state without its own uses, like DAT_00840058

const MtMatrix* cDraw::FUN_00489920() {
    return &getMatrices()->unk80;
}

const MtMatrix* cDraw::FUN_00489930() {
    return &getMatrices()->unk00;
}

void cDraw::FUN_0048993c() {
    u32 size = 0x1000;
    u8* memory = sLtRender::getInstance()->FUN_0069e140(0x1000, &size);
    mpTop = memory;
    mpEnd = memory ? memory + size : 0;
}

const MtVector3& cDraw::FUN_0048dd54() {
    return getVectors()->unk10;
}

const MtVector3& cDraw::FUN_0048dd64() {
    return getVectors()->unk00;
}

void cDraw::FUN_0048df98(u32 hash, u32 value) {
    if (mState.unkD8 == hash && mState.unkB4_8 == value) {
        return;
    }
    mState.unkD8 = hash;
    mState.unkB4_8 = value;
    const sLtShader::Unk18* object = reinterpret_cast<const sLtShader::Unk18*>(unk10[hash & 0xfff].unk0);
    mState.unk98 = static_cast<Unk1B8*>(sLtShader::getInstance()->FUN_006a26c8(object, value));
    mState.unk8C = mState.unk98->unk48;
    mState.unk90 = mState.unk98->unk4C;
    mState.unk94 = mState.unk98->unk50;
    mState.unk88 = (mState.unk98->unk0 & 0x80000000) ? mState.unkE0 : DAT_00840084;
    mState.unk84 = (mState.unk98->unk0 & 0x40000000) ? mState.unkE4 : static_cast<const void*>(&DAT_00840058);
    mState.mDirty |= 1;
}

void cDraw::FUN_0048e03c() {
    if (mpTop + sizeof(Block) > mpEnd) {
        FUN_0048993c();
    }
    Block* block = reinterpret_cast<Block*>(mpTop);
    mpTop += sizeof(Block);
    block->unk0_24 = 11;
    block->unk4 = 3;
    block->unk8 = mState.unk108[STATE_06A];

    Command& command = unk34[unk38++];
    command.unk0_27 = mState.unkB0_0;
    command.unk0_0 = mState.unkC0 + mState.unkB0_5;
    command.unk4 = block;
}

void cDraw::FUN_0048f51c() {
    unkF0 = unk38;
}

f32 cDraw::FUN_0048f528() {
    return getVectors()->unk00[3];
}

const MtMatrix* cDraw::FUN_0048f538() {
    return &getMatrices()->unk40;
}

void cDraw::FUN_0048fdf4() {
    if (!(mFlag & 0x40)) {
        if (mFlag & 0x10) {
            mFlag &= ~0x10;
        } else {
            mFlag &= ~8;
        }
    }
}
