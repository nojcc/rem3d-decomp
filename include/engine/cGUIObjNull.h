#ifndef ENGINE_C_GUI_OBJ_NULL_H
#define ENGINE_C_GUI_OBJ_NULL_H

#include "engine/cGUIObj2D.h"

class cGUIObjNull : public cGUIObj2D {
    MT_CLASS(cGUIObjNull)

    char unkA8[0x10];
};

class cGUIObjChildAnimationRoot : public cGUIObjNull {
    MT_CLASS(cGUIObjChildAnimationRoot)

    u32 unkB8;
    u32 unkBC;
};

#endif
