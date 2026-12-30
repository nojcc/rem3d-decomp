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
    cAIGraph::Node* unk08; // the node it is at
    u32* unk0C;            // unk0C of the link taken to it
};

// A buffer of the search. The name, after its destructor, is ours.
class Unk0066fd64 : public MtObject {
  public:
    Unk0066fd64() {
        unk04 = 0;
        unk0C = 0;
        unk08 = 0;
    }
    // A node of the search. The name is ours.
    struct Record {
        Record* unk00; // the one it was reached from
        u32* unk04;    // unk0C of the link taken
        cAIGraph::Node* unk08;
        f32 unk0C; // the cost
        f32 unk10; // the estimate
        u32 unk14; // the key the records are sorted by
    };

    virtual ~Unk0066fd64() {
        clear();
    }

    // Frees the records. The name is ours.
    void clear() {
        if (unk04) {
            cAIGraph::DTI.FUN_008048e0()->memFree(unk04);
        }
        unk04 = 0;
        unk0C = 0;
        unk08 = 0;
    }

    // Puts a record in its place: they are sorted by their keys, the smallest last. The name is ours.
    void insert(Record* record) {
        if (unk0C == 0) {
            unk04[unk0C++] = record;
            return;
        }
        u32 key = record->unk14;
        s32 low = 0;
        s32 high = unk0C;
        do {
            s32 middle = (low + high) / 2;
            if (unk04[middle]->unk14 > key) {
                low = middle;
            } else {
                high = middle;
            }
        } while (high - low > 1);
        if (unk04[low]->unk14 > key) {
            low++;
        }
        for (s32 i = unk0C - 1; i >= low; i--) {
            unk04[i + 1] = unk04[i];
        }
        unk0C++;
        unk04[low] = record;
    }

    Record** unk04;
    u32 unk08; // how many it has room for
    u32 unk0C; // how many it holds
};

// A path search over a graph.
class cAIAStar : public cAIGraph {
    MT_CLASS(cAIAStar)

    virtual ~cAIAStar();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(cAITaskJobPrimList* list);

    void FUN_0066fe40(); // not written; the job
    // Sets a search up and runs a step of it. Not written; what the arguments after the two nodes are for is not
    // known.
    bool FUN_0066f004(cAIGraph::Node* start, cAIGraph::Node* end, cAIGraph::Area* area);
    bool FUN_0066f304(cAIGraph::Node* start, cAIGraph::Node* end, u32 state, bool unk);
    u32 FUN_0066f6bc(); // returns the state the search is left in
    // The node at a place of the path found, or its data. 0 if there is none.
    MtObject* FUN_0066fe08(u32 index, bool data);

    cAIAStar();

    // Frees what a search that has run holds, with the memory of the given class, and records the state it is left
    // in, which is returned. It takes for granted that there is something to free. The name is ours.
    u32 endSearch(const MtDTI& type, u32 state) {
        unkF4.clear();
        type.FUN_008048e0()->memFree(unkE4);
        unkE4 = 0;
        type.FUN_008048e0()->memFree(unkE8);
        unk04 = state;
        unkE8 = 0;
        return state;
    }

    // A function of an object. The names are ours. The functions' signatures are not known: the constructor's code
    // shows only that they differ from one another, and the ones here are stand-ins.
    template <class F> struct Call {
        MtObject* mpObject;
        F mFunction;
    };

    f32 mSecurityCost;
    Unk0066ee18* unk80;
    u32 unk84; // probably how many
    // Told of a node's data and of the estimate made for it, and asked whether the data of one node may follow that
    // of another.
    Call<void (MtObject::*)(MtObject*, f32*)> unk88;
    Call<bool (MtObject::*)(MtObject*, MtObject*)> unk94;
    Call<f32 (MtObject::*)(MtObject*, MtObject*)> unkA0; // the estimate from one node's data to another's
    char unkAC[0xc];
    bool (MtObject::*unkB8)(MtObject*, u32); // whether a link of a node's data may be taken
    MtObject* unkC0;
    char unkC4[4];
    Call<bool (MtObject::*)(const MtObject*, const MtObject*, bool*, bool*, const MtObject*)> unkC8;
    Call<void (MtObject::*)(u16*, const Unk0066ee18*, u32)> unkD4;
    cAIGraph::Node* unkE0;      // the node searched for
    Unk0066fd64::Record* unkE4; // unk60 records
    u16* unkE8;                 // as many; 1 for an open one, 2 for a closed one
    u16 unkEC;
    char unkEE[6];
    Unk0066fd64 unkF4;
};

#endif
