// What a test against the sbcs finds. One static initialiser registers these four classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::SbcInfoBase)
MT_NEW_INSTANCE(sCollision::SbcInfo)
MT_NEW_INSTANCE(sCollision::TriangleInfo)
MT_NEW_INSTANCE(sCollision::SbcLockInfo)

void sCollision::SbcInfoBase::vf10(MtPropertyList*) {
}

void sCollision::SbcInfo::vf18() {
    unk04 = 0xffffffff;
    unk1C = 0xffffffff;
    unk18 = 0;
    unk32 = false;
    unk34 = 0;
    unk40 = 0;
    unk48 = false;
    unk49 = true;
    for (u32 i = 0; i < 4; i++) {
        unk4C[i] = &MtMatrix::identity();
    }
}

sCollision::SbcInfo::SbcInfo() {
    vf18();
}

sCollision::SbcInfo::~SbcInfo() {
    vf18();
}

sCollision::TriangleInfo::TriangleInfo() {
}

sCollision::TriangleInfo::~TriangleInfo() {
}
