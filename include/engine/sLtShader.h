#ifndef ENGINE_S_LT_SHADER_H
#define ENGINE_S_LT_SHADER_H

#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

class rLtShader;

namespace nDraw {
class Resource;
}

// The system that holds what is read from the shader file. Only what is known is declared.
class sLtShader : public cSystem {
    MT_CLASS(sLtShader)
    MT_PLAIN_SINGLETON(sLtShader)

    // One of the file's objects. The name is ours.
    struct Unk18 {
        char unk00[0x14];
        u32 unk14; // where its own entries start in the file's table; for the constants, the low half is their words
        char unk18[8];
        const u8* unk20; // for the constants, probably the values they start with
    };

    // The value a state starts with, which the low 12 bits of the state's name index; probably. The draw context
    // reads the table. The name is ours.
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

    // What the file keeps of an object besides it: the start of its name's CRC and the objects it refers to. The
    // names are ours.
    struct Unk1C {
        u32 unk0_0 : 20;
        u32 unk0_20 : 6; // how many of those at unk4 are of the file's kind 3
        u32 unk0_26 : 6; // how many others
        u16* unk4;       // into unk20
    };

    virtual ~sLtShader();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C();

    Unk1B8* FUN_006a26c8(const Unk18* object, u32 index); // looks up one of the object's entries; probably

    rLtShader* unk14; // the shader file
    Unk18** unk18;    // its objects
    Unk1C* unk1C;     // unk24 of them
    u16* unk20;       // the objects' numbers that unk1C points into
    u32 unk24;        // the number of objects
    bool unk28;       // vf1C reads the file again when set; probably
    Entry unk2C[0x400];
    u32 unk202C;
    nDraw::Resource* unk2030;
};

#endif
