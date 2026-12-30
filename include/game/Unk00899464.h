#ifndef GAME_UNK00899464_H
#define GAME_UNK00899464_H

#include "game/Unk00899590.h"

namespace mercs {

// A list of the links that objects of a kind hold, such as sPlayer's of the players. Each kind of object has its own
// vtable and copies of the functions, so it is a template. The names here are ours.
template <class T> class Unk00899464 {
  public:
    class Iterator {
      public:
        Iterator(Unk00899450* link) : mpLink(link) {
        }
        Iterator(const Iterator& other) : mpLink(other.mpLink) {
        }
        bool operator==(Iterator other) const {
            return mpLink == other.mpLink;
        }
        bool operator!=(const Iterator& other) const {
            return mpLink != other.mpLink;
        }
        void operator++() {
            mpLink = mpLink->mpNext;
        }
        Iterator operator++(int) {
            Iterator old(*this);
            mpLink = mpLink->mpNext;
            return old;
        }
        Unk00899590<T>* getLink() const {
            return static_cast<Unk00899590<T>*>(mpLink);
        }
        T* operator*() const {
            return getLink()->get();
        }

        Unk00899450* mpLink;
    };

    Unk00899464() : mpEnd(&mEnd) {
        mEnd.mpPrev = mEnd.mpNext = &mEnd;
    }
    virtual ~Unk00899464() {
        clear();
    }
    Iterator begin() const {
        return mEnd.mpNext;
    }
    Iterator end() const {
        return mpEnd;
    }
    s32 size() const {
        s32 num = 0;
        for (Iterator it = begin(), last = end(); it != last; ++it) {
            num++;
        }
        return num;
    }
    // The link of the list that is for the same object as link, or no link.
    Iterator find(Unk00899590<T>* link) const;
    // Takes every link out of the list.
    void clear();
    // Takes a link out and returns the one that followed it.
    Iterator erase(Iterator it) {
        Iterator next(it.mpLink->mpNext);
        Unk00899450* link = it.mpLink;
        link->remove();
        link->vf08();
        return next;
    }
    // Takes the links from first up to last out and returns last.
    Iterator erase(Iterator first, Iterator last) {
        while (first != last) {
            erase(first++);
        }
        return last;
    }
    // Whether a link of the list is for the same object as link.
    bool contains(Unk00899590<T>* link) const {
        for (Iterator it = begin(), last = end(); it != last; ++it) {
            if (it.getLink()->get() == link->get()) {
                return true;
            }
        }
        return false;
    }
    void pushBack(Unk00899450* link) {
        link->insertBefore(mpEnd);
    }

    Unk00899450 mEnd; // the list is a ring through this link
    Unk00899450* mpEnd;

    static Iterator sNone; // of no link
};

template <class T> typename Unk00899464<T>::Iterator Unk00899464<T>::find(Unk00899590<T>* link) const {
    for (Iterator it = begin(); it != end(); it++) {
        if (it.getLink()->isFor(link)) {
            return it;
        }
    }
    return Iterator(0);
}

template <class T> void Unk00899464<T>::clear() {
    erase(begin(), end());
}

template <class T> typename Unk00899464<T>::Iterator Unk00899464<T>::sNone(0);

} // namespace mercs

#endif
