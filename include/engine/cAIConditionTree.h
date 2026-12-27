#ifndef ENGINE_C_AI_CONDITION_TREE_H
#define ENGINE_C_AI_CONDITION_TREE_H

#include "engine/cAIObject.h"

class cAIConditionTree : public cAIObject {
    MT_CLASS(cAIConditionTree)

    cAIConditionTree();
    virtual ~cAIConditionTree();

    char unk04[0x30];
};

#endif
