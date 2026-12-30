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

    virtual ~cAICopiableParameter() {
    }
    // The original has zero in this slot here and in every class that derives from it: nothing is known of its body.
    // Declared inline, without one, so that it is not the key function.
    inline virtual void vf18();
};

#endif
