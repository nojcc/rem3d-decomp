#include "game/uEnemyThink.h"
#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"

namespace mercs {

MT_ALIGNED_NEW(uCallThink)

MT_NEW_INSTANCE(uCallThink)

uCallThink::uCallThink() : stateManger(0), mThinkMode(0) {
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
    stateManger = nullptr;
}

void uCallThink::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "uCallThink", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "stateManger", reinterpret_cast<MtObject**>(&stateManger)));
    list->FUN_002234b8(MtProperty(this, "mThinkMode", reinterpret_cast<s32*>(&mThinkMode)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

} // namespace mercs
