#include "game/cItem.h"

namespace mercs {

MT_NEW_INSTANCE(cItem)

cItem::~cItem() {
}

void cItem::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "\x92l", &mValue)); // 値
}

cItem::cItem() : unk04(0), mValue(0) {
}

} // namespace mercs
