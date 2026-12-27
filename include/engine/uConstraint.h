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
    virtual u32 vf48();             // probably how many targets it has
    virtual MtObject* vf4C(u32 no); // probably the joint of target no
    virtual void vf50(u32 value);
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res); // probably sets the constraint's resource
    virtual cResource* vf64();
    virtual uModel* vf68();           // probably the model the constraint acts on
    virtual void vf6C(uModel* model); // probably sets the models of the targets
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
    void FUN_001d4bb4();
    // Probably attaches the constraint to joint no of model; false if the model has no such joint.
    bool FUN_001d442c(uModel* model, u32 no);

    Unk30 unk30;
    char unk34[0x1c];
    u32 unk50; // vf50 stores it
    char unk54[0x14];
};

#endif
