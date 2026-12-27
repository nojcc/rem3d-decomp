#ifndef ENGINE_R_CNS_MATRIX_H
#define ENGINE_R_CNS_MATRIX_H

#include "engine/MtMatrix.h"
#include "engine/rConstraint.h"

class rCnsMatrix : public rConstraint {
    MT_CLASS(rCnsMatrix)

    rCnsMatrix() {
        mAttr = 16;
        mJoint = 0;
        mMat = DAT_008edb80;
    }
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "mtx";
    }
    virtual bool vf2C(MtStream& stream);

    u32 mJoint;
    MtMatrix mMat;
};

#endif
