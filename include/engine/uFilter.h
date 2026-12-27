#ifndef ENGINE_U_FILTER_H
#define ENGINE_U_FILTER_H

#include "engine/cUnit.h"

class uFilter : public cUnit {
    MT_CLASS(uFilter)

    virtual void vf10(MtPropertyList* list);

    bool unk30; // probably whether it has anything to draw
    char unk31[0x7];
};

#endif
