#ifndef GAME_UNK00899590_H
#define GAME_UNK00899590_H

#include "engine/MtObject.h"

namespace mercs {

// A link in a list, such as the one sCharaBase keeps of the characters. The names of the members are ours.
class Unk00899450 {
  public:
    Unk00899450() {
        mpNext = 0;
        mpPrev = 0;
    }
    ~Unk00899450() {
        remove();
    }
    void remove() { // takes the link out of its list
        if (mpPrev) {
            mpPrev->mpNext = mpNext;
        }
        Unk00899450* next = mpNext;
        if (next) {
            next->mpPrev = mpPrev;
        }
        mpNext = 0;
        mpPrev = 0;
    }
    void insertBefore(Unk00899450* link) { // puts it into a list
        Unk00899450* prev = link->mpPrev;
        mpNext = link;
        mpPrev = prev;
        if (link->mpPrev) {
            link->mpPrev->mpNext = this;
        }
        link->mpPrev = this;
    }
    // The original has zero in the slot: nothing is known of its body. Declared inline, without one, so that it is not
    // the key function.
    inline virtual void vf00();
    // In the third slot, each kind of link has an empty function of its own.
    inline virtual void vf04();
    inline virtual void vf08();

    Unk00899450* mpPrev;
    Unk00899450* mpNext;
};

// What a link is in its list for.
class Unk00899554 {
  public:
    Unk00899554() : mpObject(0) {
    }
    ~Unk00899554() {
    }
    // The original has zero in the slot: nothing is known of its body. Declared inline, without one, so that it is not
    // the key function.
    inline virtual void vf00();

    void* mpObject; // the kinds of object that have a link share no base
};

// A link that an object holds to be in a list of its kind.
template <class T> class Unk00899590 : public Unk00899450, public Unk00899554 {
  public:
    T* get() const {
        return static_cast<T*>(mpObject);
    }
    bool isFor(const Unk00899590* link) const { // whether both are links of one object
        return get() == link->get();
    }
};

} // namespace mercs

#endif
