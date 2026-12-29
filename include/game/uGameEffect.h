#ifndef GAME_U_GAME_EFFECT_H
#define GAME_U_GAME_EFFECT_H

#include "engine/uEffect.h"

namespace mercs {

// The game's effect. Only the members used are declared.
class uGameEffect : public uEffect {
    MT_CLASS(uGameEffect)

    // What holds on to effects. The destructor clears the word at 0x218 of the effect it points at.
    class Handle : public MtObject {
        MT_CLASS(Handle)

        Handle();
        virtual ~Handle();

        uGameEffect* unk04; // probably the first of its effects
    };

    char unk210[0x10];
};

} // namespace mercs

#endif
