#include "game/cCameraBase.h"

#include "engine/MtPropertyList.h"
#include "game/rCameraBase.h"
#include "game/uCameraManage.h"

namespace mercs {

cCameraBase::MyDTI cCameraBase::DTI("cCameraBase", dtiOf<MtObject>(), sizeof(cCameraBase), 0, 1, 0, 1);

cCameraBase::cCameraBase() : unk48(0) {
}

cCameraBase::cCameraBase(s32 cameraID, uCameraManage* manage)
    : mCameraID(cameraID), mFarPlane(4000000.0f), mNearPlane(16.0f), mFov(40.0f), mCameraPos(DAT_008edab0),
      mCameraUp(DAT_008edaf0), mTargetPos(DAT_008edb00), unk48(manage), unk50(DAT_008edb80), unk90(-1), unk94(-1),
      mDepthRange(2.4f), mDepthLevel(49.3f), mDepthBias(1.0f) {
}

cCameraBase::~cCameraBase() {
}

MtObject* cCameraBase::MyDTI::newInstance() const {
    return 0;
}

void cCameraBase::vf50(MtMatrix* out) {
    out->FUN_0066d114(unk48->getNearPlane(), unk48->getFarPlane(), unk48->getFov() * (3.141593f / 180.0f),
                      unk48->getAspect());
}

void cCameraBase::vf4C(MtMatrix* out) {
    out->FUN_0066c6f8(unk48->getCameraPos(), unk48->getTargetPos(), unk48->getCameraUp());
}

void cCameraBase::vf3C(s32 cameraNo) {
    if (unk90 != cameraNo) {
        if (rCameraBase* resource = vf38()) {
            if (resource->vf48() <= static_cast<u32>(cameraNo)) {
                cameraNo = -1;
            }
            if (unk94 == -1 || unk94 == unk90) {
                unk48->FUN_005be9a4(13, true);
                unk94 = unk90;
            }
            unk90 = cameraNo;
        }
    }
}

#ifdef NON_MATCHING
// 005b570c. Only difference: the original has four more bytes of constant data before the pointers to members.
void cCameraBase::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mCameraID", &mCameraID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mFov", &mFov));
    list->FUN_002234b8(MtProperty(this, "mCameraPos", &mCameraPos));
    list->FUN_002234b8(MtProperty(this, "mCameraUp", &mCameraUp));
    list->FUN_002234b8(MtProperty(this, "mTargetPos", &mTargetPos));
    list->FUN_002234b8(
        MtProperty(this, "mCameraNo", MtProperty::TYPE_S32, &cCameraBase::FUN_00711f24, &cCameraBase::FUN_005b5bc0));
    list->FUN_002234b8(MtProperty(this, "mNearPlane", &mNearPlane));
    list->FUN_002234b8(MtProperty(this, "mFarPlane", &mFarPlane));
    list->FUN_002234b8(MtProperty(this, "Depth", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDepthRange", &mDepthRange));
    list->FUN_002234b8(MtProperty(this, "mDepthLevel", &mDepthLevel));
    list->FUN_002234b8(MtProperty(this, "mDepthBias", &mDepthBias));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}
#endif

rCameraBase* cCameraBase::FUN_005b5bb8() {
    return 0;
}

void cCameraBase::FUN_005b5bc0(s32 cameraNo) {
    vf3C(cameraNo);
}

MtObject* cCameraBase::vf44() {
    s32 index = unk48->mCameraIdx;
    cCameraBase* camera = index == -1 ? 0 : unk48->FUN_005becf0(index);
    MtObject* element = 0;
    if (camera) {
        if (rCameraBase* resource = camera->vf38()) {
            element = resource->vf4C(camera->vf40());
        }
    }
    return element;
}

void cCameraBase::vf28() {
    if (unk48 && unk48->mpParent) {
        unk50 = unk48->mpParent->unkB0;
    } else {
        unk50 = DAT_008edb80;
    }
}

s32 cCameraBase::vf40() const {
    return unk90;
}

} // namespace mercs
