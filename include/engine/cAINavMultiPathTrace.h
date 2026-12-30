#ifndef ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H
#define ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H

#include "engine/MtArray.h"
#include "engine/cAINavPathTrace.h"
#include "engine/cAISvPathFinding.h"

// What the search's nodes hold in the class below. Only what is read is declared, and the names, after addresses, are
// ours.
class Unk002fe26c : public MtObject {
  public:
    // Probably the record of one node in a part of the mesh.
    struct Entry {
        u32 unk00;
        u32* unk04; // as many as the node made from it has of its first kind
        u32 unk08;
        u16* unk0C;
        char unk10[8];
    };

    // Probably one part of the mesh.
    class Part : public MtObject {
      public:
        u32 unk04;
        u16 unk08; // how many entries
        char unk0A[6];
        Entry* unk10;

        const Entry* getEntry(u32 no) const {
            return no < unk08 ? &unk10[no] : 0;
        }
    };

    // Probably the mesh: its parts.
    struct Set {
        char unk00[0x2c];
        MtArray unk2C;

        const Part* getPart(u32 no) const {
            return no < unk2C.mLength ? static_cast<const Part*>(unk2C.mpArray[no]) : 0;
        }
    };

    // Probably what says which part a node is in.
    struct Where {
        char unk00[0x68];
        u32 unk68; // the part's number
    };

    Where* unk04;
    cAISvPathFinding::Node* unk08;

    // Whether unk08 is a node of the finding service, or of a class whose parent is that one. The name is ours.
    bool isNode() const {
        return unk08->getDTI()->mID == cAISvPathFinding::Node::DTI.mID ||
               unk08->getDTI()->mpParent->mID == cAISvPathFinding::Node::DTI.mID;
    }
};

// A walk over a navigation mesh with more than one goal.
class cAINavMultiPathTrace : public cAINavPathTrace {
    MT_CLASS(cAINavMultiPathTrace)

    // A point of a walk to several goals.
    class MultiTracePoint : public TracePoint {
        MT_CLASS(MultiTracePoint)

        MultiTracePoint() : unk20(false), unk21(false) {
        }
        virtual ~MultiTracePoint();

        bool unk20;
        bool unk21;
    };

    cAINavMultiPathTrace();
    virtual ~cAINavMultiPathTrace();
    virtual void vf18(cAITaskJobPrimList* list);
    virtual void vf40(MtObject* node, f32* cost);
    virtual bool vf44(MtObject* node, MtObject* from);

    // Makes a node of the finding service from a node of the mesh.
    void FUN_003007b8(const cAISvPathFinding::Node* node, const Unk002fe26c::Entry* entry, cAISvPathFinding::Node* out);

    // The jobs of the search.
    void FUN_002fe41c();
    void FUN_002fe238();

    Unk002fe26c::Set* unk1FC;
    cAISvPathFinding::Node unk200[2];
};

#endif
