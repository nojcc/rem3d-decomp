#ifndef ENGINE_CGUI_OBJECT_H
#define ENGINE_CGUI_OBJECT_H

#include "engine/MtObject.h"

class cGUIObject : public MtObject {
    MT_CLASS(cGUIObject)

    void setVisible(bool visible);

    char unk04[0x44];
    u32 mId;
    u32 unk4C; // flags: bit 0 is the Visible property
    char unk50[0x30];
};

#endif
