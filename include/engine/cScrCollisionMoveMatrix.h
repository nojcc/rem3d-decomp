#ifndef ENGINE_C_SCR_COLLISION_MOVE_MATRIX_H
#define ENGINE_C_SCR_COLLISION_MOVE_MATRIX_H

#include "engine/MtMatrix.h"
#include "engine/MtObject.h"

namespace nCollision {

// The matrices by which a part of the stage's collision moves.
class cScrCollisionMoveMatrix : public MtObject {
    MT_CLASS(cScrCollisionMoveMatrix)

    cScrCollisionMoveMatrix();
    virtual ~cScrCollisionMoveMatrix();
    virtual void vf10(MtPropertyList* list);

    // The functions of the properties.
    MtMatrix FUN_0013c2f0();
    void FUN_0013cba0(const MtMatrix& matrix);
    MtMatrix FUN_0013ca84();
    void FUN_0013b57c(const MtMatrix& matrix);
    MtMatrix FUN_0013cb10();
    void FUN_0013b574(const MtMatrix& matrix);
    MtMatrix FUN_006b6eb4() const;
    void FUN_0013c158(const MtMatrix& matrix);
    void FUN_0013b584(const MtMatrix& matrix, u32 no); // sets the matrix of unk0C[no] and its inverse

    char unk04[0x3];
    bool mFlgMoveEnable;
    bool mFlgMatResetSet;
    char unk09[0x3];
    const MtMatrix* unk0C[3]; // what "Matrix Now", "Matrix Half" and "Matrix Old" show
    const MtMatrix* unk18[3]; // probably their inverses
    char unk24[0x4];
};

} // namespace nCollision

#endif
