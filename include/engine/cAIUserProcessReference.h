#ifndef ENGINE_C_AI_USER_PROCESS_REFERENCE_H
#define ENGINE_C_AI_USER_PROCESS_REFERENCE_H

#include "engine/MtString.h"
#include "engine/cAIObject.h"

class cAIUserProcessContainer;

class cAIUserProcessReference : public cAIObject {
    MT_CLASS(cAIUserProcessReference)

    cAIUserProcessReference() : mContainerName(""), mCategoryName("") {
    }
    virtual void vf10(MtPropertyList* list);

    cAIUserProcessContainer* FUN_0031a670(); // not written; probably finds the container of the two names

    MtString mContainerName;
    MtString mCategoryName;
};

#endif
