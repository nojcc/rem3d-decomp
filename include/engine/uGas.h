#ifndef ENGINE_U_GAS_H
#define ENGINE_U_GAS_H

#include "engine/cUnit.h"

namespace nDraw {
class RasterizerState;
}

class uGas : public cUnit {
    MT_CLASS(uGas)

    char unk30[0x17c];
    nDraw::RasterizerState* unk1AC; // the two states the gas is drawn with
    nDraw::RasterizerState* unk1B0;
    char unk1B4[0x4];
};

#endif
