#ifndef ENGINE_U_COORD_H
#define ENGINE_U_COORD_H

#include "engine/MtMatrix.h"
#include "engine/cUnit.h"

// Probably a unit with a place in the world.
class uCoord : public cUnit {
    MT_CLASS(uCoord)

    char unk30[0x80];
    MtMatrix unkB0; // Probably the world matrix
};

#endif
