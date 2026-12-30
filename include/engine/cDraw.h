#ifndef ENGINE_C_DRAW_H
#define ENGINE_C_DRAW_H

#include "engine/MtColor.h"
#include "engine/MtMatrix.h"
#include "engine/MtObject.h"
#include "engine/MtRect.h"
#include "engine/MtVector.h"
#include "engine/cDrawCommand.h"
#include "engine/nDrawResource.h"
#include "engine/nDrawTexture.h"
#include "engine/sLtShader.h"

struct Unk006ab59c; // what the fogs hand over

namespace nDraw {
class SamplerState;
}

// The context the units are drawn with: it gathers the commands of a view. Only the members that written code
// uses are declared; their names are ours.
class cDraw : public MtObject {
    MT_CLASS(cDraw)

    // What FUN_0048d374 looks a blend state up in; probably.
    struct Unk1FC {
        char unk00[0x10];
        u32 unk10_0 : 17;
        u32 unk10_17 : 1; // a gas is drawn only when it is set
        u32 unk10_18 : 14;
        char unk14[0x8c];
        nDraw::Texture* unkA0; // probably the depth of what has been drawn
    };

    typedef cDrawBlock Block;
    typedef cDrawCommand Command;

    // The numbers of the states whose values are read or written here.
    enum {
        STATE_06A = 0x6a,
        STATE_06B = 0x6b,
        STATE_089 = 0x89,
        STATE_0B9 = 0xb9,
        STATE_VECTORS = 0x6c,        // the address of a Vectors block, with flags in the low four bits
        STATE_MATRICES = 0x6d,       // the same of a Matrices block
        STATE_SHADOW_SAMPLER = 0xfb, // probably the sampler of the shadow map
        STATE_0FC = 0xfc,
        STATE_13F = 0x13f,       // memory for constants, taken as allocConstants takes it
        STATE_CONSTANTS = 0x142, // the memory for the constants of the shader that is set
        STATE_157 = 0x157,       // probably the constants of the grass
        STATE_15A = 0x15a,       // a texture
        STATE_172 = 0x172,
        STATE_TEXTURE = 0x178,
        STATE_NUM = 0x400
    };

    // What the units are drawn with: the context has one in use and keeps saved copies of it; the name is ours.
    struct State {
        char unk00[0xc];
        MtRect unk0C; // probably the area that is drawn into
        char unk1C[0x34];
        u32 unk50; // the colour that goes with unk58; probably
        u32 unk54_0 : 8;
        u32 unk54_8 : 22;
        u32 unk54_30 : 2; // probably set when the state has to be sent again
        u32 unk58;
        u32 unk5C;
        char unk60[0x20];
        u32 mDirty; // bit 0: something a command needs has changed
        const Unk006ab59c* unk84;
        const void* unk88;
        u32 unk8C;
        u32 unk90;
        u32 unk94;
        sLtShader::Unk1B8* unk98;
        char unk9C[0x14];
        u32 unkB0_0 : 5; // probably the layer
        u32 unkB0_5 : 27;
        u32 unkB4_0 : 1;
        u32 unkB4_1 : 5; // probably the number of the view
        u32 unkB4_6 : 1;
        u32 unkB4_7 : 1; // most GUIs of the game are drawn with it clear
        u32 unkB4_8 : 8;
        u32 unkB4_16 : 16; // compared with the units' draw modes
        char unkB8[8];
        u32 unkC0;
        char unkC4[0x14];
        u32 unkD8; // the hash of the state that is set
        const Unk1FC* unkDC;
        const void* unkE0;
        const Unk006ab59c* unkE4;
        char unkE8[0x20];
        // The value of each state, which the low 12 bits of a state's name index. What a value is depends on the state.
        u32 unk108[STATE_NUM];
    };

    // What the blocks of the frame's memory that two states point to hold, as far as it is read; the names are ours.
    struct Vectors {
        MtVector3 unk00; // probably where the view is; FUN_0048f528 reads a number in its padding
        MtVector3 unk10; // probably the direction the view looks in
    };
    struct Matrices {
        MtMatrix unk00; // probably the view matrix
        MtMatrix unk40; // probably the camera's own matrix: the last row is where it is
        MtMatrix unk80; // probably the projection matrix
    };

