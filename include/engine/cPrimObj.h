#ifndef ENGINE_C_PRIM_OBJ_H
#define ENGINE_C_PRIM_OBJ_H

#include "engine/MtObject.h"

// Probably the base of the primitive drawing classes.
class cPrimObj : public MtObject {
    MT_CLASS(cPrimObj)

    virtual ~cPrimObj() {
    }
    virtual void vf10(MtPropertyList* list) {
    }
};

#endif
