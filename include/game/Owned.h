#ifndef GAME_OWNED_H
#define GAME_OWNED_H

#include "engine/MtNew.h"
#include "types.h"

namespace mercs {

// Deletes what it points at. The name is ours, as are those of its members.
template <class T> class OwnedPtr {
  public:
    explicit OwnedPtr(T* p = 0) : mp(p) {
    }
    ~OwnedPtr() {
        delete mp;
    }
    void reset(T* p = 0) {
        OwnedPtr(p).swap(*this);
    }
    void swap(OwnedPtr& other) {
        T* p = other.mp;
        other.mp = mp;
        mp = p;
    }
    T* get() const {
        return mp;
    }
    T* operator->() const {
        return mp;
    }
    // Lets go of what it points at without deleting it.
    void release() {
        mp = 0;
    }
    // Returns null when out of memory, so that new[] constructs nothing then.
    static void* operator new[](size_t size) throw() {
        return ::operator new[](size, Unk00722300());
    }

  private:
    T* mp;
};

// Deletes the array it points at. The name is ours, as are those of its members.
template <class T> class OwnedArray {
  public:
    explicit OwnedArray(T* p = 0) : mp(p) {
    }
    ~OwnedArray() {
        delete[] mp;
    }
    void reset(T* p = 0) {
        OwnedArray(p).swap(*this);
    }
    void swap(OwnedArray& other) {
        T* p = other.mp;
        other.mp = mp;
        mp = p;
    }
    T& operator[](s32 index) const {
        return mp[index];
    }

  private:
    T* mp;
};

} // namespace mercs

#endif
