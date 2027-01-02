#ifndef GAME_U_PL_H
#define GAME_U_PL_H

#include "game/uPlayer.h"

namespace mercs {

// The kinds of player, as the names of uPl's classes have them.
struct Chris;
struct Jill;
struct Rebecca;
struct Claire;
struct Hunk;
struct Barry;
struct Krauser;
struct Wesker;
struct ChrisCos2;
struct JillCos2;
struct RebeccaCos2;
struct ClaireCos2;
struct HunkCos2;
struct BarryCos2;
struct KrauserCos2;
struct WeskerCos2;

// A player of one kind.
template <class T> class uPl : public uPlayer {
    MT_CLASS(uPl)

    // Probably specialised for each kind: these lie among the functions that no template makes.
    virtual Unk004e8b24List vf70() const;
    virtual const Unk0058a380* vfC0();

    static const Unk0058a380 smParam; // the name is ours
};

template <class T> const Unk0058a380* uPl<T>::vfC0() {
    return &smParam;
}

} // namespace mercs

#endif
