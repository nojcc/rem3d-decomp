#ifndef GAME_U_OBJ_MODEL_H
#define GAME_U_OBJ_MODEL_H

#include "game/uCharaBase.h"

namespace mercs {

class cActionCommand;
class cEventCollision;

// The base of the gimmicks: ladders, pulleys, doors and the like. Only what the gimmicks' states use is declared.
class uObjModel : public uCharaBase {
    MT_CLASS(uObjModel)

    uObjModel();
    virtual ~uObjModel();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf8C();
    // Probably which of four ranges a player is in: 0 is the nearest.
    s32 FUN_005a7068(f32 nearRange, f32 middleRange);
    void FUN_005a67f4(f32 value, bool arg);

    char unkD34[0x34];
    cEventCollision* unkD68;
    cActionCommand* unkD6C;
    u8 unkD70; // probably who moves it; 2 is this console
    char unkD71[0xf];
};

} // namespace mercs

#endif
