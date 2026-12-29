// The game's items.
#include "game/sItem.h"
#include "game/sNetworkManage.h"

namespace mercs {

s32 sItem::UnkE4::FUN_0055fa24(uCharaBase* owner) {
    if (!unk04 || !owner) {
        return 0;
    }
    u32 side = 0;
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        if ((sNetworkManage::getInstance()->FUN_005e35cc() && owner->FUN_006fc884()) ||
            (!sNetworkManage::getInstance()->FUN_005e35cc() && owner->FUN_006fcb10())) {
            side = 1;
        }
    }
    s32 num = 0;
    for (s32 i = 0; i < 10; i++) {
        if (unk08[side][i]->getMoveLine() == 127) {
            num++;
        }
    }
    return num;
}

uWeapon* sItem::vf2C(u32 no) {
    return unk40[no];
}

bool sItem::vf28(u32 no, uWeapon* weapon) {
    bool result = false;
    if (no < 30) {
        unk40[no] = weapon;
        result = true;
    }
    return result;
}

void sItem::vf10(MtPropertyList* list) {
}

} // namespace mercs
