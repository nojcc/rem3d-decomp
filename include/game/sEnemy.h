#ifndef GAME_S_ENEMY_H
#define GAME_S_ENEMY_H

#include "engine/MtSingleton.h"
#include "engine/uCoord.h"
#include "game/Unk00899590.h"

namespace mercs {

class uCharaBase;
class uEnemyBase;

// It keeps a list of objects. Only the members used are declared. Its constructor stores itself in the instance's
// pointer, a second vtable at 0x14 and the pointer's index at 0x18, so MtSingleton is not its base.
class sEnemy : public cSystem {
    MT_CLASS(sEnemy)
    MT_SINGLETON(sEnemy)

    // The names Node and Iterator are ours.
    struct Node {
        char unk00[8];
        Node* unk08;
        u32 unk0C;
        uCoord* unk10;
    };

    class Iterator {
      public:
        Iterator(Node* node) : mpNode(node) {
        }
        bool operator!=(const Iterator& other) const {
            return mpNode != other.mpNode;
        }
        void operator++() {
            mpNode = mpNode->unk08;
        }
        uCoord* operator*() const {
            return mpNode->unk10;
        }

        Node* mpNode;
    };

    void FUN_00570360(u32 player, u32 enemy); // probably makes an enemy let go of a player, by their serial IDs
    // These keep which enemies have noticed players. Their purposes are guesses.
    void FUN_0057086c(Unk00899590<uEnemyBase>* link); // probably adds the link to a list
    void FUN_005709c8(Unk00899590<uEnemyBase>* link); // probably takes it out
    bool FUN_00570f5c(uCharaBase* target, uEnemyBase* enemy, f32 time, f32 time2);
    bool FUN_00571334();
    bool FUN_0057149c();
    void FUN_005702b0(u32 serial); // probably makes every player forget an enemy, by its serial ID
    void FUN_00570370(u32 serial);
    void FUN_00570b00(u32 player, u32 enemy);
    Iterator getUnk28() const {
        return unk28;
    }
    Iterator getUnk2C() const {
        return unk2C;
    }

    char unk14[0x14];
    Node* unk28; // the first node
    Node* unk2C; // the end of the list
    char unk30[0x64];
    u32 unk94;
    char unk98[0x7c];
};

} // namespace mercs

#endif
