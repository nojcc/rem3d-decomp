#ifndef GAME_U_TREASURE_BOX_H
#define GAME_U_TREASURE_BOX_H

#include "game/uTreasureBoxBase.h"

namespace mercs {

// A treasure box.
class uTreasureBox : public uTreasureBoxBase {
    MT_CLASS(uTreasureBox)

    virtual ~uTreasureBox();
    virtual Unk004e8b24List vf70() const;
    virtual u32 vfC0();
};

} // namespace mercs

#endif
