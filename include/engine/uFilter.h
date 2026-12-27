#ifndef ENGINE_U_FILTER_H
#define ENGINE_U_FILTER_H

#include "engine/cUnit.h"

class uFilter : public cUnit {
    MT_CLASS(uFilter)

    virtual void vf10(MtPropertyList* list);

    char unk30[0x8];
};

#endif
