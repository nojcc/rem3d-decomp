#ifndef ENGINE_C_AI_TASK_H
#define ENGINE_C_AI_TASK_H

#include "engine/cAIObject.h"

class cAITask : public cAIObject {
    MT_CLASS(cAITask)

    virtual ~cAITask();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // arguments not known

    cAITask();

    char unk04[0x4c];
};

#endif
