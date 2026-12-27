#include "engine/cUnit.h"
#include "engine/MtPropertyList.h"

cUnit::cUnit() {
    mBeFlag = 1;
    mMoveLine = 0x7f;
    unk04_10 = 0x13;
    mDrawView = 0xf;
    mDrawMode = 0;
    unk0C = 0;
    unk10 = 0;
    mRno = 0;
    mDeltaTime = 1.0f;
    mUnitParam = 0;
    for (u32 i = 0; i < 4; i++) {
        mUnitGroup[i] = 0;
    }
}

MtObject* cUnit::Dti::newInstance() const {
    return 0;
}

void cUnit::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty("Unit", MtProperty::TYPE_GROUP, this, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty("Move", MtProperty::TYPE_BOOL, this, &cUnit::isMove, &cUnit::setMove));
    list->FUN_002234b8(MtProperty("Draw", MtProperty::TYPE_BOOL, this, &cUnit::FUN_00493298, &cUnit::setDraw));
    list->FUN_002234b8(MtProperty("Fix", MtProperty::TYPE_BOOL, this, &cUnit::isFix, &cUnit::setFix));
    list->FUN_002234b8(MtProperty("mDrawMode", MtProperty::TYPE_U32, this, &cUnit::getDrawMode, &cUnit::setDrawMode));
    list->FUN_002234b8(MtProperty("mDrawView", MtProperty::TYPE_U32, this, &cUnit::getDrawView, &cUnit::setDrawView));
    list->FUN_002234b8(MtProperty("Name", MtProperty::TYPE_STRING, this, &cUnit::getName, &cUnit::setName, 3));
    list->FUN_002234b8(
        MtProperty("mMoveLine", MtProperty::TYPE_U32, this, &cUnit::getMoveLine, &cUnit::setMoveLine, 1));
    list->FUN_002234b8(MtProperty("mBeFlag", MtProperty::TYPE_U32, this, &cUnit::getBeFlag, &cUnit::setBeFlag, 3));
    list->FUN_002234b8(MtProperty("mRno", &mRno, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mUnitParam", &mUnitParam, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mDeltaTime", &mDeltaTime, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("", MtProperty::TYPE_GROUP_END, this, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty("UnitGroup", MtProperty::TYPE_GROUP, this, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty("mUnitGroup", mUnitGroup, this, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty("", MtProperty::TYPE_GROUP_END, this, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty("Trans", MtProperty::TYPE_BOOL, this, &cUnit::FUN_00493298, &cUnit::setDraw, 3));
    list->FUN_002234b8(
        MtProperty("mTransMode", MtProperty::TYPE_U32, this, &cUnit::getDrawMode, &cUnit::setDrawMode, 3));
    list->FUN_002234b8(
        MtProperty("mTransView", MtProperty::TYPE_U32, this, &cUnit::getDrawView, &cUnit::setDrawView, 3));
}

const char* cUnit::getName() {
    return getDTI()->getName();
}

void cUnit::vf3C() {
    if (isFix() || !(mBeFlag == 2 || mBeFlag == 1)) {
        return;
    }
    mBeFlag = 3;
}

u32 cUnit::FUN_006f105c(u32 no) const {
    return mUnitGroup[no];
}

void cUnit::setMove(bool move) {
    if (move) {
        unk04_10 |= 1;
    } else {
        unk04_10 &= ~1;
    }
}

void cUnit::setDraw(bool draw) {
    if (draw) {
        unk04_10 |= 2;
    } else {
        unk04_10 &= ~2;
    }
}

void cUnit::setFix(bool fix) {
    if (fix) {
        unk04_10 |= 8;
    } else {
        unk04_10 &= ~8;
    }
}

void cUnit::setDrawMode(u32 mode) {
    mDrawMode = mode;
}

void cUnit::setDrawView(u32 view) {
    mDrawView = view;
}

void cUnit::setMoveLine(u32 line) {
    mMoveLine = line;
}

void cUnit::setBeFlag(u32 flag) {
    mBeFlag = flag;
}
