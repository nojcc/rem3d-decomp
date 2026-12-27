#include "engine/sUnit.h"

#include "engine/MtPropertyList.h"
#include "engine/sMain.h"

sUnit::UnitGroup::Dti sUnit::UnitGroup::DTI("sUnit::UnitGroup", dtiOf<MtObject>(), sizeof(UnitGroup));
sUnit::MoveLine::Dti sUnit::MoveLine::DTI("sUnit::MoveLine", dtiOf<MtObject>(), sizeof(MoveLine));
sUnit::Dti sUnit::DTI("sUnit", dtiOf<cSystem>(), sizeof(sUnit));

// Not exact: the original's factory has the constructor inlined, which is not exact itself.
#ifdef NON_MATCHING
MT_NEW_INSTANCE_ARGS(sUnit, (32, 32))
#endif
MT_NEW_INSTANCE(sUnit::MoveLine)
MT_NEW_INSTANCE(sUnit::UnitGroup)

bool sUnit::MoveLine::FUN_0060a500() {
    return false;
}

void sUnit::MoveLine::FUN_0060a508(bool parallel) {
    mParallel = parallel;
}

// Not exact: one of its pointers to member functions is kept twice in the constant data, where the original has it
// once.
#ifdef NON_MATCHING
void sUnit::MoveLine::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mParallel", MtProperty::TYPE_BOOL, &MoveLine::FUN_0060a500,
                                  &MoveLine::FUN_0060a508, MtProperty::ATTR_ACCESSOR));
    list->FUN_002234b8(MtProperty(this, "mPause", MtProperty::TYPE_BOOL, &MoveLine::FUN_0060a868,
                                  &MoveLine::FUN_0060a95c, MtProperty::ATTR_ACCESSOR));
    list->FUN_002234b8(MtProperty(this, "mDraw", MtProperty::TYPE_BOOL, &MoveLine::FUN_0060a828,
                                  &MoveLine::FUN_0060a878, MtProperty::ATTR_ACCESSOR));
    list->FUN_002234b8(MtProperty(this, "mDeltaTime", &mDeltaTime));
    list->FUN_002234b8(MtProperty(this, "UnitNum", MtProperty::TYPE_U32, &MoveLine::FUN_0060a930,
                                  &MoveLine::FUN_0060a958, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Unit", MtProperty::TYPE_CLASS_REF, &MoveLine::FUN_0060a838,
                                  &MoveLine::FUN_0060a88c, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_ARRAY,
                                  &MoveLine::FUN_0060a930, &MoveLine::FUN_0060a958));
}
#endif

bool sUnit::MoveLine::FUN_0060a828() {
    return mDraw;
}

cUnit* sUnit::MoveLine::FUN_0060a838(u32 no) {
    u32 i = 0;
    for (cUnit* unit = mpTop; unit; unit = unit->mpNext, i++) {
        if (no == i) {
            return unit;
        }
    }
    return 0;
}

bool sUnit::MoveLine::FUN_0060a868() {
    return mPause;
}

void sUnit::MoveLine::FUN_0060a878(bool draw) {
    mDraw = draw;
}

// Not exact: the original calls the section's release and returns, where this jumps to it.
#ifdef NON_MATCHING
void sUnit::MoveLine::FUN_0060a88c(cUnit* unit, u32 no) {
    if (unit) {
        mpInstance->addBottom(mLineNo, unit, 0);
    }
}
#endif

u32 sUnit::MoveLine::FUN_0060a930() {
    u32 num = 0;
    for (cUnit* unit = mpTop; unit; unit = unit->mpNext) {
        num++;
    }
    return num;
}

void sUnit::MoveLine::FUN_0060a958(u32 num) {
}

void sUnit::MoveLine::FUN_0060a95c(bool pause) {
    mPause = pause;
}

sUnit::MoveLine::~MoveLine() {
}

void sUnit::UnitGroup::vf10(MtPropertyList* list) {
}

sUnit::UnitGroup::~UnitGroup() {
}

// The name is ours.
static inline bool isStop() {
    sMain* main = sMain::mpInstance;
    return main->unk50 == 0 && main->mPause;
}

// Probably whether the units of a line are run in parallel, which never happens. The name is ours.
static inline bool isParallel() {
    return false;
}

const char* sUnit::vf30(u8 line) {
    if (line < 64 && mLineName[line]) {
        return mLineName[line];
    }
    return "Undefined";
}

