#ifndef GAME_UNK_0089211C_H
#define GAME_UNK_0089211C_H

#include "engine/cRemoteProcedure.h"

namespace mercs {

class uPlayer;
struct Unk00583d28; // what the calls carry; only passed on here
struct Unk005861f4;
struct Unk00586298;

// What a player holds to send calls to the same player on the other consoles, and to take theirs. It has no
// registration of its own.
class Unk0089211c : public cRemoteProcedure {
  public:
    // These take the calls and pass them to the player.
    void FUN_005821bc(const Unk005861f4& data);
    void FUN_00582374(const Unk00586298& data);
    void FUN_005823f0(const Unk00583d28& data);
    void FUN_00582404();

    uPlayer* mpPlayer; // the name is ours
};

} // namespace mercs

#endif
