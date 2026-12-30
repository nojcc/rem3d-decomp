#include "engine/rGrass2.h"
#include "engine/MtStream.h"
#include "engine/nDrawResource.h"

rGrass2::MyDTI rGrass2::DTI("rGrass2", dtiOf<cResource>(), sizeof(rGrass2));
rGrass2Setting::MyDTI rGrass2Setting::DTI("rGrass2Setting", dtiOf<cResource>(), sizeof(rGrass2Setting));

MT_NEW_INSTANCE(rGrass2)
MT_NEW_INSTANCE(rGrass2Setting)

extern const MtVector4 DAT_008e5208;

void rGrass2Setting::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "mSettingList", mSettingList[0], MtProperty::ATTR_ARRAY | MtProperty::ATTR_READ_ONLY, 8));
}

#ifdef NON_MATCHING
// 00230714. 5 words differ: the original adds the offset of the settings to the object once, before the loop, and
// makes the accumulated result 0 or 1 again after each call.
bool rGrass2Setting::vf2C(MtStream& stream) {
    u32 count = 0;
    stream.vf34(&count, sizeof(count));
    if (count != 8) {
        return false;
    }
    bool result = true;
    for (u32 i = 0; i < count; i++) {
        rGrass::cSetting& setting = mSettingList[i];
        result &= setting.vf18(stream);
    }
    return result;
}
#endif

void rGrass2::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mOnlineMode", &mOnlineMode, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mChannelMask", &mChannelMask, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDensity", &mDensity, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mClusterSize", &mClusterSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAxisBlend", &mAxisBlend, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAxisOffset", &mAxisOffset, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMinThreshold", &mMinThreshold, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMaxThreshold", &mMaxThreshold, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMinScale", &mMinScale, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMaxScale", &mMaxScale, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpSetting", "resource", reinterpret_cast<cResource**>(mpSetting),
                                  MtProperty::ATTR_ARRAY | MtProperty::ATTR_READ_ONLY, 3));
    list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB, MtProperty::ATTR_READ_ONLY));
}

#ifdef NON_MATCHING
// 006579e8. About 40 words differ: the original loads the address of the empty box once and uses fewer registers.
void rGrass2::Unk00657ac0::FUN_006579e8() {
    unk08 = 0;
    unk04 = 0;
    for (u32 i = 0; i < 3; i++) {
        unk0C[i] = 0;
    }
    for (u32 i = 0; i < 5; i++) {
        for (u32 j = 0; j < 5; j++) {
            Unk006573f4& cell = mCells[i][j];
            cell.mAABB = DAT_00916628;
            for (u32 k = 0; k < 3; k++) {
                cell.unk20[k][0] = 0;
                cell.unk20[k][1] = 0;
            }
        }
    }
    nDraw::releaseDrawResource(mpVertexBuffer);
    unk18 = false;
}
#endif

rGrass2::Unk00657ac0::Unk00657ac0() {
    unk08 = 0;
    unk04 = 0;
    for (u32 i = 0; i < 3; i++) {
        unk0C[i] = 0;
    }
    mpVertexBuffer = 0;
    unk598 = 0;
    unk18 = false;
}

#ifdef NON_MATCHING
// 00657b50 and 00657b10. The original calls FUN_006579e8 here; ours has its body in line.
rGrass2::Unk00657ac0::~Unk00657ac0() {
    FUN_006579e8();
}
#endif

rGrass2::Unk00657fd8::Unk00657fd8() {
    mPieceCount = 0;
    mpPieces = 0;
    unk48 = 0.0;
    mpPatch = 0;
    for (u32 i = 0; i < 3; i++) {
        unk38[i] = 0;
    }
}

rGrass2::Unk00657fd8::~Unk00657fd8() {
    if (mpPatch) {
        delete mpPatch;
        mpPatch = 0;
    }
    if (mpPieces) {
        delete[] mpPieces;
        mpPieces = 0;
    }
}

rGrass2::Unk00658220::Unk00658220() {
}

MtVector3 rGrass2::Unk00658220::FUN_006580c4(f32 u, f32 v) const {
    return (MtVector3(unk00[1]) - MtVector3(unk00[0])) * u + (MtVector3(unk00[2]) - MtVector3(unk00[0])) * v +
           MtVector3(unk00[0]);
}

MtVector3 rGrass2::Unk00658220::FUN_00658164(f32 u, f32 v) const {
    MtVector3 e1(unk00[1]);
    e1 -= MtVector3(unk00[0]);
    MtVector3 e2(unk00[2]);
    e2 -= MtVector3(unk00[0]);
    return MtCross(e1, e2).getNormalized();
}

MtVector4 rGrass2::vf48() {
    return DAT_008e5208;
}

#ifdef NON_MATCHING
// 0065913c. 7 words differ: the original keeps the object and the zero in each other's registers.
rGrass2::~rGrass2() {
    if (mpClusters) {
        delete[] mpClusters;
        mpClusters = 0;
    }
    for (u32 i = 0; i < 3; i++) {
        releaseResource(mpSetting[i]);
    }
}
#endif
