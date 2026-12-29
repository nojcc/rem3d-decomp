#ifndef DEMO_S_PLAYER_H
#define DEMO_S_PLAYER_H

#include "engine/MtSingleton.h"

namespace app {

class uCameraManage;

// The element of sPlayer's list: probably a player. Its name, after its method, and the accessors' names are ours.
struct Unk00418ca0 {
    uCameraManage* FUN_00418ca0(); // the camera it is seen through

    bool isFlag(u32 bit) const {
        return (unkCB0 & bit) != 0;
    }
    bool isUnkCB0() const {
        return isFlag(1);
    }

    char unk00[0xcb0];
    u32 unkCB0;
};

class sPlayer : public MtSingleton<sPlayer> {
    MT_CLASS(sPlayer)

    // The names of the list's types are ours.
    struct Node {
        char unk00[8];
        Node* mpNext;
        char unk0C[4];
        Unk00418ca0* mpObject;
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

    List unk18;
};

} // namespace app

#endif
