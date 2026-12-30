#ifndef GAME_U_ITEM_H
#define GAME_U_ITEM_H

#include "engine/cRemoteCall.h"
#include "engine/cRemoteProcedure.h"
#include "game/Owned.h"
#include "game/Unk005f22e0.h"
#include "game/cActionCommand.h"
#include "game/cItem.h"
#include "game/rItemParam.h"
#include "game/uCharaBase.h"

namespace mercs {

class uPlayer;

// Probably the kinds of ammunition among a parameters' flags: of a weapon, what it takes. The names are ours.
enum { AMMO_FLAGS = 0x387e0 };

inline u32 getAmmoFlags(const rItemParam::ItemParam* param) {
    return param->mFlag & AMMO_FLAGS;
}

// The base of the items and weapons.
class uItem : public uCharaBase {
    MT_CLASS(uItem)

    // What the players of a session tell each other about an item.
    class cNetSyncData : public cRemoteProcedure {
      public:
        // A player has taken it.
        class cGetItemSyncData : public cRemoteCall {
            MT_CLASS(cGetItemSyncData)

            cGetItemSyncData() {
                unk04 = 2;
            }
        };

        cNetSyncData(uItem* item) : mpItem(item) {
            FUN_0025eb64(0x27f7 + item->unkCBC, MtString(""));
        }
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);

        uItem* mpItem; // the name is ours
    };

    uItem();
    virtual ~uItem();
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const { // none here
        return Unk004e8b24List();
    }
    virtual void vf78();
    virtual void vf8C();
    // The motions it gives a class of character.
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const {
        return Unk004e8b24List();
    }

    // The name is ours.
    cItem* unkCount() {
        return &unkD48;
    }

    const char* FUN_0056113c();                         // the path of its model, or null
    void FUN_00561428();                                // the player who is near takes it
    void FUN_005615dc();                                // probably sets its commands up again
    void FUN_005615fc(uCharaBase* owner);               // loads the motions for the owner's class
    const char* FUN_0056177c(const MtDTI* dti, s32 no); // the path of motion no for a class of character
    void FUN_005620c4(uCharaBase* owner);               // the player takes it
    bool FUN_005621e4();                                // what an action command asks
    void FUN_00561424();                                // what an action command calls
    bool FUN_00562428();                                // whether a player can take it
    bool FUN_00562458();                                // the same

    Unk00899590<uItem> unkD34;
    cItem unkD48;
    rItemParam::ItemParam* unkD54; // probably its parameters
    u32 unkD58;                    // probably a state
    Unk005e535c unkD5C;
    Unk005e535c unkD6C;
    cActionCommand unkD7C;
    u32 unkE20;      // probably whether a player can take it: 1 if so, 2 while held that way
    uPlayer* unkE24; // the player who can
    OwnedPtr<cNetSyncData> unkE28;
};

} // namespace mercs

#endif
