#ifndef GAME_S_ID_TROFY_H
#define GAME_S_ID_TROFY_H

#include "engine/MtSingleton.h"

namespace mercs {

// Probably shows that an achievement was unlocked.
class sIDTrofy : public MtSingleton<sIDTrofy> {
    MT_CLASS(sIDTrofy)

    // The last numbers put in, the oldest dropped. The names are ours.
    struct Queue {
        static const u32 NUM = 9;

        static u32 wrap(u32 pos) {
            while (pos >= NUM) {
                pos -= NUM;
            }
            return pos;
        }
        void push(u32 value) {
            u32 num = mTail >= mHead ? mTail - mHead : NUM - mHead + mTail;
            if (num + 1 >= NUM) {
                mHead = wrap(mHead + 1);
            }
            mData[mTail] = value;
            mTail = wrap(mTail + 1);
        }

        u32 mData[NUM];
        u32 mHead;
        u32 mTail;
    };

    Queue unk18; // the achievements to show
    u32 unk44;
};

} // namespace mercs

#endif
