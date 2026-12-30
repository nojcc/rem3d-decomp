#ifndef ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H
#define ENGINE_C_AI_NAV_MULTI_PATH_TRACE_H

#include "engine/cAINavPathTrace.h"
#include "engine/cAISvPathFinding.h"
#include "engine/cAISvPathManager.h"

// What the search's nodes hold in the class below. Only what is read is declared, and the names, after addresses, are
// ours.
class Unk002fe26c : public MtObject {
  public:
    // Probably what says which part a node is in.
    struct Where {
        char unk00[0x68];
        u32 unk68; // the part's number
    };

    Where* unk04;
    cAISvPathFinding::Node* unk08;

    // Whether unk08 is a node of the finding service, or of a class whose parent is that one. The name is ours.
    bool isNode() const {
        return unk08->getDTI()->getID() == cAISvPathFinding::Node::DTI.getID() ||
               unk08->getDTI()->mpParent->getID() == cAISvPathFinding::Node::DTI.getID();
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
    void FUN_003007b8(const cAISvPathFinding::Node* node, const cAISvPathManager::Entry* entry,
                      cAISvPathFinding::Node* out);

    // Takes the search over several goals further, and returns the state it is left in.
    u32 FUN_0030014c();
    // Makes the walk's points from the paths found, starting at a position. Not written.
    void FUN_002fe6e4(const MtVector3& start);

    // The jobs of the search.
    void FUN_002fe41c();
    void FUN_002fe238();

    cAISvPathManager* unk1FC; // the meshes walked
    cAISvPathFinding::Node unk200[2];
};

#endif
