#ifndef GAME_S_ITEM_H
#define GAME_S_ITEM_H

#include "engine/MtArray.h"
#include "engine/MtNullptr.h"
#include "engine/cRemoteProcedure.h"
#include "game/Owned.h"
#include "game/Unk00899464.h"
#include "game/Unk00899720.h"
#include "game/rItemParam.h"
#include "game/uWeapon.h"

namespace mercs {

enum {
    ITEM_LIGHT_GROUP = 0x8008 // what the items put out are given; the name is ours
};

// The game's items. Only the members used are declared.
class sItem : public cSystem, public Unk00899720<sItem> {
    MT_CLASS(sItem)

    // Weapons made ahead of their use, a set of each class for each of two sides. The name is ours.
    class UnkE4 {
      public:
        UnkE4() : unk04(false) {
            for (s32 i = 0; i < 2; i++) {
                for (s32 j = 0; j < 10; j++) {
                    unk08[i][j] = nullptr;
                }
                for (s32 j = 0; j < 5; j++) {
                    unk58[i][j] = nullptr;
                    unk80[i][j] = nullptr;
                    unkA8[i][j] = nullptr;
                    unkD0[i][j] = nullptr;
                    unkF8[i][j] = nullptr;
                }
            }
        }
        virtual ~UnkE4() {
            FUN_005601d0();
        }

        void FUN_0055f8d8();                 // ends the weapons that are out
        s32 FUN_0055fa24(uCharaBase* owner); // the number of uWpMine not put out
        bool FUN_0055fd70(uWeapon* weapon);  // takes back a weapon of the sets
        void FUN_00560108(uWeapon* weapon);  // prepares a new weapon
        void FUN_005601d0();                 // deletes the weapons
        void FUN_0055f698();                 // makes the weapons
        // Takes an unused weapon of a set and puts it out.
        uWeapon* FUN_0055faf8(u32 id, uCharaBase* owner, uCoord* parent, s32 joint);

        bool unk04;            // set once the weapons are made
        uWeapon* unk08[2][10]; // ID_WP_MINE
        uWeapon* unk58[2][5];  // ID_WP_GND_HAND
        uWeapon* unk80[2][5];  // ID_WP_GND_FLASH
        uWeapon* unkA8[2][5];  // ID_WP_GND_HAND_EM
        uWeapon* unkD0[2][5];  // ID_WP_GND_HAND_EM_GG
        uWeapon* unkF8[2][5];  // ID_WP_GND_FLASH_EM
    };

    // Probably what the players of a session tell each other about the items. It has no data members of its own.
    class cNetSyncData : public cRemoteProcedure {
      public:
        virtual ~cNetSyncData();
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);
    };

  public:
    sItem();
    virtual ~sItem();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf28(u32 no, uWeapon* weapon); // sets one of unk40
    virtual uWeapon* vf2C(u32 no);              // one of unk40

    void FUN_0055cfe4();
    // Probably fire what the owner holds from pos towards dir.
    void FUN_0055cce8(uCharaBase* owner, uWeapon* weapon, const MtVector3& pos, const MtVector3& dir,
                      const MtMatrix& matrix, u32 id);
    void FUN_00560708(uCharaBase* owner, const MtVector3& pos, const MtVector3& dir, const MtMatrix& matrix);
    void FUN_005609fc(uCharaBase* owner, const MtVector3& pos, const MtVector3& dir, const MtMatrix& matrix);
    void FUN_0055f240(); // loads what the items and weapons are made with
    // Shoots an arrow from the owner's bow.
    uWeapon* FUN_0055e670(uCharaBase* owner, uWeapon* bow);
    uWeapon* FUN_0055ecf8(uCharaBase* owner, uWeapon* weapon);
    // Sets an item up with how many it holds and puts it into the list.
    void FUN_0055e584(uItem* item, s32 num);
    void FUN_00560508(Unk00899590<uItem>* link); // probably takes an item out of the list
    void FUN_0055ce98(uItem* item);              // takes an item out of the game
    rItemParam::ItemParam* FUN_0055e408(u32 id); // the parameters of a kind of item
    // Puts out a weapon of the sets, or a new one.
    uWeapon* FUN_0055f574(uCharaBase* owner, u32 id, bool move, s32 level);
    uWeapon* FUN_0055e89c(uCharaBase* owner, u32 id, bool move); // puts out a new weapon
    uWeapon* FUN_005603ec(uCharaBase* owner);                    // puts out a uWpGndHandEmGG
    // Probably sets off a mine where another weapon is.
    uWeapon* FUN_005605a8(uCharaBase* owner, uWeapon* source, bool create);
    // Makes a weapon and adds it to the units.
    uWeapon* FUN_0055eb64(u32 id, uCoord* parent, s32 joint, u32 unused, u32 level);
    // Makes a weapon of a kind; the last argument is not used.
    uWeapon* FUN_0055e994(u32 id, uCoord* parent, s32 joint, u32 unused);
    uWeapon* FUN_00560708(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 arg);
    uWeapon* FUN_005607b0(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);
    void FUN_005608a4(); // deletes the items
    uWeapon* FUN_005609fc(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 arg);
    uWeapon* FUN_00560aa4(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);

    Unk00899464<uItem> unk1C; // the items in play
    u32 unk30;
    u32 unk34;
    f32 unk38;
    rItemParam* unk3C;
    uWeapon* unk40[30];
    uItem* unkB8[10];
    u32 unkE0;
    UnkE4 unkE4;
    OwnedPtr<cNetSyncData> unk204;
    MtArray unk208;
};

} // namespace mercs

#endif
