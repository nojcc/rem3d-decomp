#ifndef ENGINE_R_GUI_MESSAGE_H
#define ENGINE_R_GUI_MESSAGE_H

#include "engine/cResource.h"

// The messages a file holds, by number.
class rGUIMessage : public cResource {
    MT_CLASS(rGUIMessage)

    // The message of a number, or an empty one.
    const char* FUN_006be194(u16 no) const;

    char unk60[0x30];
};

#endif
