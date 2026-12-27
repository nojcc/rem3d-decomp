#include "engine/sUnit.h"

#include "engine/MtPropertyList.h"

sUnit::UnitGroup::Dti sUnit::UnitGroup::DTI("sUnit::UnitGroup", dtiOf<MtObject>(), sizeof(UnitGroup));
sUnit::MoveLine::Dti sUnit::MoveLine::DTI("sUnit::MoveLine", dtiOf<MtObject>(), sizeof(MoveLine));
sUnit::Dti sUnit::DTI("sUnit", dtiOf<cSystem>(), sizeof(sUnit));

MT_NEW_INSTANCE(sUnit::MoveLine)
MT_NEW_INSTANCE(sUnit::UnitGroup)

bool sUnit::MoveLine::FUN_0060a500() {
    return false;
}

void sUnit::MoveLine::FUN_0060a508(bool parallel) {
    mParallel = parallel;
}

// Not exact: longer than the original.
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
                                  &MoveLine::FUN_0060a88c, MtProperty::ATTR_ARRAY,
                                  reinterpret_cast<MtProperty::Func>(&MoveLine::FUN_0060a930),
                                  reinterpret_cast<MtProperty::Func>(&MoveLine::FUN_0060a958)));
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
