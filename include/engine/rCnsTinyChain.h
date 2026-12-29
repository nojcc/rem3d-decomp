#ifndef ENGINE_R_CNS_TINY_CHAIN_H
#define ENGINE_R_CNS_TINY_CHAIN_H

#include <string.h>

#include "engine/rConstraint.h"

class rCnsTinyChain : public rConstraint {
    MT_CLASS(rCnsTinyChain)

    // What a file starts with.
    struct Unk68 {
        Unk68() : magic(0x435443 /* "CTC" */), version(20) {
        }
        u32 magic;
        u32 version;
    };
    // What follows mID and mPri: how many entries each of the two tables has, then values not known yet.
    struct Unk70 {
        u32 unk00;
        u32 unk04;
        char unk08[0x20];
    };

    // An entry of each of the two tables; only its size is known. The names are ours.
    struct Unk98 {
        char unk00[0x48];
    };
    struct Unk9C {
        char unk00[0x60];
    };

    rCnsTinyChain() {
        mAttr = 16;
        memset(&unk70, 0, sizeof(unk70));
        unk98 = 0;
        unk9C = 0;
    }
    virtual ~rCnsTinyChain();
    virtual void vf10(MtPropertyList* list) {
        rConstraint::vf10(list);
    }
    virtual const char* getExt() const {
        return "ctc";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C();

    Unk68 unk68;
    Unk70 unk70;
    Unk98* unk98; // unk70.unk00 entries
    Unk9C* unk9C; // unk70.unk04 entries
};

#endif
