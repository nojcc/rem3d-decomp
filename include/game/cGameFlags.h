#ifndef GAME_C_GAME_FLAGS_H
#define GAME_C_GAME_FLAGS_H

#include "engine/MtArray.h"
#include "engine/MtSingleton.h"

namespace mercs {

// The groups of flags. cGameFlags is registered once for each.
class Common;
class Enemy;
class Event;
class Mission;
class Player;
class Positive;
class System;

// A set of the game's flags. Only the member function used is declared.
class cFlagsInterface : public MtObject {
    MT_CLASS(cFlagsInterface)

    virtual ~cFlagsInterface();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool vf28(u32 no); // probably whether flag no is set
    virtual void vf2C();
    virtual u32 vf30(); // probably the number of flags
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual u32* vf40(u32 no); // where flag no's value is kept

    char unk04[8];
};

// The flags of one group, which T names. It is registered once for each.
template <class T> class cGameFlags : public cFlagsInterface {
    MT_CLASS(cGameFlags)

    char unk0C[8];
};

// Probably the system that keeps the sets of flags. Only the members used are declared; the names are ours.
class Unk008d5820 : public MtSingleton<Unk008d5820> {
  public:
    // The set of the group that T names, or null.
    template <class T> cFlagsInterface* find() const {
        cFlagsInterface* found = 0;
        for (u32 i = 0; i < unk18.mLength; i++) {
            cFlagsInterface* flags = static_cast<cFlagsInterface*>(unk18.mpArray[i]);
            if (flags && flags->getDTI()->getID() == cGameFlags<T>::DTI.getID()) {
                found = flags;
                break;
            }
        }
        return found;
    }

    cFlagsInterface* FUN_007f5c18(); // the set of the mission's flags, or null

    MtArray unk18;
};

} // namespace mercs

#endif
