#ifndef ENGINE_C_AI_SV_NAV_PATH_FINDING_H
#define ENGINE_C_AI_SV_NAV_PATH_FINDING_H

#include "engine/cAISvPathFinding.h"

// A service that finds paths over a navigation mesh.
class cAISvNavPathFinding : public cAISvPathFinding {
    MT_CLASS(cAISvNavPathFinding)

    char unk58[0x2c];
};

#endif
