#ifndef ENGINE_C_AI_SERVICE_H
#define ENGINE_C_AI_SERVICE_H

#include "engine/MtString.h"
#include "engine/Unk00267658.h"
#include "engine/cAIObject.h"

// What sAI keeps and updates for the tasks. The name of mName is the property name. The names of the members that no
// property gives are ours.
class cAIService : public cAIObject {
    MT_CLASS(cAIService)

    cAIService();
    virtual ~cAIService();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C(); // called by sAI, see unk08
    virtual void vf20();
    virtual void vf24();

    MtString mName;
    u32 unk08; // bit 0: updated by sAI::FUN_004683c0 and not sAI::vf1C; bit 1: not while the game is paused
    Unk00267658 unk0C;
    cAIService* mpPrev;
    cAIService* mpNext;
};

#endif
