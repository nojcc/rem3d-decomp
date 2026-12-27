#ifndef ENGINE_MT_NET_OBJECT_H
#define ENGINE_MT_NET_OBJECT_H

#include "engine/MtObject.h"
#include "engine/Unk00267658.h"

#include <string.h>

// Copying and clearing blocks of any alignment. The names are ours.
inline void MtMemcpy(void* dst, const void* src, size_t size) {
    memcpy(dst, src, size);
}
inline void MtMemclr(void* dst, size_t size) {
    memset(dst, 0, size);
}

// Probably the base of the engine's networking objects.
class MtNetObject : public MtObject {
    MT_CLASS(MtNetObject)

    // Probably what went wrong, all zero while nothing has. The type's name is ours; the members' are the
    // property labels'.
    struct Fatal {
        s32 mNo;
        s32 mCause;
        s32 mNative;
    };

    MtNetObject();
    virtual ~MtNetObject();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18() const;                        // probably whether there is an error
    virtual void vf1C(Fatal* out);                    // probably copies the error
    virtual void vf20();                              // probably clears the error
    virtual void vf24(const Fatal* fatal);            // probably records an error, if there is none yet
    virtual void vf28(s32 no, s32 cause, s32 native); // probably the same from its parts

    // Takes mLock, if mIsThreadSafe is set.
    void FUN_001c7180();
    // Releases mLock, if mIsThreadSafe is set.
    void FUN_001c7214() {
        if (mIsThreadSafe) {
            mLockCount--;
            mLock.leave();
        }
    }

    Unk00267658 mLock; // the name is ours
    bool mIsThreadSafe;
    s32 mLockCount;
    Fatal mFatal;
};

#endif
