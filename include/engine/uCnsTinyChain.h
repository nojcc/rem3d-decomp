#ifndef ENGINE_U_CNS_TINY_CHAIN_H
#define ENGINE_U_CNS_TINY_CHAIN_H

#include "engine/uCnsGroup.h"

class uCnsTinyChain : public uCnsGroup {
    MT_CLASS(uCnsTinyChain)

    class cChainNode : public cNode {
        MT_CLASS(cChainNode)

        f32 getLen() const;

        char unk08[0xe8];
        f32 mLen;
        char unkF4[0x84];
    };

    char unk74[0x184];
};

#endif
