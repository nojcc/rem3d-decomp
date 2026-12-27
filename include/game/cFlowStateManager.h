#ifndef GAME_C_FLOW_STATE_MANAGER_H
#define GAME_C_FLOW_STATE_MANAGER_H

#include "engine/MtNew.h"
#include "game/Owned.h"
#include "game/cFlowStateBase.h"

// The registrations of the states a manager starts with.
extern const MtDTI* DAT_008ab6d0[];

namespace mercs {

// The member names that are words are the property labels. The names of the nested type and of its functions are
// ours.
class cFlowStateManager : public MtObject {
    MT_CLASS(cFlowStateManager)

    typedef OwnedPtr<cFlowStateBase> State;

    // The states and their number.
    struct States {
        States() : mNum(0) {
        }
        void alloc(u32 num) {
            mpArray.reset(new State[num]);
            mNum = num;
        }
        // Takes the other's states and their number, and leaves it the old ones to delete.
        void take(States& other) {
            mpArray.swap(other.mpArray);
            mNum = other.mNum;
        }
        cFlowStateBase* get(s32 index) const {
            return mpArray[index].get();
        }

        OwnedArray<State> mpArray;
        s32 mNum;
    };

    cFlowStateManager();
    virtual ~cFlowStateManager();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // probably builds the states and enters the first
    virtual void vf1C(); // updates the current state
    virtual void vf20(); // probably shuts the states down

    // Replaces the states with new instances of the registered classes; none are replaced if one of them is not a
    // state.
    void FUN_004e3a48(const MtDTI* const* dtis, u32 num);
    // The accessors of the property mParam.
    MtObject* FUN_004e4034() const;
    void FUN_004e4054(MtObject* param);
    // The accessors of the property mArray.
    cFlowStateBase* FUN_004e403c(u32 index) const;
    void FUN_004e4058(cFlowStateBase* state, u32 index);
    u32 FUN_004e405c() const;
    void FUN_004e4064(u32 num);
    // The accessors of the property mActiveState.
    cFlowStateBase* FUN_004e4068() const;
    void FUN_004e4084(cFlowStateBase* state);
    // Goes on to the next state, or ends after the last.
    void FUN_004e4200();
    // Changes to a state, unless the current one forbids it.
    void FUN_004e422c(s32 stateNo);
    // Sets the states to build.
    void FUN_004e43fc(const MtDTI* const* dtis, u32 num);

    MtObject* unk04;           // nothing runs without it
    const MtDTI* const* unk08; // the states to build
    u32 unk0C;                 // their number
    u32 unk10;                 // the state to start in
    const MtDTI* unk14;        // the parameters' registration
    States mArray;
    s32 mStateNo;
    s32 unk24; // the state before
    OwnedPtr<MtObject> mParam;
    bool mbEnd;
};

} // namespace mercs

#endif
