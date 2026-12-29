#ifndef GAME_UNK00899590_H
#define GAME_UNK00899590_H

#include "engine/MtObject.h"

namespace mercs {

// A link in a list, such as the one sCharaBase keeps of the characters. The names of the members are ours.
class Unk00899450 {
  public:
    ~Unk00899450() { // takes the link out of its list
        if (mpPrev) {
            mpPrev->mpNext = mpNext;
        }
        if (mpNext) {
            mpNext->mpPrev = mpPrev;
        }
        mpNext = 0;
        mpPrev = 0;
    }
    virtual void vf00() {
    } // removed from the vtable in the image

    Unk00899450* mpPrev;
    Unk00899450* mpNext;
};

// What a link is in its list for.
class Unk00899554 {
  public:
    ~Unk00899554() {
    }
    virtual void vf00() {
    } // removed from the vtable in the image

    MtObject* mpObject;
};

// A link that an object holds to be in a list of its kind.
template <class T> class Unk00899590 : public Unk00899450, public Unk00899554 {};

} // namespace mercs

#endif
