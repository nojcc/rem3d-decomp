#include "game/uActionIcon.h"
#include "engine/MtPropertyList.h"

namespace mercs {

#ifdef NON_MATCHING
void uActionIcon::cIconParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mType", reinterpret_cast<s32*>(&mType)));
    list->FUN_002234b8(MtProperty(this, "mIconPos", &mIconPos));
    list->FUN_002234b8(MtProperty(this, "mIconNormal", &mIconNormal));
    list->FUN_002234b8(MtProperty(this, "mpParent", &mpParent, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
}
#endif

uActionIcon::cIconParam::cIconParam()
    : mType(0), mIconPos(DAT_008edab0), mIconNormal(DAT_008edb00), mpParent(0), mParentNo(-1) {
}

uActionIcon::cIconParam::~cIconParam() {
}

} // namespace mercs
