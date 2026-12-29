#include "game/rStartPosition.h"

#include "engine/MtPropertyList.h"

namespace mercs {

MT_NEW_INSTANCE(rStartPosition)

MT_NEW_INSTANCE(rStartPosition::PointData)

void rStartPosition::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPointArray", mPointArray));
}

void rStartPosition::PointData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Player00", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Position00", &mPosition[0]));
    list->FUN_002234b8(MtProperty(this, "Angle00", &mAngle[0]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Player01", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Position01", &mPosition[1]));
    list->FUN_002234b8(MtProperty(this, "Angle01", &mAngle[1]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

rStartPosition::PointData::~PointData() {
}

} // namespace mercs
