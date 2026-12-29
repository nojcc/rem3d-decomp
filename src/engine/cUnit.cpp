#include "engine/cUnit.h"
#include "engine/MtPropertyList.h"

cUnit::MyDTI cUnit::DTI("cUnit", dtiOf<MtObject>(), sizeof(cUnit), 0, 1, 0, 0);

cUnit::cUnit() {
    mBeFlag = 1;
    mMoveLine = 0x7f;
    unk04_10 = 0x13;
    mDrawView = 0xf;
    mDrawMode = 0;
    mpNext = 0;
    mpPrev = 0;
    mRno = 0;
    mDeltaTime = 1.0f;
    mUnitParam = 0;
    for (u32 i = 0; i < 4; i++) {
        mUnitGroup[i] = 0;
    }
}

cUnit::~cUnit() {
}

MtObject* cUnit::MyDTI::newInstance() const {
    return 0;
}

void cUnit::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Unit", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Move", MtProperty::TYPE_BOOL, &cUnit::isMove, &cUnit::setMove));
    list->FUN_002234b8(MtProperty(this, "Draw", MtProperty::TYPE_BOOL, &cUnit::FUN_00493298, &cUnit::setDraw));
    list->FUN_002234b8(MtProperty(this, "Fix", MtProperty::TYPE_BOOL, &cUnit::isFix, &cUnit::setFix));
    list->FUN_002234b8(MtProperty(this, "mDrawMode", MtProperty::TYPE_U32, &cUnit::getDrawMode, &cUnit::setDrawMode));
    list->FUN_002234b8(MtProperty(this, "mDrawView", MtProperty::TYPE_U32, &cUnit::getDrawView, &cUnit::setDrawView));
    list->FUN_002234b8(MtProperty(this, "Name", MtProperty::TYPE_STRING, &cUnit::getName, &cUnit::setName,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mMoveLine", MtProperty::TYPE_U32, &cUnit::getMoveLine, &cUnit::setMoveLine,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBeFlag", MtProperty::TYPE_U32, &cUnit::getBeFlag, &cUnit::setBeFlag,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mRno", &mRno, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mUnitParam", &mUnitParam, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDeltaTime", &mDeltaTime, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "UnitGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mUnitGroup", mUnitGroup, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Trans", MtProperty::TYPE_BOOL, &cUnit::FUN_00493298, &cUnit::setDraw,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mTransMode", MtProperty::TYPE_U32, &cUnit::getDrawMode, &cUnit::setDrawMode,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mTransView", MtProperty::TYPE_U32, &cUnit::getDrawView, &cUnit::setDrawView,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
}

const char* cUnit::getName() {
    return getDTI()->getName();
}

void cUnit::vf18() {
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
