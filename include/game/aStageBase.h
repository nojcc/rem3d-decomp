#ifndef GAME_A_STAGE_BASE_H
#define GAME_A_STAGE_BASE_H

#include "engine/cArea.h"
#include "engine/cRemoteCall.h"
#include "engine/cRemoteProcedure.h"
#include "engine/cUnit.h"
#include "engine/rArchive.h"
#include "engine/rScheduler.h"
#include "engine/uScheduler.h"
#include "game/Owned.h"
#include "game/cFlowStateManager.h"
#include "game/sGameSystems.h"

// The registrations of the states a stage runs.
extern const MtDTI* DAT_008ab5a0[];

namespace mercs {

// An area that runs a flow of states.
class cFlowManageArea : public cArea {
    MT_CLASS(cFlowManageArea)

    cFlowManageArea();
    virtual ~cFlowManageArea();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();

    cFlowStateManager mStateManager;
};

// A stage: loads its archives, puts its layouts to work and runs the game's systems for them.
class aStageBase : public cFlowManageArea {
    MT_CLASS(aStageBase)

    // What the players of a session tell each other while a stage loads.
    class cNetSyncData : public cRemoteProcedure {
      public:
        // A player has loaded.
        class cLoadEndSyncData : public cRemoteCall {
            MT_CLASS(cLoadEndSyncData)

            cLoadEndSyncData() {
                unk04 = 2;
            }
        };

        // Everyone has loaded: a value for each player.
        class cLoadEndData : public cRemoteCall {
            MT_CLASS(cLoadEndData)

            cLoadEndData() : unk08(false), unk09(false) {
                unk04 = 2;
            }

            bool unk08;
            bool unk09;
        };

        cNetSyncData(aStageBase* pStage) : mpStage(pStage) {
            FUN_0025eb64(0x27ed, MtString(""));
        }
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);

        aStageBase* mpStage; // the name is ours
    };

    // Probably what one entry of a stage's set of resources holds. The name is ours.
    struct Resources {
        Resources() : unk0(0), unk4(0), unk8(0) {
        }

        cResource* unk0;
        cResource* unk4;
        cResource* unk8;
    };

    aStageBase();
    virtual ~aStageBase();
    virtual bool vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual const MtDTI* vf28();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const; // probably the path of the stage's archive
    // The slots of vf44 and vf48 are zero in every vtable in the image, their functions removed by the linker: that
    // their bodies are empty is assumed.
    virtual void vf44() {
    }
    virtual void vf48() {
    }

    bool FUN_004d6b40();                  // loads the characters' archives
    bool FUN_004d7334();                  // loads the weapons' archives
    void FUN_004d7490();                  // releases mResources
    void FUN_004d7524();                  // probably starts the stage's effects
    void FUN_004d7a38(rArchive* archive); // takes what the stage needs from its archive
    void FUN_004d7f4c();                  // starts the layouts
    void FUN_004d8564();                  // probably prepares the drawing of the stage
    void FUN_004d8750();                  // releases what the stage loaded
    bool FUN_004d8a38();                  // starts the network synchronisation
    bool FUN_004d8b70();                  // loads the archives, and returns true once they are in

    rArchive* unk4C;      // the stage's
    rArchive* unk50[2];   // the characters'
    rArchive* unk58[2];   // the weapons'
    rArchive* unk60;      // the sounds'
    rScheduler* unk64[8]; // the layouts
    uScheduler* unk84[8]; // the units that play them
    u32 unkA4;
    s8 unkA8;  // the step of vf18
    s32 unkAC; // the number of layouts after the first four
    bool unkB0;
    bool unkB1;
    bool unkB2;
    f32 unkB4;
    OwnedPtr<cNetSyncData> unkB8;
    OwnedPtr<MissionSystems> unkBC;
    OwnedPtr<StageSystems> unkC0;
    cUnit* unkC4; // a unit of the fifth layout, shown while unkC8 is set
    s8 unkC8;
    s8 unkC9;                   // the value of unkC8 that unkC4 was last given
    Resources mResources[2][9]; // the name is ours
};

} // namespace mercs

#endif
