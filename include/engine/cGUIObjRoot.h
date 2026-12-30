#ifndef ENGINE_C_GUI_OBJ_ROOT_H
#define ENGINE_C_GUI_OBJ_ROOT_H

#include "engine/cGUIObject.h"

// Probably the object at the top of a layout's tree.
class cGUIObjRoot : public cGUIObject {
    MT_CLASS(cGUIObjRoot)

    cGUIObjRoot() : unk7C(0xffffffff) {
    }
    virtual ~cGUIObjRoot();
    virtual void vf10(MtPropertyList* list);

    void FUN_001c98f4(u32 value); // Event00 to Event07

    u32 unk7C; // probably what its events are told apart by
};

#endif
