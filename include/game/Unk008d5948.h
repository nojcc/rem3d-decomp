#ifndef GAME_UNK008D5948_H
#define GAME_UNK008D5948_H

#include "engine/MtSingleton.h"
#include "engine/uCoord.h"

namespace mercs {

// The single instance whose pointer is at 0x8D5948. It keeps a list of objects.
class Unk008d5948 {
    MT_SINGLETON(Unk008d5948)

  public:
    struct Node {
        char unk00[8];
        Node* unk08;
        u32 unk0C;
        uCoord* unk10;
    };

    // The names Node and Iterator are ours.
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

    Iterator getUnk28() const {
        return unk28;
    }
    Iterator getUnk2C() const {
        return unk2C;
    }

    char unk00[0x28];
    Node* unk28; // the first node
    Node* unk2C; // the end of the list
};

} // namespace mercs

#endif
