#ifndef ENGINE_C_AI_FSM_NODE_PROCESS_H
#define ENGINE_C_AI_FSM_NODE_PROCESS_H

#include "engine/cAIUserProcess.h"
#include "engine/cAIUserProcessReference.h"

// What a node runs: the functions of a container, found by their names.
class cAIFSMNodeProcess : public cAIUserProcessReference {
    MT_CLASS(cAIFSMNodeProcess)

    cAIFSMNodeProcess(const char* name = 0);
    virtual ~cAIFSMNodeProcess();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // the original's table has this slot; its signature is unknown

    MtObject* mpParameter;
    // The entries named "update", "state", "exit", "statuschange", "export" and "import". The names of the members
    // are not known.
    cAIUserProcess* unk10;
    cAIUserProcess* unk14;
    cAIUserProcess* unk18;
    cAIUserProcess* unk1C;
    cAIUserProcess* unk20;
    cAIUserProcess* unk24;
};

#endif
