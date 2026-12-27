#ifndef ENGINE_C_AI_RESOURCE_H
#define ENGINE_C_AI_RESOURCE_H

#include "engine/MtObject.h"

class cAIResource : public MtObject {
    MT_CLASS(cAIResource)

    cAIResource();
    virtual ~cAIResource();
    virtual void vf10(MtPropertyList* list);
};

#endif
