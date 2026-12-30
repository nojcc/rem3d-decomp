#ifndef ENGINE_S_GRASS_H
#define ENGINE_S_GRASS_H

#include "engine/MtArray.h"
#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

class cUnit;

// The system that the grass's units enter. Only what is known is declared, and the names of the members are ours.
class sGrass : public cSystem {
    MT_CLASS(sGrass)
    MT_PLAIN_SINGLETON(sGrass)

    void FUN_00619b64(cUnit* unit); // probably adds a unit
    void FUN_00619308(cUnit* unit); // probably takes it out again

    MtArray mUnits;
    char unk28[0x40]; // nothing is known of these
};

#endif
