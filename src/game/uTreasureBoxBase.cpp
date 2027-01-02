#include "game/uTreasureBoxBase.h"

namespace mercs {

MT_NEW_INSTANCE(uTreasureBoxBase)

uTreasureBoxBase::uTreasureBoxBase() : unkD90(0) {
}

uTreasureBoxBase::~uTreasureBoxBase() {
}

void uTreasureBoxBase::vf10(MtPropertyList* list) {
    uObjModel::vf10(list);
}

void uTreasureBoxBase::vf24() {
    uCharaBase::vf24();
}

void uTreasureBoxBase::vf2C(cDraw* context) {
    uObjModel::vf2C(context);
}

void uTreasureBoxBase::vf88() {
    uCharaBase::vf88();
    unkD80.FUN_005e5334();
}

void uTreasureBoxBase::vf8C() {
    uObjModel::vf8C();
}

void uTreasureBoxBase::vf90() {
    uCharaBase::vf90();
}

u32 uTreasureBoxBase::vfC0() {
    return 2;
}

} // namespace mercs