    // The blocks, and what else the table holds pointers to.
    Vectors* getVectors() const {
        return reinterpret_cast<Vectors*>(mState.unk108[STATE_VECTORS] & ~15);
    }
    Matrices* getMatrices() const {
        return reinterpret_cast<Matrices*>(mState.unk108[STATE_MATRICES] & ~15);
    }
    void setShadowSampler(nDraw::SamplerState* sampler) {
        mState.unk108[STATE_SHADOW_SAMPLER] = reinterpret_cast<u32>(sampler);
    }

    // Non-const, as the order of their names in the image asks.
    const MtMatrix* FUN_00489920();
    const MtMatrix* FUN_00489930();
    void FUN_0048993c();                    // takes a new piece of the frame's memory
    void FUN_0048d374(u32 blend);           // probably sets the blend state
    const MtVector3& FUN_0048dd54();        // probably the direction the view looks in
    const MtVector3& FUN_0048dd64();        // probably where the view is
    void FUN_0048df98(u32 hash, u32 value); // sets a state by the hash of its name; probably
    void FUN_0048e03c();                    // adds a command of kind 11
    void FUN_0048f51c();                    // keeps the number of commands
    void* FUN_0048fb9c(s32 num, u32 size);  // probably gives memory for a number of items
    f32 FUN_0048f528();
    const MtMatrix* FUN_0048f538();
    void FUN_0048fdf4(); // probably finishes what is pending
    void FUN_0048afdc(u32 arg);
    void FUN_0048d1ac(u32 arg);

    void setTexture(u32 state, nDraw::Texture* texture) {
        if (mState.unk108[state] != reinterpret_cast<u32>(texture)) {
            if (texture) {
                texture->mRefFrame = DAT_008bfd2c + 1;
                mState.unk108[state] = reinterpret_cast<u32>(texture);
            } else {
                mState.unk108[state] = 0;
            }
            mState.mDirty |= 1;
        }
    }
    void setTexture(nDraw::Texture* texture) {
        setTexture(STATE_TEXTURE, texture);
    }
    // Probably the blend state and the colour that goes with it. The names of this and of setDepthState are ours.
    void setBlendState(u32 name, MtColor color) {
        u32 state = mState.unk108[name & 0xfff];
        if (mState.unk58 != state || color.rgba != mState.unk50) {
            mState.unk50 = color.rgba;
            mState.unk58 = state;
            mState.unk54_30 = 1;
        }
    }
    // Probably the depth and stencil state and the stencil reference.
    void setDepthState(u32 name, u8 ref) {
        u32 state = mState.unk108[name & 0xfff];
        if (mState.unk5C != state || mState.unk54_0 != ref) {
            mState.unk5C = state;
            mState.unk54_0 = ref;
            mState.unk54_30 = 1;
        }
    }
    void setUnk84(const Unk006ab59c* p) {
        if (mState.unk84 != p) {
            mState.unk84 = p;
            mState.mDirty |= 1;
        }
    }
    // Takes what the fogs hand over; probably.
    void setUnkE4(const Unk006ab59c* p) {
        mState.unkE4 = p;
        setUnk84(p);
    }
    // Memory for the constants of the shader that is set.
    f32* allocConstants();
    // A piece of the frame's memory. The name is ours.
    void* allocFrame(u32 size) {
        if (mpTop + size > mpEnd) {
            FUN_0048993c();
        }
        u8* top = mpTop;
        mpTop = top + size;
        return top;
    }

    char unk4[4];
    sLtShader::Unk18** mpShader; // the shader system's objects, by the number of a state
    char unkC[4];
    sLtShader::Entry* unk10; // the shader system's table; the values the states start with
    u8* mpTop;               // where the next block of the frame's memory goes
    u8* mpEnd;               // the end of the piece of memory
    char unk1C[0x18];
    Command* unk34;
    u32 unk38; // the number of commands
    char unk3C[0xc];
    u32 unk48; // probably the number of the thread that draws
    u32 mFlag;
    char unk50[0x90];
    MtVector3 unkE0; // added to positions in the world
    u32 unkF0;
    char unkF4[0x2c];
    State mState;
    State mSaved[5]; // what was saved of it, the newest last; probably
    char unk6750[0x28];
    u32 unk6778; // the number of them; probably
    char unk677C[0x404];
};

inline f32* cDraw::allocConstants() {
    u32 size = ((mpShader[STATE_CONSTANTS]->unk14 & 0xffff) * 4 + 15) & ~15;
    f32* constants = static_cast<f32*>(allocFrame(size));
    mState.unk108[STATE_CONSTANTS] = reinterpret_cast<u32>(constants);
    mState.mDirty |= 1;
    return constants;
}

#endif
