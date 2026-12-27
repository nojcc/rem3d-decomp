#ifndef ENGINE_C_PRIM_H
#define ENGINE_C_PRIM_H

#include "engine/cPrimTagList.h"

// Probably what primitives are drawn through. Only what is used is declared; the name of setState is ours.
class cPrim : public cPrimObj {
    MT_CLASS(cPrim)

    // The state word, built a field at a time; the type is its low five bits. The names are ours.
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

    cPrim();
    virtual ~cPrim();

    void setState(const State& state, u32 color) {
        unk5C = state.mValue;
        unk60 = color >> 8;
    }

    cPrimTagList::Result FUN_004922d4(); // probably: pop
    cPrimTagList::Result FUN_00492314(); // probably: push
    void FUN_0049236c();                 // probably: reset
    void FUN_004923d4(void* context);    // probably: begin
    void FUN_004925e0(void* work);       // probably: sort

    cPrimTagList* mpTagList;
    char unk08[0x54];
    u32 unk5C;
    u32 unk60;
    char unk64[0x1d4];
};

#endif
