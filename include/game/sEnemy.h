#ifndef GAME_S_ENEMY_H
#define GAME_S_ENEMY_H

#include "engine/MtSingleton.h"
#include "engine/uCoord.h"

namespace mercs {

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
    Iterator getUnk28() const {
        return unk28;
    }
    Iterator getUnk2C() const {
        return unk2C;
    }

    char unk14[0x14];
    Node* unk28; // the first node
    Node* unk2C; // the end of the list
    char unk30[0xe4];
};

} // namespace mercs

#endif
