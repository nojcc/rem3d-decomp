#ifndef GAME_U_MERCE_THINK_H
#define GAME_U_MERCE_THINK_H

#include "game/uEnemyThink.h"

namespace mercs {

class uMerceThink : public uEnemyThink {
    MT_CLASS(uMerceThink)

    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50() {
    } // removed from every vtable in the image
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68() {
    } // empty here; the classes below have their own
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();

    char unk38[0x10];
    f32 unk48; // probably the time spent on the current action
    char unk4C[0x1c];
};

} // namespace mercs

#endif
