#ifndef GAME_S_PLAYER_H
#define GAME_S_PLAYER_H

#include "engine/MtObject.h"
#include "engine/MtSingleton.h"
#include "engine/MtVector.h"

namespace mercs {

class uPlayer;

class sPlayer : public MtSingleton<sPlayer> {
    MT_CLASS(sPlayer)

    // The names of the list's types are ours. A player's node lies in it at 0xd34.
    struct Node {
        char unk00[8];
        Node* mpNext;
        char unk0C[4];
        uPlayer* mpObject;
    };

    struct Iterator {
        Iterator(Node* node) : mpNode(node) {
        }
        bool operator!=(const Iterator& other) const {
            return mpNode != other.mpNode;
        }

        Node* mpNode;
    };

    // Probably a list of the players. The names of the members are ours.
    struct List {
        Iterator begin() const {
            return mpHead;
        }
        Iterator end() const {
            return mpEnd;
        }

        char unk00[0xc];
        Node* mpHead;
        Node* mpEnd;
    };

    // Probably whether the list holds the object, a player that is alive.
    bool FUN_00572fec(MtObject* object);
    uPlayer* FUN_00572f68(const MtVector3& pos); // probably the nearest player

    List unk18;
};

} // namespace mercs

#endif
