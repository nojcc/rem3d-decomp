#ifndef GAME_U_TREASURE_BOX_C_H
#define GAME_U_TREASURE_BOX_C_H

#include "game/uTreasureBoxBase.h"

namespace mercs {

class uTreasureBoxC : public uTreasureBoxBase {
    MT_CLASS(uTreasureBoxC)

    virtual ~uTreasureBoxC();
    virtual Unk004e8b24List vf70() const;
    virtual u32 vfC0();
};

} // namespace mercs

#endif
