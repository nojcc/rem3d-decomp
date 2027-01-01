#ifndef GAME_U_IT_GREEN_PLANT_H
#define GAME_U_IT_GREEN_PLANT_H

#include "game/uItem.h"

namespace mercs {

// The green plant.
class uItGreenPlant : public uItem {
    MT_CLASS(uItGreenPlant)

    virtual ~uItGreenPlant();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
