#ifndef GAME_U_PCS_CHARA_H
#define GAME_U_PCS_CHARA_H

#include "game/uPcs.h"

namespace mercs {

class uCharaBase;

// The uPcs of a character. The names here that no registration gives are ours.
class uPcsChara : public uPcs {
    MT_CLASS(uPcsChara)

    uPcsChara() : unk3C(-1), unk40(0) {
    }
    virtual ~uPcsChara();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();

    s32 unk3C;         // probably the serial number of the character
    uCharaBase* unk40; // the character with that number
};

class uPcsPlayerMain : public uPcsChara {
    MT_CLASS(uPcsPlayerMain)

    virtual ~uPcsPlayerMain();
    virtual void vf18();
};

class uPcsPlayerSub0 : public uPcsChara {
    MT_CLASS(uPcsPlayerSub0)

    virtual ~uPcsPlayerSub0();
    virtual void vf18();
};

class uPcsPlayerSub1 : public uPcsChara {
    MT_CLASS(uPcsPlayerSub1)

    virtual ~uPcsPlayerSub1();
    virtual void vf18();
};

} // namespace mercs

#endif
