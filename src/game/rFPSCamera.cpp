#include "game/rFPSCamera.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

namespace mercs {

rFPSCamera::MyDTI rFPSCamera::DTI("rFPSCamera", dtiOf<rCameraBase>(), sizeof(rFPSCamera), 0, 0, 0, 1);
rFPSCamera::cElement::MyDTI rFPSCamera::cElement::DTI("rFPSCamera::cElement", dtiOf<rCameraBase::cInterp>(),
                                                      sizeof(rFPSCamera::cElement), 0, 0, 0, 1);

MT_NEW_INSTANCE(rFPSCamera)
MT_NEW_INSTANCE(rFPSCamera::cElement)

void rFPSCamera::vf44(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic));
    list->FUN_002234b8(MtProperty(this, "mArray", mArray));
}

bool rFPSCamera::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    mMagic = reader.vf0C();
    if (mMagic != 0x004d4346) { // "FCM"
        return false;
    }
    u32 num = reader.vf0C();
    for (u32 i = 0; i < num; i++) {
        cElement* element = new cElement;
        mArray.push(element);
        if (!element->vf18(reader)) {
            return false;
        }
    }
    return true;
}

const char* rFPSCamera::getExt() const {
    return "fcm";
}

void rFPSCamera::cElement::vf10(MtPropertyList* list) {
    cInterp::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mFov", &mFov));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos));
    list->FUN_002234b8(MtProperty(this, "mRotate", &mRotate));
    list->FUN_002234b8(MtProperty(this, "mPartsSetting", mPartsSetting, MtProperty::ATTR_4));
}

bool rFPSCamera::cElement::vf18(Unk001de250& reader) {
    if (!cInterp::vf18(reader)) {
        return false;
    }
    mFov = reader.vf20();
    if (reader.FUN_001ddd30(&mPos, sizeof(mPos)) != sizeof(mPos) ||
        reader.FUN_001ddd30(&mRotate, sizeof(mRotate)) != sizeof(mRotate) || !mPartsSetting.vf18(reader)) {
        return false;
    }
    return true;
}

rFPSCamera::~rFPSCamera() {
    mArray.deleteAll();
}

} // namespace mercs
