#include "engine/cDraw.h"
#include "engine/Unk008be7dc.h"
#include "engine/sLtRender.h"
#include "engine/uFog.h"

extern const char DAT_00840084[]; // probably what a state without its own uses, like DAT_00840058

const void* cDraw::FUN_00489920() {
    return reinterpret_cast<const char*>(unk3DC & ~15) + 0x80;
}

const void* cDraw::FUN_00489930() {
    return reinterpret_cast<const void*>(unk3DC & ~15);
}

void cDraw::FUN_0048993c() {
    u32 size = 0x1000;
    u8* memory = sLtRender::getInstance()->FUN_0069e140(0x1000, &size);
    mpTop = memory;
    mpEnd = memory ? memory + size : 0;
}

const MtVector3& cDraw::FUN_0048dd54() {
    return *reinterpret_cast<const MtVector3*>((unk3D8 & ~15) + 16);
}

const MtVector3& cDraw::FUN_0048dd64() {
    return *reinterpret_cast<const MtVector3*>(unk3D8 & ~15);
}

void cDraw::FUN_0048df98(u32 hash, u32 value) {
    if (unk1F8 == hash && unk1D4_8 == value) {
        return;
    }
    unk1F8 = hash;
    unk1D4_8 = value;
    unk1B8 = static_cast<Unk1B8*>(DAT_008be7dc->FUN_006a26c8(unk10[hash & 0xfff].unk0));
    unk1AC = unk1B8->unk48;
    unk1B0 = unk1B8->unk4C;
    unk1B4 = unk1B8->unk50;
    unk1A8 = (unk1B8->unk0 & 0x80000000) ? unk200 : DAT_00840084;
    unk1A4 = (unk1B8->unk0 & 0x40000000) ? unk204 : static_cast<const void*>(&DAT_00840058);
    mDirty |= 1;
}

void cDraw::FUN_0048e03c() {
    if (mpTop + sizeof(Block) > mpEnd) {
        FUN_0048993c();
    }
    Block* block = reinterpret_cast<Block*>(mpTop);
    mpTop += sizeof(Block);
    block->unk0_24 = 11;
    block->unk4 = 3;
    block->unk8 = unk3D0;

    Command& command = unk34[unk38++];
    command.unk0_27 = unk1D0_0;
    command.unk0_0 = unk1E0 + unk1D0_5;
    command.unk4 = block;
}

void cDraw::FUN_0048f51c() {
    unkF0 = unk38;
}

f32 cDraw::FUN_0048f528() {
    return reinterpret_cast<const f32*>(unk3D8 & ~15)[3];
}

const void* cDraw::FUN_0048f538() {
    return reinterpret_cast<const char*>(unk3DC & ~15) + 0x40;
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
