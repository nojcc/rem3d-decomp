#include "game/uEnemyThink.h"
#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"

namespace mercs {

MT_ALIGNED_NEW(uCallThink)

MT_NEW_INSTANCE(uCallThink)

uCallThink::uCallThink() : unk30(0), unk34(0) {
}

uCallThink::~uCallThink() {
}

void uCallThink::vf18() {
    cUnit::vf18();
}

void uCallThink::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    unk30 = nullptr;
}

void uCallThink::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "uCallThink", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "stateManger", reinterpret_cast<MtObject**>(&unk30)));
    list->FUN_002234b8(MtProperty(this, "mThinkMode", reinterpret_cast<s32*>(&unk34)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

} // namespace mercs
