#ifndef ENGINE_UNK001E1910_H
#define ENGINE_UNK001E1910_H

#include "engine/MtNetUniqueId.h"

// What a network member says of itself. The members' names are the labels of nNetwork::Member's properties with m in
// front, but for mUniqueId, which is ours.
struct Unk001e1910 {
    bool mValid;
    MtNetUniqueId mUniqueId; // the name is ours
    char mName[0x20];
    bool mHost;
    bool mPrivate;

    // Probably empties it; does nothing without one.
    void FUN_001e1910();
};

#endif
