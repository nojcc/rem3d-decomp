#ifndef ENGINE_C_AI_A_STAR_H
#define ENGINE_C_AI_A_STAR_H

#include "engine/cAIGraph.h"

// What the search keeps in an array. The name, after its constructor, is ours.
class Unk0066ee18 : public MtObject {
  public:
    Unk0066ee18() : unk04(0), unk08(0), unk0C(0) {
    }
    virtual ~Unk0066ee18() {
    }

    u8 unk04;
    u32 unk08;
    u32 unk0C;
};

// A buffer of the search. The name, after its destructor, is ours.
class Unk0066fd64 : public MtObject {
  public:
    Unk0066fd64() {
        unk04 = 0;
        unk0C = 0;
        unk08 = 0;
    }
    virtual ~Unk0066fd64() {
        if (unk04) {
            cAIGraph::DTI.getAllocator()->memFree(unk04);
        }
        unk04 = 0;
        unk0C = 0;
        unk08 = 0;
    }

    void* unk04;
    u32 unk08;
    u32 unk0C;
};

// A path search over a graph.
class cAIAStar : public cAIGraph {
    MT_CLASS(cAIAStar)

    virtual ~cAIAStar();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(Unk00273e18* list);

    void FUN_0066fe40(); // not written; the job

    cAIAStar();

    // A function of an object. The names are ours. The functions' signatures are not known: the constructor's code
    // shows only that they differ from one another, and the ones here are stand-ins.
    template <class F> struct Call {
        MtObject* mpObject;
        F mFunction;
    };

    f32 mSecurityCost;
    Unk0066ee18* unk80;
    u32 unk84; // probably how many
    Call<void (MtObject::*)()> unk88;
    Call<void (MtObject::*)(u32)> unk94;
    Call<bool (MtObject::*)()> unkA0;
    char unkAC[0xc];
    u32 (MtObject::*unkB8)();
    u32 unkC0;
    char unkC4[0x20];
    void* unkE4;
    void* unkE8;
    u16 unkEC;
    char unkEE[6];
    Unk0066fd64 unkF4;
};

#endif
