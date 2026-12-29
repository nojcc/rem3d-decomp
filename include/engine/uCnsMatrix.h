#ifndef ENGINE_U_CNS_MATRIX_H
#define ENGINE_U_CNS_MATRIX_H

#include "engine/MtMatrix.h"
#include "engine/rCnsMatrix.h"
#include "engine/uConstraint.h"

class cDraw;

class uCnsMatrix : public uConstraint {
    MT_CLASS(uCnsMatrix)

    uCnsMatrix();
    virtual ~uCnsMatrix() {
        if (mpCnsMatrixRes) {
            mpCnsMatrixRes->FUN_00697960();
            mpCnsMatrixRes = 0;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res);
    virtual cResource* vf64();

    // The accessors of the property "Joint".
    u32 FUN_001869f4();
    bool FUN_001869fc(u32 no);

    bool unk66;
    bool unk67;
    rCnsMatrix* mpCnsMatrixRes;
    u32 mJointNo;
    MtMatrix mMat;
};

#endif
