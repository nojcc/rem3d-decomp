#ifndef ENGINE_C_SCR_COLLISION_MOVE_MATRIX_H
#define ENGINE_C_SCR_COLLISION_MOVE_MATRIX_H

#include "engine/MtObject.h"

namespace nCollision {

// The matrices by which a part of the stage's collision moves. Only the size is known.
class cScrCollisionMoveMatrix : public MtObject {
    MT_CLASS(cScrCollisionMoveMatrix)

    cScrCollisionMoveMatrix();
    virtual ~cScrCollisionMoveMatrix();
    virtual void vf10(MtPropertyList* list);

    char unk04[0x3];
    bool mFlgMoveEnable;
    bool mFlgMatResetSet;
    char unk09[0x1f];
};

} // namespace nCollision

#endif
