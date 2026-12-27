#ifndef ENGINE_U_CONSTRAINT_H
#define ENGINE_U_CONSTRAINT_H

#include "engine/cUnit.h"

class uConstraint : public cUnit {
    MT_CLASS(uConstraint)

    virtual bool vf0C() const;

    class Unk30 : public MtObject {
      public:
        virtual ~Unk30() {
        }
        // Slots the vtable has; nothing is known of these functions.
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
    };

    uConstraint() {
        FUN_001d419c();
    }
    void FUN_001d419c();

    Unk30 unk30;
    char unk34[0x34];
};

#endif
