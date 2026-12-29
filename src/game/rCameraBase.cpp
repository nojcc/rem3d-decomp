#include "game/rCameraBase.h"

#include "engine/MtPropertyList.h"

namespace mercs {

rCameraBase::MyDTI rCameraBase::DTI("rCameraBase", dtiOf<cResource>(), sizeof(rCameraBase), 0, 0, 0, 1);
rCameraBase::cInterp::MyDTI rCameraBase::cInterp::DTI("rCameraBase::cInterp", dtiOf<MtObject>(),
                                                      sizeof(rCameraBase::cInterp), 0, 0, 0, 1);
rCameraBase::cPartsSetting::MyDTI rCameraBase::cPartsSetting::DTI("rCameraBase::cPartsSetting", dtiOf<MtObject>(),
                                                                  sizeof(rCameraBase::cPartsSetting), 0, 0, 0, 1);

MT_NEW_INSTANCE(rCameraBase)
MT_NEW_INSTANCE(rCameraBase::cInterp)
MT_NEW_INSTANCE(rCameraBase::cPartsSetting)

void rCameraBase::cPartsSetting::vf10(MtPropertyList* list) {
    u32 attr = 0;
    if (unk04 & 16) {
        attr = MtProperty::ATTR_READ_ONLY;
    }
    list->FUN_002234b8(MtProperty(this, "mNameCrc", &mNameCrc, attr));
}

bool rCameraBase::cPartsSetting::vf18(Unk001de250& reader) {
    mNameCrc = reader.vf0C();
    return true;
}

rCameraBase::cPartsSetting::cPartsSetting() : unk04(0), mNameCrc(0) {
}

rCameraBase::cPartsSetting::~cPartsSetting() {
}

rCameraBase::rCameraBase() : mArray(false) {
}

void rCameraBase::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    vf44(list);
}

MtObject* rCameraBase::vf4C(s32 no) {
    if (static_cast<s32>(mArray.mLength) <= no) {
        return 0;
    }
    return mArray.mpArray[no];
}

rCameraBase::~rCameraBase() {
    mArray.deleteAll();
}

rCameraBase::cInterp::cInterp()
    : mLagInterpGamma(0.75f), mLagMainGamma(0.75f), mLagWaitEpsilon(0.0f), mLagMoveEpsilon(0.0f), mInterpSec(0.0f),
      mHermiteCurve(DAT_008e5740) {
}

rCameraBase::cInterp::~cInterp() {
}

#ifdef NON_MATCHING
// 005b92fc. Only difference: the original's constant table has one more entry before the pointers to members.
void rCameraBase::cInterp::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Interp", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLagInterpGamma", &mLagInterpGamma));
    list->FUN_002234b8(MtProperty(this, "mLagMainGamma", &mLagMainGamma));
    list->FUN_002234b8(MtProperty(this, "mLagWaitEpsilon", &mLagWaitEpsilon));
    list->FUN_002234b8(MtProperty(this, "mLagMoveEpsilon", &mLagMoveEpsilon));
    list->FUN_002234b8(MtProperty(this, "mInterpSec", &mInterpSec));
    list->FUN_002234b8(MtProperty(this, "mHermiteCurve", &mHermiteCurve, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

bool rCameraBase::cInterp::vf18(Unk001de250& reader) {
    mLagInterpGamma = reader.vf20();
    mLagMainGamma = reader.vf20();
    mLagWaitEpsilon = reader.vf20();
    mLagMoveEpsilon = reader.vf20();
    mInterpSec = reader.vf20();
    if (reader.FUN_001ddd30(&mHermiteCurve, sizeof(mHermiteCurve)) != sizeof(mHermiteCurve)) {
        return false;
    }
    return true;
}

} // namespace mercs
