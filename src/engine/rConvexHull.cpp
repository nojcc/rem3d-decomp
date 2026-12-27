#include "engine/rConvexHull.h"
#include "engine/Unk001de250.h"
#include "engine/MtPropertyList.h"

MT_NEW_INSTANCE(rConvexHull)

rConvexHull::~rConvexHull() {
    vf3C();
}

void rConvexHull::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

bool rConvexHull::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    mMagic = reader.vf0C();
    u8 version = reader.vf0C();
    mVersion = version;
    if (mMagic != 0x4c5548 || version != 2) {
        return false;
    }
    unk68 = reader.vf0C();
    if (unk6C) {
        DTI.getAllocator()->memFree(unk6C);
        unk6C = 0;
    }
    unk6C = static_cast<MtVector3*>(DTI.getAllocator()->memAlloc(unk68 * sizeof(MtVector3), 16));
    for (u32 i = 0; i < unk68; i++) {
        unk6C[i].x = reader.FUN_001ddff0();
        unk6C[i].y = reader.FUN_001ddff0();
        unk6C[i].z = reader.FUN_001ddff0();
    }
    if (unk70) {
        DTI.getAllocator()->memFree(unk70);
        unk70 = 0;
    }
    unk70 = static_cast<u32*>(DTI.getAllocator()->memAlloc(unk68 * sizeof(u32), 16));
    for (u32 i = 0; i < unk68; i++) {
        unk70[i] = reader.vf0C();
    }
    unk74 = reader.vf0C();
    if (unk78) {
        DTI.getAllocator()->memFree(unk78);
        unk78 = 0;
    }
    unk78 = static_cast<u32*>(DTI.getAllocator()->memAlloc(sizeof(u32) * unk74 * unk68, 16));
    for (u32 i = 0; i < unk68; i++) {
        for (u32 j = 0; j < unk70[i]; j++) {
            unk78[i * unk74 + j] = reader.vf0C();
        }
    }
    mBox.max.x = reader.FUN_001ddff0();
    mBox.max.y = reader.FUN_001ddff0();
    mBox.max.z = reader.FUN_001ddff0();
    mBox.min.x = reader.FUN_001ddff0();
    mBox.min.y = reader.FUN_001ddff0();
    mBox.min.z = reader.FUN_001ddff0();
    mSphere.pos.x = reader.FUN_001ddff0();
    mSphere.pos.y = reader.FUN_001ddff0();
    mSphere.pos.z = reader.FUN_001ddff0();
    mSphere.r = reader.FUN_001ddff0();
    return true;
}

void rConvexHull::vf3C() {
    if (unk78) {
        DTI.getAllocator()->memFree(unk78);
        unk78 = 0;
    }
    if (unk70) {
        DTI.getAllocator()->memFree(unk70);
        unk70 = 0;
    }
    if (unk6C) {
        DTI.getAllocator()->memFree(unk6C);
        unk6C = 0;
    }
    unk68 = 0;
    unk74 = 0;
    mBox.max = DAT_008edab0;
    mBox.min = DAT_008edab0;
    mSphere.pos.x = DAT_008edab0.x;
    mSphere.pos.y = DAT_008edab0.y;
    mSphere.pos.z = DAT_008edab0.z;
    mSphere.r = 0.0f;
}
