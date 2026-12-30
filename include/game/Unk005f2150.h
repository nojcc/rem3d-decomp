#ifndef GAME_UNK005F2150_H
#define GAME_UNK005F2150_H

#include "engine/MtMath.h"
#include "game/UnkCallback.h"

#include <float.h>

namespace mercs {

// A value on its way from one to another over a time, along a curve. The names are ours; the type's is after the
// curve it holds until another is set.
template <class T> struct Unk005f2150 {
    Unk005f2150() : mTime(0.0f), mLength(0.0f), mCurve(FUN_005f2150) {
    }
    // Sets it off.
    void start(const T& from, const T& to, f32 length, f32 (*curve)(f32)) {
        mFrom = from;
        mTo = to;
        mLength = length;
        mTime = 0.0f;
        mCurve = curve;
    }
    bool isEnd() const {
        return mLength - mTime <= 0.0f;
    }
    void step(f32 time) {
        mTime += time;
        if (mTime > mLength) {
            mTime = mLength;
        }
    }
    void finish() {
        step(mLength - mTime);
    }
    // The part of the way that has passed, from 0 to 1.
    f32 getRate() const {
        f32 time = mTime;
        f32 rate = 1.0f;
        if (MtIsLess(FLT_EPSILON, mLength)) {
            rate = MtClamp(time / mLength, 0.0f, 1.0f);
        }
        return rate;
    }
    T getValue() const;

    T mFrom;
    T mTo;
    f32 mTime;   // passed
    f32 mLength; // the whole time
    f32 (*mCurve)(f32);
};

// Outside the class, so that the copies the image holds out of line can be instantiated.
template <class T> T Unk005f2150<T>::getValue() const {
    f32 rate = getRate();
    T value = mTo - mFrom;
    value *= mCurve(rate);
    value += mFrom;
    return value;
}

} // namespace mercs

#endif
