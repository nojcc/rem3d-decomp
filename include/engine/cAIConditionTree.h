#ifndef ENGINE_C_AI_CONDITION_TREE_H
#define ENGINE_C_AI_CONDITION_TREE_H

#include "engine/cAIObject.h"

class cResource;

class cAIConditionTree : public cAIObject {
    MT_CLASS(cAIConditionTree)

    cAIConditionTree();
    virtual ~cAIConditionTree();

    void FUN_00255b50(cResource* tree);  // not written
    void FUN_00257d34(MtObject* object); // not written

    char unk04[0x30];
};

#endif
