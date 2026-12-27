#ifndef ENGINE_U_CONSTRAINT_H
#define ENGINE_U_CONSTRAINT_H

#include "engine/cUnit.h"

class cResource;
class uModel;

class uConstraint : public cUnit {
    MT_CLASS(uConstraint)

    virtual bool vf0C() const;
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res); // probably sets the constraint's resource
    virtual cResource* vf64();
    virtual uModel* vf68(); // probably the model the constraint acts on
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74() {
    } // removed from the vtable in the image
    virtual void vf78() {
    } // removed from the vtable in the image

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
    // Probably attaches the constraint to joint no of model; false if the model has no such joint.
    bool FUN_001d442c(uModel* model, u32 no);

    Unk30 unk30;
    char unk34[0x34];
};

#endif
