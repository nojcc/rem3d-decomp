#ifndef ENGINE_C_PRIM_H
#define ENGINE_C_PRIM_H

#include "engine/cPrimBuffer.h"
#include "engine/cPrimTagList.h"
#include "engine/MtVector.h"
#include "engine/cPrimTexHandle.h"

#include <string.h>

class cDraw;

// Probably what primitives are drawn through. The names of the nested types, of the inline helpers and of the
// unknown members are ours.
class cPrim : public cPrimObj {
    MT_CLASS(cPrim)

    // The state word, built a field at a time; the type is its low five bits.
    struct State {
        State() : mValue(0) {
        }
        State& type(u32 type) {
            mValue |= type << 27;
            mValue >>= 27;
            return *this;
        }

        u32 mValue;
    };

    // One level of what FUN_00492314 saves.
    struct Saved {
        u32 unk0;
        cDraw* unk4;
    };

    // What a particle leaves with its primitives for the drawing; probably.
    struct Unk74 {
        MtFloat3 unk00; // where its joint is
        u32 unk0C;
    };

    struct Block {
        Block() {
            memset(this, 0, sizeof(*this));
        }
        const Unk74* unk0;
        u32 unk4[6];
    };
    struct Quad {
        Quad() : unk0(0), unk4(0), unk8(0), unkC(0) {
        }
        u32 unk0;
        u32 unk4;
        u32 unk8;
        u32 unkC;
    };

    struct Block1E8 {
        Block1E8() {
            unk00 = 0;
            unk04 = 0;
            unk0C = 0;
            unk10 = 0;
            unk18 = 0;
            unk1C = 0;
        }
        u32 unk00;
        u32 unk04;
        u32 unk08;
        u32 unk0C;
        u32 unk10;
        u32 unk14;
        u32 unk18;
        u32 unk1C;
    };

    cPrim();
    virtual ~cPrim();
    virtual void vf10(MtPropertyList* list);

    void setState(const State& state, const void* owner) {
        unk5C = state.mValue;
        unk60 = reinterpret_cast<u32>(owner) >> 8;
    }

    cPrimTagList::Result FUN_004922d4();              // probably: pop
    cPrimTagList::Result FUN_00492314();              // probably: push
    void FUN_0049236c();                              // probably: reset
    void FUN_004923d4(cDraw* context);                // probably: begin
    void FUN_004925e0(cPrimTagList::SortEntry* work); // probably: sort

    // Takes the texture the next primitives use. The name is ours.
    void setTexture(const rTexture* texture) {
        unk54.unk0 = 1;
        unk54.unk4 = texture;
        unk68 = unk208.find(unk54);
    }

    // What the primitives being made are drawn with. The name is ours.
    cDraw* getContext() const {
        return unk0C[unk3C].unk4;
    }

    cPrimTagList* mpTagList;
    cPrimBuffer* mpBuffer;
    Saved unk0C[6];
    u32 unk3C;       // the levels saved
    MtVector4 unk40; // probably the plane that depths are measured from
    u32 unk50;
    cPrimTexHandle::Key unk54; // of the texture the next primitives use
    u32 unk5C;
    u32 unk60; // probably what the primitives are grouped by: their owner's address
    s32 unk64;
    u32 unk68;
    u32 unk6C;
    u32 unk70;
    Block unk74;
    u32 unk90;
    bool unk94;
    char unk95[0xc3];
    Quad unk158;
    char unk168[0x80];
    Block1E8 unk1E8;
    cPrimTexHandle unk208;
    bool unk228;
    char unk229[0xf];
};

#endif
