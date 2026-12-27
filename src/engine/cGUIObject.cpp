#include "engine/cGUIObject.h"

void cGUIObject::setVisible(bool visible) {
    if (visible) {
        unk4C |= 1;
    } else {
        unk4C &= ~1;
    }
}
