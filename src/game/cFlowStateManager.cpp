#include "game/cFlowStateManager.h"

#include "engine/MtPropertyList.h"

namespace mercs {

MT_NEW_INSTANCE(cFlowStateManager)

static inline bool isState(const MtObject* object) {
    return object->getDTI()->isKindOf(cFlowStateBase::DTI);
}

// The object as a state, or null.
static inline cFlowStateBase* toState(MtObject* object) {
    return object ? (isState(object) ? static_cast<cFlowStateBase*>(object) : 0) : 0;
}

cFlowStateManager::Unk00123e24::Unk00123e24() : mp(0) {
}

#ifdef NON_MATCHING
// 004e3a48. Differs in the order of the loop's comparison, one branch target and the release of the old state.
void cFlowStateManager::FUN_004e3a48(const MtDTI* const* dtis, u32 num) {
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
    list->FUN_002234b8(MtProperty(this, "mActiveState", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_004e4068,
                                  &cFlowStateManager::FUN_004e4084));
    list->FUN_002234b8(MtProperty(this, "mParam", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_004e4034,
                                  &cFlowStateManager::FUN_004e4054));
    list->FUN_002234b8(MtProperty(this, "mbEnd", &mbEnd));
    list->FUN_002234b8(MtProperty(this, "State", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mStateNo", &mStateNo));
    list->FUN_002234b8(MtProperty(this, "mArray", MtProperty::TYPE_CLASS, &cFlowStateManager::FUN_004e403c,
                                  &cFlowStateManager::FUN_004e4058, 0, &cFlowStateManager::FUN_004e405c,
                                  &cFlowStateManager::FUN_004e4064));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

MtObject* cFlowStateManager::FUN_004e4034() const {
    return mParam.mp;
}

cFlowStateBase* cFlowStateManager::FUN_004e403c(u32 index) const {
    return index < static_cast<u32>(mArray.mNum) ? mArray.mpArray[index].mp : 0;
}

void cFlowStateManager::FUN_004e4054(MtObject* param) {
}

void cFlowStateManager::FUN_004e4058(cFlowStateBase* state, u32 index) {
}

u32 cFlowStateManager::FUN_004e405c() const {
    return mArray.mNum;
}

void cFlowStateManager::FUN_004e4064(u32 num) {
}

cFlowStateBase* cFlowStateManager::FUN_004e4068() const {
    return mStateNo < mArray.mNum ? mArray.mpArray[mStateNo].mp : 0;
}

void cFlowStateManager::FUN_004e4084(cFlowStateBase* state) {
}

void cFlowStateManager::vf18() {
    if (unk04) {
        FUN_004e3a48(unk08, unk0C);
        if (unk14) {
            mParam.reset(unk14->newInstance());
        }
        for (s32 i = 0; i < mArray.mNum; i++) {
            mArray.mpArray[i].mp->vf18(this);
        }
        FUN_004e422c(unk10);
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

void cFlowStateManager::FUN_004e4200() {
    if (mbEnd != true) {
        s32 stateNo = mStateNo + 1;
        if (stateNo < mArray.mNum) {
            FUN_004e422c(stateNo);
        } else {
            mbEnd = true;
        }
    }
}

cFlowStateManager::cFlowStateManager()
    : unk04(0), unk08(DAT_008ab6d0), unk0C(1), unk10(0), unk14(0), mStateNo(0), unk24(0), mbEnd(false) {
}

cFlowStateManager::~cFlowStateManager() {
    if (mArray.mNum > mStateNo) {
        if (cFlowStateBase* state = mArray.get(mStateNo)) {
            state->vf24(this);
        }
    }
}

void cFlowStateManager::FUN_004e43fc(const MtDTI* const* dtis, u32 num) {
    unk08 = dtis;
    unk0C = num;
}

} // namespace mercs
