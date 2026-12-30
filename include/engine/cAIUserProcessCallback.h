#ifndef ENGINE_C_AI_USER_PROCESS_CALLBACK_H
#define ENGINE_C_AI_USER_PROCESS_CALLBACK_H

#include "engine/cAIUserProcess.h"

// The names of the members are ours.
class cAIUserProcessCallback : public cAIUserProcess {
    MT_CLASS(cAIUserProcessCallback)

    typedef bool (MtObject::*Function)(MtObject* parameter, cAIFSM::Core* core);

    cAIUserProcessCallback(const char* name = 0, const MtDTI* value08 = 0, Function function = 0, u32 value0C = 0);
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(MtObject* object, MtObject* parameter, cAIFSM::Core* core);

    Function mpFunction;
};

#endif
