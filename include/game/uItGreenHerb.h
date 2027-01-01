#ifndef GAME_U_IT_GREEN_HERB_H
#define GAME_U_IT_GREEN_HERB_H

#include "game/uItem.h"

namespace mercs {

// The green herb.
class uItGreenHerb : public uItem {
    MT_CLASS(uItGreenHerb)

    virtual ~uItGreenHerb();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
};

} // namespace mercs

#endif
