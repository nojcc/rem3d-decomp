#include "game/rLodParam.h"

#include "engine/MtPropertyList.h"

namespace mercs {

MT_NEW_INSTANCE(rLodParam::cParam)

void rLodParam::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "magic", &mMagic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "num", &mNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "data", mData, MtProperty::ATTR_READ_ONLY));
}

void rLodParam::cParam::vf10(MtPropertyList* list) {
    // Lod範囲: LOD ranges
    list->FUN_002234b8(MtProperty(this, "Lod\x94\xcd\x88\xcd", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    // Higモデル範囲(以内)(cm): range of the high model (within) (cm)
    list->FUN_002234b8(
        MtProperty(this, "Hig\x83\x82\x83\x66\x83\x8b\x94\xcd\x88\xcd(\x88\xc8\x93\xe0)(cm)", &unk04.high));
    // Lowモデル範囲(以上)(cm): range of the low model (from) (cm)
    list->FUN_002234b8(
        MtProperty(this, "Low\x83\x82\x83\x66\x83\x8b\x94\xcd\x88\xcd(\x88\xc8\x8f\xe3)(cm)", &unk04.low));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

} // namespace mercs
