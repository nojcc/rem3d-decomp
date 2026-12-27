#ifndef ENGINE_C_UNIT_H
#define ENGINE_C_UNIT_H

#include "engine/MtObject.h"

class cUnit : public MtObject {
    MT_CLASS(cUnit)

    cUnit();

    char unk04[0x2c];
};

#endif
