#ifndef GAME_UNK00899720_H
#define GAME_UNK00899720_H

#include "engine/MtSingleton.h"

namespace mercs {

// A base that a system with one instance has after cSystem: it keeps the pointer to the instance as MtSingleton does,
// behind a vtable of its own. N is probably the number of instances. The names here are ours.
template <class T, u32 N = 1> class Unk00899720 {
  public:
    Unk00899720() : unk04(0) {
        sInstances.set(unk04, static_cast<T*>(this));
    }
    virtual ~Unk00899720() {
        sInstances.set(unk04, 0);
        unk04 = N;
    }
    static T* getInstance() {
        return sInstances.mp[0];
    }

    u32 unk04; // the index of the instance's pointer
    static MtInstances<T, N> sInstances;
};

template <class T, u32 N> MtInstances<T, N> Unk00899720<T, N>::sInstances;

} // namespace mercs

#endif
