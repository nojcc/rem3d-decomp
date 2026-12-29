#ifndef ENGINE_MT_SINGLETON_H
#define ENGINE_MT_SINGLETON_H

#include "engine/cSystem.h"

// Classes with one instance. The pointer to it is volatile: the code reads it again before each use, unless the
// source keeps it in a local. The names here are ours.

// The pointer of a class that declares it itself. It starts as zero without any code.
#define MT_SINGLETON(T)            \
  public:                          \
    static T* volatile mpInstance; \
    static T* getInstance() {      \
        return mpInstance;         \
    }

// The same for a class whose pointer is not volatile.
#define MT_PLAIN_SINGLETON(T) \
  public:                     \
    static T* mpInstance;     \
    static T* getInstance() { \
        return mpInstance;    \
    }

// The pointers of a MtSingleton.
template <class T, u32 N> struct MtInstances {
    T* volatile mp[N];

    MtInstances() {
        for (u32 i = 0; i < N; i++) {
            mp[i] = 0;
        }
    }
    void set(u32 no, T* p) {
        mp[no] = p;
    }
};

// The base of a system T with one instance. The pointers are static data of a template, so each file that uses them
// sets them to zero in its static initialiser, under a guard. A file whose initialiser is not built yet declares
// the instantiation with extern template. N is probably the number of instances; every system found has one.
template <class T, u32 N = 1> class MtSingleton : public cSystem {
  public:
    MtSingleton() : unk14(0) {
        sInstances.set(unk14, static_cast<T*>(this));
    }
    virtual ~MtSingleton() {
        sInstances.set(unk14, 0);
        unk14 = N;
    }
    static T* getInstance() {
        return sInstances.mp[0];
    }

    u32 unk14; // the index of the instance's pointer
    static MtInstances<T, N> sInstances;
};

template <class T, u32 N> MtInstances<T, N> MtSingleton<T, N>::sInstances;

#endif