void sUnit::FUN_00609808(cUnit* unit, const u32* group) {
    if (unit == 0 || mUnitGroupNum == 0) {
        return;
    }
    FUN_00609a6c(unit);
    u32 num = (mUnitGroupNum + 31) >> 5;
    if (group == 0) {
        for (u32 i = 0; i < num; i++) {
            unit->mUnitGroup[i] = unit->vf1C(i);
        }
    } else {
        for (u32 i = 0; i < num; i++) {
            unit->mUnitGroup[i] = group[i];
        }
    }
    u32 bits = 0;
    for (u32 i = 0; i < mUnitGroupNum; i++) {
        if (i & 31) {
            bits >>= 1;
        } else {
            bits = unit->mUnitGroup[i >> 5];
        }
        if (bits & 1) {
            mUnitGroup[i].mUnit.push(unit);
        }
    }
}

// Not exact: its constants lie after those of MoveLine's list, which is not exact itself.
#ifdef NON_MATCHING
void sUnit::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMoveLine", mMoveLine[0], MtProperty::ATTR_ARRAY, getMoveLineNum()));
}
#endif

// Takes the first element equal to object out of array, deleting it if the array owns it. The name is ours.
static inline void erase(MtArray& array, MtObject* object) {
    for (u32 i = 0; i < array.mLength; i++) {
        if (array.mpArray[i] == object) {
            if (array.mAutoDelete && object) {
                delete object;
            }
            for (u32 j = i + 1; j < array.mLength; j++) {
                array.mpArray[j - 1] = array.mpArray[j];
            }
            array.mLength--;
            break;
        }
    }
}

void sUnit::FUN_00609a6c(cUnit* unit) {
    if (unit == 0) {
        return;
    }
    u32 bits = 0;
    for (u32 i = 0; i < mUnitGroupNum; i++) {
        if (i & 31) {
            bits >>= 1;
        } else {
            bits = unit->mUnitGroup[i >> 5];
            unit->mUnitGroup[i >> 5] = 0;
        }
        if (bits & 1) {
            erase(mUnitGroup[i].mUnit, unit);
        }
    }
}

// Not exact: one load of the head of the line is placed an instruction later than in the original.
#ifdef NON_MATCHING
bool sUnit::FUN_0060a2a0(u32 line, cUnit* unit, const u32* group) {
    if (unit == 0) {
        return false;
    }
    FUN_0064eee4();
    MoveLine& moveLine = mMoveLine[line];
    if (moveLine.mpTop) {
        moveLine.mpTop->mpPrev = unit;
    }
    unit->mpPrev = 0;
    unit->mpNext = moveLine.mpTop;
    moveLine.mpTop = unit;
    if (moveLine.mpBottom == 0) {
        moveLine.mpBottom = unit;
        unit->mpNext = 0;
    }
    unit->mMoveLine = line;
    FUN_00609808(unit, group);
    FUN_0064ef7c();
    return true;
}
#endif

// Takes unit out of its move line. vf38 has it inline.
bool sUnit::FUN_0060a340(cUnit* unit) {
    if (unit == 0) {
        return false;
    }
    FUN_0064eee4();
    if (unit->mMoveLine == 127) {
        FUN_0064ef7c();
        return false;
    }
    if (unit->mpPrev) {
        unit->mpPrev->mpNext = unit->mpNext;
    } else {
        mMoveLine[unit->mMoveLine].mpTop = unit->mpNext;
    }
    if (unit->mpNext) {
        unit->mpNext->mpPrev = unit->mpPrev;
    } else {
        mMoveLine[unit->mMoveLine].mpBottom = unit->mpPrev;
    }
    unit->mpNext = 0;
    unit->mpPrev = 0;
    unit->mMoveLine = 127;
    FUN_00609a6c(unit);
    FUN_0064ef7c();
    return true;
}

// Not exact: the original calls the unlock and returns, where this ends in a tail call.
#ifdef NON_MATCHING
void sUnit::FUN_0060a410(u32 line) {
    FUN_0064eee4();
    for (cUnit* unit = mMoveLine[line].mpTop; unit; unit = unit->mpNext) {
        if (unit->mBeFlag != 4 && unit->mBeFlag != 3) {
            unit->vf3C();
        }
    }
    FUN_0064ef7c();
}

void sUnit::FUN_0060a470() {
    FUN_0064eee4();
    for (u32 i = 0; i < getMoveLineNum(); i++) {
        for (cUnit* unit = mMoveLine[static_cast<u8>(i)].mpTop; unit; unit = unit->mpNext) {
            if (unit->mBeFlag != 4 && unit->mBeFlag != 3) {
                unit->vf3C();
            }
        }
    }
    FUN_0064ef7c();
}
#endif

