#include "engine/uSoundMotionSe.h"

#include "engine/MtPropertyList.h"
#include "engine/rSoundMotionSe.h"
#include "engine/sLtSound.h"
#include "engine/uModel.h"

uSoundMotionSe::MyDTI uSoundMotionSe::DTI("uSoundMotionSe", dtiOf<cUnit>(), sizeof(uSoundMotionSe));

cResource* uSoundMotionSe::FUN_0023a5bc() {
    return mpMotionSe;
}

void uSoundMotionSe::FUN_0023a5c4(rSoundMotionSe* resource) {
    releaseResource(mpMotionSe);
    if (resource) {
        mpMotionSe = resource;
        mpMotionSe->FUN_00697924();
    }
}

void uSoundMotionSe::vf18() {
    vf40();
}

void uSoundMotionSe::vf20() {
    FUN_0023a854();
    FUN_0023a668();
}

#ifdef NON_MATCHING
// 22 words differ: the original places the branch that takes the model's position directly after the one that takes
// the joint's, and stores the vector's padding once after both. Here that branch is moved behind the calls.
void uSoundMotionSe::FUN_0023a668() {
    if (mpTarModel && mpMotionSe) {
        s32 last = unk31 + unk32 - 1;
        MtVector3 pos;
        if (last <= 0) {
            return;
        }
        for (u8 i = 0; i < MOTION_NUM; i++) {
            if (unk40 & (1 << i)) {
                u32 trigger = unk84[i];
                for (u32 n = unk31; n <= last; n++) {
                    if (!((trigger >> n) & 1) || FUN_0023af0c(n - unk31)) {
                        continue;
                    }
                    const rMotionList::Sequence* sequence = mpTarModel->getSequence(i, unk30);
                    u32 id = sequence ? sequence->unk00[n] : 0;
                    rSoundMotionSe::cSoundMotionSeData* data = mpMotionSe->FUN_00232c44(id);
                    if (!data) {
                        continue;
                    }
                    const rSoundMotionSe::cSoundMotionSeData::Param* param = data->getParam();
                    if (!param) {
                        continue;
                    }
                    cResource* request = data->mpSoundRequest;
                    s32 jointNo = param->mSeJointID;
                    u32 requestId = param->mSeReqID;
                    if (!request) {
                        continue;
                    }
                    if (jointNo >= 0) {
                        uModel::Joint* joint = mpTarModel->getJoint(jointNo);
                        if (!joint) {
                            continue;
                        }
                        pos = MtVector3(joint->unk08.v[3]);
                    } else {
                        pos = mpTarModel->getPos();
                    }
                    if (param->mSeJointAttachFlag == true) {
                        vf4C(request, requestId, mpTarModel, mpTarModel, jointNo);
                    } else {
                        vf48(request, requestId, mpTarModel, pos);
                    }
                }
            }
        }
    }
}
#endif

void uSoundMotionSe::FUN_0023a854() {
    if (mpTarModel) {
        for (u32 i = 0; i < MOTION_NUM; i++) {
            unk64[i] = unk44[i];
            unk44[i] = mpTarModel->getSequenceValue(i, unk30);
            unk84[i] = unk44[i] & ~unk64[i];
        }
    }
}

void uSoundMotionSe::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpTarModel", reinterpret_cast<MtObject**>(&mpTarModel), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "MotionSe", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uSoundMotionSe::FUN_0023a5bc),
                                  reinterpret_cast<MtProperty::SetResource>(&uSoundMotionSe::FUN_0023a5c4)));
    list->FUN_002234b8(MtProperty(this, "SE_MUTE", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mpDebugSeMute", mpDebugSeMute, MtProperty::ATTR_ARRAY, unk32));
    list->FUN_002234b8(MtProperty(this, "All ON", static_cast<MtProperty::Func>(&uSoundMotionSe::FUN_0023ae8c),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "All OFF", static_cast<MtProperty::Func>(&uSoundMotionSe::FUN_0023aecc),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "All REVERS", static_cast<MtProperty::Func>(&uSoundMotionSe::FUN_0023af48),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mDebugIgnoreAttributeSe", &mDebugIgnoreAttributeSe));
    list->FUN_002234b8(MtProperty(this, "mDebugAttributeId", &mDebugAttributeId));
    list->FUN_002234b8(MtProperty(this, "mDebugMotSelect", &mDebugMotSelect));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBase", &mDebugMotBase));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend1", &mDebugMotBlend1));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend2", &mDebugMotBlend2));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend3", &mDebugMotBlend3));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend4", &mDebugMotBlend4));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend5", &mDebugMotBlend5));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend6", &mDebugMotBlend6));
    list->FUN_002234b8(MtProperty(this, "mDebugMotBlend7", &mDebugMotBlend7));
    list->FUN_002234b8(MtProperty(this, "mDebugHitInfo", &mDebugHitInfo));
}

void uSoundMotionSe::FUN_0023ae8c() {
    for (u32 i = 0; i < unk32; i++) {
        mpDebugSeMute[i] = true;
    }
}

void uSoundMotionSe::FUN_0023aecc() {
    for (u32 i = 0; i < unk32; i++) {
        mpDebugSeMute[i] = false;
    }
}

s8 uSoundMotionSe::FUN_0023af0c(u32 no) {
    if (no < 16 && mpDebugSeMute) {
        return mpDebugSeMute[no];
    }
    return 0;
}

void uSoundMotionSe::vf40() {
    unk30 = 0;
    unk31 = 0;
    unk32 = 0;
    mpDebugSeMute = 0;
}

void uSoundMotionSe::FUN_0023af48() {
    for (u32 i = 0; i < unk32; i++) {
        mpDebugSeMute[i] = !mpDebugSeMute[i];
    }
}

void uSoundMotionSe::vf4C(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_00691824(se, id, owner, model, joint, 0, 0);
    }
}

void uSoundMotionSe::vf48(cResource* se, u32 id, MtObject* owner, const MtVector3& pos) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_006918d8(se, id, owner, &pos, 0, 0);
    }
}

uSoundMotionSe::uSoundMotionSe() {
    mpTarModel = 0;
    mpMotionSe = 0;
    unk40 = 1;
    mpDebugSeMute = 0;
    mDebugIgnoreAttributeSe = false;
    mDebugAttributeId = 0;
    mDebugMotSelect = false;
    mDebugMotBase = true;
    mDebugMotBlend1 = false;
    mDebugMotBlend2 = false;
    mDebugMotBlend3 = false;
    mDebugMotBlend4 = false;
    mDebugMotBlend5 = false;
    mDebugMotBlend6 = false;
    mDebugMotBlend7 = false;
    mDebugHitInfo = false;
    for (u32 i = 0; i < MOTION_NUM; i++) {
        unk44[i] = 0;
        unk64[i] = 0;
        unk84[i] = 0;
    }
}

MT_NEW_INSTANCE(uSoundMotionSe)

uSoundMotionSe::~uSoundMotionSe() {
    releaseResource(mpMotionSe);
    if (mpDebugSeMute) {
        delete[] mpDebugSeMute;
    }
}
