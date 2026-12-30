#ifndef GAME_UNK005F2150_H
#define GAME_UNK005F2150_H

#include "engine/MtMath.h"
#include "game/UnkCallback.h"

#include <float.h>

namespace mercs {

// A value on its way from one to another over a time, along a curve. The names are ours; the type's is after the
// curve it holds until another is set.
template <class T> struct Unk005f2150 {
    // Sets it off.
    void start(const T& from, const T& to, f32 length, f32 (*curve)(f32)) {
        mFrom = from;
        mTo = to;
        mTimer.unk04 = length;
        mTimer.unk00 = 0.0f;
        mTimer.unk08 = curve;
    }
    bool isEnd() const {
        return mTimer.unk04 - mTimer.unk00 <= 0.0f;
    }
    void step(f32 time) {
        mTimer.unk00 += time;
        if (mTimer.unk00 > mTimer.unk04) {
            mTimer.unk00 = mTimer.unk04;
        }
    }
    void finish() {
        step(mTimer.unk04 - mTimer.unk00);
    }
    // The part of the way that has passed, from 0 to 1.
    f32 getRate() const {
        f32 time = mTimer.unk00;
        f32 rate = 1.0f;
        if (MtIsLess(FLT_EPSILON, mTimer.unk04)) {
            rate = MtClamp(time / mTimer.unk04, 0.0f, 1.0f);
        }
        return rate;
    }
    T getValue() const;

    T mFrom;
    T mTo;
    UnkCallback mTimer; // the time passed, the length and the curve
};

// Outside the class, so that the copies the image holds out of line can be instantiated.
template <class T> T Unk005f2150<T>::getValue() const {
    f32 rate = getRate();
    T value = mTo - mFrom;
    value *= mTimer.unk08(rate);
    value += mFrom;
    return value;
}

} // namespace mercs

#endif
