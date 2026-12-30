#ifndef GAME_U_SUB_BG_UNION_H
#define GAME_U_SUB_BG_UNION_H

#include "engine/cUnit.h"

class rTexture;

namespace mercs {

// Probably the picture behind the lower screen's menus.
class uSubBG_Union : public cUnit {
    MT_CLASS(uSubBG_Union)

    virtual ~uSubBG_Union();
    virtual void vf2C(cDraw* context);

    rTexture* mpTexture;
};

} // namespace mercs

#endif
