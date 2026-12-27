#ifndef ENGINE_C_AIOBJECT_H
#define ENGINE_C_AIOBJECT_H

#include "engine/MtObject.h"

class cAIObject : public MtObject {
    MT_CLASS(cAIObject)

    virtual void vf10(MtPropertyList* list);

    cAIObject();
    virtual ~cAIObject();
};

class cAICopiableParameter : public cAIObject {
    MT_CLASS(cAICopiableParameter)

    virtual void vf10(MtPropertyList* list);

    virtual ~cAICopiableParameter() {
    }
};

#endif