// Not exact: some registers differ, and the constant pointer to a member function lies elsewhere.
#ifdef NON_MATCHING
void sUnit::vf38(u8 line) {
    sMain* main = sMain::mpInstance;
    if (main->unk50 == 0 && main->mPause) {
        return;
    }
    if (mMoveLine[line].mPause) {
        return;
    }
    f32 deltaTime = main->mDeltaTime * mMoveLine[line].mDeltaTime;
    cUnit* unit = mMoveLine[line].mpTop;
    if (unit == 0) {
        return;
    }
    vf30(line);
    bool parallel = isParallel();
    for (cUnit* next; unit; unit = next) {
        next = unit->mpNext;
        __pld(next);
        unit->mDeltaTime = deltaTime;
        if (unit->mBeFlag == 1) {
            unit->mBeFlag = 2;
            unit->vf18();
        } else if (unit->mBeFlag == 3) {
            unit->mBeFlag = 4;
            continue;
        } else if (unit->mBeFlag == 4) {
            unit->mBeFlag = 0;
            if (unit) {
                FUN_0060a340(unit);
                delete unit;
            }
            continue;
        }
        if (unit->isMove() && isMoveGroup(unit)) {
            if (parallel) {
                void (cUnit::*func)() = &cUnit::vf20;
                (unit->*func)();
            } else {
                unit->vf20();
            }
        }
    }
}
#endif

void sUnit::vf1C() {
    if (unk618 == 0) {
        u32 crc = 0xffffffff;
        for (u32 i = 0; i < mMoveLineNum; i++) {
            mMoveLine[i].mLineNo = i;
            mMoveLine[i].mName = vf30(i);
            crc = FUN_00478bfc(mMoveLine[i].mName, crc);
        }
        unk618 = crc;
    }
    if (isStop()) {
        return;
    }
    for (u32 i = 0; i < getMoveLineNum(); i++) {
        vf38(i);
    }
}

void sUnit::vf40(u8 line) {
    if (isStop()) {
        return;
    }
    if (mMoveLine[line].mPause) {
        return;
    }
    for (cUnit* unit = mMoveLine[line].mpTop; unit; unit = unit->mpNext) {
        __pld(unit->mpNext);
        if (unit->mBeFlag == 1) {
            unit->mBeFlag = 2;
            unit->vf18();
            if (unit->isMove() && isMoveGroup(unit)) {
                unit->vf20();
            }
        }
        if (unit->isMove() && isMoveGroup(unit)) {
            unit->vf28();
        }
    }
}

void sUnit::vf2C() {
    if (isStop()) {
        return;
    }
    for (u32 i = 0; i < getMoveLineNum(); i++) {
        vf40(i);
    }
}

void sUnit::vf18() {
    for (u32 i = 0; i < getMoveLineNum(); i++) {
        for (cUnit *unit = mMoveLine[static_cast<u8>(i)].mpTop, *next; unit; unit = next) {
            next = unit->mpNext;
            delete unit;
        }
        mMoveLine[i].mpTop = 0;
        mMoveLine[i].mpBottom = 0;
    }
}

// Not exact: only the constant pointer to a member function lies elsewhere, after one constant more than the
// original has for MoveLine::vf10.
#ifdef NON_MATCHING
void sUnit::vf3C(u8 line) {
    if (isStop()) {
        return;
    }
    if (mMoveLine[line].mPause) {
        return;
    }
    cUnit* unit = mMoveLine[line].mpTop;
    if (unit == 0) {
        return;
    }
    bool parallel = isParallel();
    for (; unit; unit = unit->mpNext) {
        __pld(unit->mpNext);
        if (unit->mBeFlag == 1) {
            unit->mBeFlag = 2;
            unit->vf18();
            if (unit->isMove() && isMoveGroup(unit)) {
                unit->vf20();
                unit->vf28();
            }
        }
        if (unit->isMove() && isMoveGroup(unit)) {
            if (parallel) {
                void (cUnit::*func)() = &cUnit::vf24;
                (unit->*func)();
            } else {
                unit->vf24();
            }
        }
    }
}
#endif

void sUnit::vf28() {
    if (isStop()) {
        return;
    }
    for (u32 i = 0; i < getMoveLineNum(); i++) {
        vf3C(i);
    }
}

// Not exact: two registers are exchanged in the loop.
#ifdef NON_MATCHING
// The name of a group of units. The name of the function is ours.
static inline const char* getGroupName(u32 no) {
    if (no < 32) {
        return sUnit::mGroupName[no];
    }
    return "undefined";
}

sUnit::sUnit(u32 moveLineNum, u32 unitGroupNum) {
    mpInstance = this;
    unk618 = 0;
    mMoveLineNum = moveLineNum;
    mUnitGroupNum = unitGroupNum;
    for (u32 i = 0; i < 4; i++) {
        mMoveGroup[i] = 0xffffffff;
        mDrawGroup[i] = 0xffffffff;
    }
    for (u32 i = 0, num = unitGroupNum; i < num; i++) {
        mUnitGroup[i].mName = getGroupName(i);
    }
}
#endif

sUnit::~sUnit() {
    sUnit::vf18();
    mpInstance = 0;
}
