#include "game/rScopeCamera.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

namespace mercs {

rScopeCamera::MyDTI rScopeCamera::DTI("rScopeCamera", dtiOf<cResource>(), sizeof(rScopeCamera), 0, 0, 0, 1);
rScopeCamera::cElement::MyDTI rScopeCamera::cElement::DTI("rScopeCamera::cElement", dtiOf<rCameraBase::cInterp>(),
                                                          sizeof(rScopeCamera::cElement), 0, 0, 0, 1);

MT_NEW_INSTANCE(rScopeCamera)
MT_NEW_INSTANCE(rScopeCamera::cElement)

void rScopeCamera::vf44(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic));
    list->FUN_002234b8(MtProperty(this, "mZoomSpeed", &mZoomSpeed));
    list->FUN_002234b8(MtProperty(this, "mArray", mArray));
}

bool rScopeCamera::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    mMagic = reader.vf0C();
    if (mMagic != 0x004d4353) { // "SCM"
        return false;
    }
    mZoomSpeed = reader.FUN_001ddff0();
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

const char* rScopeCamera::getExt() const {
    return "scm";
}

void rScopeCamera::cElement::vf10(MtPropertyList* list) {
    cInterp::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Lerp", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mLookLength", &mLookLength));
    list->FUN_002234b8(MtProperty(this, "mLookMargin", &mLookMargin));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "mPeekSec", &mPeekSec));
    list->FUN_002234b8(MtProperty(this, "mPeekLength", &mPeekLength));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "Zoom(Fov)", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mZoomMin", &mZoomMin));
    list->FUN_002234b8(MtProperty(this, "mZoomMax", &mZoomMax));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
}

bool rScopeCamera::cElement::vf18(Unk001de250& reader) {
    if (!cInterp::vf18(reader)) {
        return false;
    }
    mLookLength = reader.vf20();
    mLookMargin = reader.vf20();
    if (reader.FUN_001ddd30(&mOffset, sizeof(mOffset)) != sizeof(mOffset)) {
        return false;
    }
    mPeekSec = reader.vf20();
    mPeekLength = reader.vf20();
    mZoomMin = reader.vf20();
    mZoomMax = reader.vf20();
    return true;
}

rScopeCamera::~rScopeCamera() {
    mArray.deleteAll();
}

} // namespace mercs
