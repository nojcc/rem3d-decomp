#ifndef ENGINE_U_CNS_GROUP_H
#define ENGINE_U_CNS_GROUP_H

#include "engine/uConstraint.h"

class uCnsGroup : public uConstraint {
    MT_CLASS(uCnsGroup)

    class cNode : public MtObject {
        MT_CLASS(cNode)

        u32 unk04;
    };

    char unk68[0xc];
};

#endif
