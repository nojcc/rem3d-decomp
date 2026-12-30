#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "game/cBioItemPack.h"
#include "game/uCharaBase.h"

namespace mercs {

class cSkillManager;
class uCameraManage;

class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    uCameraManage* FUN_005861c4(); // the camera it is seen through
    void FUN_00588f94(u32 arg);
    bool FUN_0058322c();
    bool FUN_0070d894(u32 no) const; // probably whether it may begin an action, of two kinds
    bool FUN_0070d968() const;
    void FUN_005a9978();

    char unkD34[0x14];
    u8 unkD48;
    u8 unkD49;
    u8 unkD4A;
    char unkD4B[0x91];
    cBioItemPack* unkDDC;
    char unkDE0[0x22c];
    cSkillManager* unk100C;
};

} // namespace mercs

#endif
