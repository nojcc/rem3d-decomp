#ifndef GAME_S_GAME_SYSTEMS_H
#define GAME_S_GAME_SYSTEMS_H

#include "engine/MtSingleton.h"
#include "game/Owned.h"

namespace mercs {

// What each instantiation keeps. The four names are those of the registrations (sGameSystems<Game> and so on),
// and the numbers of systems follow from the registered sizes. The destructor of the one for a stage (0x499b44)
// deletes each pointer it holds, so they are owned; the others are declared the same way, which is a guess.
// Their classes are not all declared, so they are only known as systems.
struct Game {
    OwnedPtr<cSystem> unk0[15];
};
struct Mission {
    OwnedPtr<cSystem> unk0[10];
};
struct Resident {
    OwnedPtr<cSystem> unk0[1];
};
struct Stage {
    OwnedPtr<cSystem> unk0[2];
};

// Creates and updates the systems that live as long as T.
template <class T> class sGameSystems : public MtSingleton<sGameSystems<T>, 1> {
    MT_CLASS(sGameSystems)

    sGameSystems();
    virtual ~sGameSystems();
    virtual void vf1C(); // updates the systems

    T mSystems;
};

typedef sGameSystems<Mission> MissionSystems;
typedef sGameSystems<Stage> StageSystems;

} // namespace mercs

#endif
