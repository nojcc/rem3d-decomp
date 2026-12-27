#ifndef ENGINE_C_DRAW_H
#define ENGINE_C_DRAW_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"
#include "engine/nDrawResource.h"

// The context the units are drawn with: it gathers the commands of a view. Only the members that written code
// uses are declared; their names are ours.
// The part of a texture's handle that drawing writes; the names are ours.
struct TextureHandle {
    u32 unk00;
    u32 mUsed; // probably the last frame that drew with it
};

// What the context reads of the shader that is set; the names are ours.
struct ShaderInfo {
    char unk00[0x14];
    u32 mConstantNum; // the low half is the number of words of the constants, probably
};
struct ShaderState {
    char unk00[0x508];
    const ShaderInfo* mpInfo;
};

class cDraw : public MtObject {
    MT_CLASS(cDraw)

    // An entry of the table of states, which the hash of a state's name indexes; probably. The scene reads the
    // value of entry 0xfc.
    struct Entry {
        u32 unk0;
        u32 unk4;
    };

    // What a state's entry leads to; probably.
    struct Unk1B8 {
        u32 unk0;
        char unk4[0x44];
        u32 unk48;
        u32 unk4C;
        u32 unk50;
    };

    // A command of the view: what it is sorted by, and its block.
    struct Command {
        u32 unk0_0 : 27;
        u32 unk0_27 : 5; // probably the layer
        void* unk4;
    };

    // The head of a command's block.
    struct Block {
        u32 unk0_0 : 24;
        u32 unk0_24 : 4; // the kind of command
        u32 unk0_28 : 4;
        u32 unk4;
        u32 unk8;
        char unkC[0x84];
    };

    // Non-const, as the order of their names in the image asks.
    const void* FUN_00489920();
    const void* FUN_00489930();
    void FUN_0048993c();                    // takes a new piece of the frame's memory
    const MtVector3& FUN_0048dd54();        // probably the direction the view looks in
    const MtVector3& FUN_0048dd64();        // probably where the view is
    void FUN_0048df98(u32 hash, u32 value); // sets a state by the hash of its name; probably
    void FUN_0048e03c();                    // adds a command of kind 11
    void FUN_0048f51c();                    // keeps the number of commands
    void* FUN_0048fb9c(s32 num, u32 size);  // probably gives memory for a number of items
    f32 FUN_0048f528();
    const void* FUN_0048f538();
    void FUN_0048fdf4(); // probably finishes what is pending

    void setTexture(TextureHandle* texture) {
        if (mpTexture != texture) {
            if (texture) {
                texture->mUsed = DAT_008bfd2c + 1;
            }
            mpTexture = texture;
            mDirty |= 1;
        }
    }
    // Takes what the fogs hand over; probably.
    void setUnk204(const void* p) {
        unk204 = p;
        if (unk1A4 != p) {
            unk1A4 = p;
            mDirty |= 1;
        }
    }
    // Memory for the constants of the shader that is set.
    f32* allocConstants();

    char unk4[4];
    const ShaderState* mpShader;
    char unkC[4];
    Entry* unk10;
    u8* mpTop; // where the next block of the frame's memory goes
    u8* mpEnd; // the end of the piece of memory
    char unk1C[0x18];
    Command* unk34;
    u32 unk38; // the number of commands
    char unk3C[0xc];
    u32 unk48; // probably the number of the thread that draws
    u32 mFlag;
    char unk50[0x90];
    MtVector3 unkE0; // added to positions in the world
    u32 unkF0;
    char unkF4[0xac];
    u32 mDirty; // bit 0: something a command needs has changed
    const void* unk1A4;
    const void* unk1A8;
    u32 unk1AC;
    u32 unk1B0;
    u32 unk1B4;
    Unk1B8* unk1B8;
    char unk1BC[0x14];
    u32 unk1D0_0 : 5; // probably the layer
    u32 unk1D0_5 : 27;
    u32 unk1D4_0 : 1;
    u32 unk1D4_1 : 5; // probably the number of the view
    u32 unk1D4_6 : 2;
    u32 unk1D4_8 : 8;
    u32 unk1D4_16 : 16; // compared with the units' draw modes
    char unk1D8[8];
    u32 unk1E0;
    char unk1E4[0x14];
    u32 unk1F8; // the hash of the state that is set
    char unk1FC[4];
    const void* unk200;
    const void* unk204;
    char unk208[0x1c8];
    // Addresses of blocks in the frame's memory, with flags in the low four bits.
    u32 unk3D0;
    u32 unk3D4;
    u32 unk3D8;
    u32 unk3DC;
    char unk3E0[0x234];
    void* unk614; // probably the sampler of the shadow map
    u32 unk618;
    char unk61C[0x114];
    f32* mpConstants;
    char unk734[0xbc];
    u32 unk7F0;
    char unk7F4[0x14];
    TextureHandle* mpTexture;
    char unk80C[0x6374];
};

inline f32* cDraw::allocConstants() {
    u32 size = ((mpShader->mpInfo->mConstantNum & 0xffff) * 4 + 15) & ~15;
    if (mpTop + size > mpEnd) {
        FUN_0048993c();
    }
    u8* top = mpTop;
    mpConstants = reinterpret_cast<f32*>(top);
    mpTop = top + size;
    mDirty |= 1;
    return reinterpret_cast<f32*>(top);
}

#endif
