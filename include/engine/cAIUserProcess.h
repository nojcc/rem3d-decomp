#ifndef ENGINE_C_AI_USER_PROCESS_H
#define ENGINE_C_AI_USER_PROCESS_H

#include "engine/MtString.h"
#include "engine/cAIFSM.h"
#include "engine/cAIObject.h"

// A named function that the state machines can run. Probably: the names of the flags are not known.
class cAIUserProcess : public cAIObject {
    MT_CLASS(cAIUserProcess)

    cAIUserProcess() : unk08(0), unk0C(0), unk10(0), mpNext(0) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(MtObject* object, MtObject* parameter, cAIFSM::Core* core);
    virtual bool vf1C(MtObject* object, MtObject* parameter, cAIFSM::Core* core);

    bool FUN_00225f40(MtObject* object, MtObject* parameter, cAIFSM::Core* core); // runs it, if vf1C allows it

    MtString mName;
    const MtDTI* unk08; // probably the class of object it works on; vf1C refuses a null object if this is set
    u32 unk0C;          // vf1C wants a parameter if this is set, and none if not
    u32 unk10;
    cAIUserProcess* mpNext;
};

#endif
