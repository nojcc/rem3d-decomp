#ifndef GAME_S_PLAYER_H
#define GAME_S_PLAYER_H

#include "engine/MtObject.h"
#include "engine/MtSingleton.h"

namespace mercs {

class uCameraManage;

// The element of sPlayer's list: probably a player. Its name, after its method, and the accessors' names are ours.
struct Unk005861c4 : public MtObject {
    uCameraManage* FUN_005861c4(); // the camera it is seen through

    bool isFlag(u32 bit) const {
        return (unkCB0 & bit) != 0;
    }
    bool isUnkCB0() const {
        return isFlag(1);
    }

    char unk04[0xcac];
    u32 unkCB0;
};

class sPlayer : public MtSingleton<sPlayer> {
    MT_CLASS(sPlayer)

    // The names of the list's types are ours.
    struct Node {
        char unk00[8];
        Node* mpNext;
        char unk0C[4];
        Unk005861c4* mpObject;
    };

    struct Iterator {
        Iterator(Node* node) : mpNode(node) {
        }
        bool operator!=(const Iterator& other) const {
            return mpNode != other.mpNode;
        }

        Node* mpNode;
    };

    // Probably a list of the players.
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

    // Probably finds the object's place in the list.
    void* FUN_00572fec(MtObject* object);

    List unk18;
};

} // namespace mercs

#endif
