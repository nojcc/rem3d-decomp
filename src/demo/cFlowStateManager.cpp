#include "demo/cFlowStateManager.h"

#include "engine/MtPropertyList.h"

namespace app {

MT_NEW_INSTANCE(cFlowStateManager)

static inline bool isState(const MtObject* object) {
    return object->getDTI()->isKindOf(cFlowStateBase::DTI);
}

// The object as a state, or null.
static inline cFlowStateBase* toState(MtObject* object) {
    return object ? (isState(object) ? static_cast<cFlowStateBase*>(object) : 0) : 0;
}

cFlowStateManager::Unk00123e30::Unk00123e30() : mp(0) {
}

#ifdef NON_MATCHING
// 003d7ed4. Differs in the order of the loop's comparison, one branch target and the release of the old state.
void cFlowStateManager::FUN_003d7ed4(const MtDTI* const* dtis, u32 num) {
    StateArray states;
    states.alloc(num);
    for (u32 i = 0; i < states.mNum; i++) {
        if (dtis[i]) {
            MtObject* object = dtis[i]->newInstance();
            cFlowStateBase* state = toState(object);
            if (!state) {
                delete object;
                return;
            }
            states.mpArray[i].reset(state);
        }
    }
    mArray.take(states);
}
#endif

#ifdef NON_MATCHING
// The original has four more bytes of constant data before the pointers to members, and loads them another way.
void cFlowStateManager::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mActiveState", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_003d84f4,
                                  &cFlowStateManager::FUN_003d8510));
    list->FUN_002234b8(MtProperty(this, "mParam", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_003d84c0,
                                  &cFlowStateManager::FUN_003d84e0));
    list->FUN_002234b8(MtProperty(this, "mbEnd", &mbEnd));
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mStateNo", &mStateNo));
    list->FUN_002234b8(MtProperty(this, "mArray", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_003d84c8,
                                  &cFlowStateManager::FUN_003d84e4, 0, &cFlowStateManager::FUN_003d84e8,
                                  &cFlowStateManager::FUN_003d84f0));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

MtObject* cFlowStateManager::FUN_003d84c0() const {
    return mParam.mp;
}

cFlowStateBase* cFlowStateManager::FUN_003d84c8(u32 index) const {
    return index < static_cast<u32>(mArray.mNum) ? mArray.mpArray[index].mp : 0;
}

void cFlowStateManager::FUN_003d84e0(MtObject* param) {
}

void cFlowStateManager::FUN_003d84e4(cFlowStateBase* state, u32 index) {
}

u32 cFlowStateManager::FUN_003d84e8() const {
    return mArray.mNum;
}

void cFlowStateManager::FUN_003d84f0(u32 num) {
}

cFlowStateBase* cFlowStateManager::FUN_003d84f4() const {
    return mStateNo < mArray.mNum ? mArray.mpArray[mStateNo].mp : 0;
}

void cFlowStateManager::FUN_003d8510(cFlowStateBase* state) {
}

void cFlowStateManager::vf18() {
    if (unk04) {
        FUN_003d7ed4(unk08, unk0C);
        if (unk14) {
            mParam.reset(unk14->newInstance());
        }
        for (s32 i = 0; i < mArray.mNum; i++) {
            mArray.mpArray[i].mp->vf18(this);
        }
        FUN_003d86a0(unk10);
    }
}

void cFlowStateManager::vf1C() {
    if (unk04 && mbEnd != true && mStateNo < mArray.mNum) {
        if (cFlowStateBase* state = mArray.get(mStateNo)) {
            state->vf20(this);
        }
    }
}

void cFlowStateManager::vf20() {
    if (unk04) {
        for (s32 i = 0; i < mArray.mNum; i++) {
            mArray.mpArray[i].mp->vf28(this);
        }
    }
}

void cFlowStateManager::FUN_003d8674() {
    if (mbEnd != true) {
        s32 stateNo = mStateNo + 1;
        if (stateNo < mArray.mNum) {
            FUN_003d86a0(stateNo);
        } else {
            mbEnd = true;
        }
    }
}

cFlowStateManager::cFlowStateManager()
    : unk04(0), unk08(DAT_008d5150), unk0C(1), unk10(0), unk14(0), mStateNo(0), unk24(0), mbEnd(false) {
}

cFlowStateManager::~cFlowStateManager() {
    if (mArray.mNum > mStateNo) {
        if (cFlowStateBase* state = mArray.get(mStateNo)) {
            state->vf24(this);
        }
    }
}

void cFlowStateManager::FUN_003d8870(const MtDTI* const* dtis, u32 num) {
    unk08 = dtis;
    unk0C = num;
}

} // namespace app
