#ifndef GAME_U_MERCE_THINK_H
#define GAME_U_MERCE_THINK_H

#include "game/uEnemyThink.h"

namespace mercs {

class uCharaBase;

class uMerceThink : public uEnemyThink {
    MT_CLASS(uMerceThink)

    uMerceThink();
    virtual ~uMerceThink();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf40();
    virtual void vf44(uCharaBase* target);
    virtual void vf48();
    virtual void vf4C(u32 no, u32 arg, const void* param); // probably enters the action of a number
    virtual void vf50() {
    } // removed from every vtable in the image
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68() {
    } // empty here; the classes below have their own
    virtual u32 vf6C();
    virtual u32 vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();

    void FUN_004fd31c();
    void FUN_004fd8d4();
    bool FUN_004fda6c(uCharaBase* chara);

    uCharaBase* unk38; // the character it thinks for
    u8 unk3C;
    bool unk3D;
    char unk3E[2];
    u32 unk40; // probably the number of the current action
    char unk44[4];
    f32 unk48; // probably the time spent on the current action
    char unk4C[0x1c];
};

} // namespace mercs

#endif
