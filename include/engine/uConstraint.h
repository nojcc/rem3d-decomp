#ifndef ENGINE_U_CONSTRAINT_H
#define ENGINE_U_CONSTRAINT_H

#include "engine/cUnit.h"

class uConstraint : public cUnit {
    MT_CLASS(uConstraint)

    virtual bool vf0C() const;

    class Unk30 {
      public:
        virtual ~Unk30() {
        }
    };

    uConstraint() {
        FUN_001d419c();
    }
    void FUN_001d419c();

    Unk30 unk30;
    char unk34[0x34];
};

#endif
