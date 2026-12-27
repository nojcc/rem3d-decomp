#ifndef ENGINE_C_GUI_OBJ_2D_H
#define ENGINE_C_GUI_OBJ_2D_H

#include "engine/cGUIObject.h"

// Probably an element placed in two dimensions.
class cGUIObj2D : public cGUIObject {
    MT_CLASS(cGUIObj2D)

    char unk80[0x28];
};

#endif
