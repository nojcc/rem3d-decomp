#ifndef ENGINE_U_FILTER_H
#define ENGINE_U_FILTER_H

#include "engine/cUnit.h"

class uFilter : public cUnit {
    MT_CLASS(uFilter)

    uFilter();
    virtual ~uFilter();
    virtual void vf10(MtPropertyList* list);

    bool unk30; // probably whether it has anything to draw
    u8 unk31;
    u16 mPass;
    u32 mPriority;
};

#endif
