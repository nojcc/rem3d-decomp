#ifndef GAME_C_HIT_INFO_POOL_H
#define GAME_C_HIT_INFO_POOL_H

#include "engine/MtObject.h"

namespace mercs {

struct Unk00498bf0;

// Probably whether the first hit goes before the second.
bool FUN_00498b6c(const Unk00498bf0* a, const Unk00498bf0* b);

// The hits a character has taken. Only what is used is declared; the registered size is 0x1c.
class cHitInfoPool : public MtObject {
    MT_CLASS(cHitInfoPool)

    virtual ~cHitInfoPool();
    void FUN_00498db0();
    // Probably makes room for num hits, kept in the order compare gives.
    void FUN_00498d10(u32 num, bool (*compare)(const Unk00498bf0* a, const Unk00498bf0* b));
    Unk00498bf0* FUN_006f20c4(); // the first hit
    Unk00498bf0* FUN_006f203c(); // past the last one

    Unk00498bf0* unk04;
    u8 unk08[0xc];
    s32 unk14; // probably the number of hits
    u8 unk18[4];
};

} // namespace mercs

#endif
