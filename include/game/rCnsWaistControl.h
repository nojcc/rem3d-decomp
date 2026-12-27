#ifndef GAME_R_CNS_WAIST_CONTROL_H
#define GAME_R_CNS_WAIST_CONTROL_H

#include "engine/rConstraint.h"

namespace mercs {

struct Unk0055ca64;

// The constraints of a waist control, as loaded. Only what uCnsWaistControl reads is declared.
class rCnsWaistControl : public rConstraint {
    MT_CLASS(rCnsWaistControl)

    Unk0055ca64* unk68;
    u32 unk6C; // the number of entries of unk68
};

} // namespace mercs

#endif
