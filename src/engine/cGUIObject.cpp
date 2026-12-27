#include "engine/cGUIObject.h"

#include <math.h>

#include "engine/MtPropertyList.h"
#include "engine/cGUIObjNull.h"

cGUIObject::cGUIObject()
    : mId(0xffffffff), mFlag(0x60001), mPriority(0), mFrameNum(0), mLoopStartFrame(0), mFrame(-1.0f), mUnk60Num(0),
      mUnk64Num(0), mpUnk60(0), mpUnk64(0), mpChild(0), mpNext(0), mpParent(0), unk74(0), unk78(0) {
    mUnk5E = 0;
    setUnk5E(0, 3);
    setUnk5E(3, 3);
    setUnk5E(6, 3);
}

cGUIObject::~cGUIObject() {
    void* tracks = mpUnk64;
    if (tracks) {
        DTI.getAllocator()->free(tracks);
        mpUnk64 = 0;
    }
    for (cGUIObject* child = mpChild; child;) {
        cGUIObject* next = child->mpNext;
        delete child;
        child = next;
    }
}

MtObject* cGUIObject::Dti::newInstance() const {
    return 0;
}

void cGUIObject::vf30(const MtMatrix& matrix) {
    mMatrix = matrix;
}

// Not placed: the constant table of the original is one with those of other files, so the offsets into it differ.
#ifdef NON_MATCHING
void cGUIObject::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Object Property", MtProperty::TYPE_PAGE_BEGIN, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mId", &mId, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Visible", MtProperty::TYPE_BOOL, &cGUIObject::isVisible, &cGUIObject::setVisible));
    list->FUN_002234b8(
        MtProperty(this, "Priority", MtProperty::TYPE_U32, &cGUIObject::getPriority, &cGUIObject::setPriority));
    list->FUN_002234b8(MtProperty(this, "Loop", MtProperty::TYPE_BOOL, &cGUIObject::isLoop, &cGUIObject::setLoop));
    list->FUN_002234b8(MtProperty(this, "LoopStartFrame", MtProperty::TYPE_U32, &cGUIObject::getLoopStartFrame,
                                  &cGUIObject::setLoopStartFrame));
    list->FUN_002234b8(
        MtProperty(this, "FixFrame", MtProperty::TYPE_BOOL, &cGUIObject::isFixFrame, &cGUIObject::setFixFrame));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

void cGUIObject::setVisible(bool visible) {
    if (visible) {
        mFlag |= FLAG_VISIBLE;
    } else {
        mFlag &= ~FLAG_VISIBLE;
    }
}

// The flag test of the original goes through a register.
#ifdef NON_MATCHING
// The name is ours: the last child, in reverse order, that is visible and holds the point.
static inline cGUIObject* findChild(cGUIObject* object, s32 x, s32 y) {
    cGUIObject* done = 0;
    for (cGUIObject* child = object->mpChild; child != done;) {
        if (child->mpNext != done) {
            child = child->mpNext;
        } else {
            if ((child->mFlag & 1) && child->vf34(x, y)) {
                return child;
            }
            done = child;
            child = object->mpChild;
        }
    }
    return 0;
}

s32 cGUIObject::FUN_0012f774(s32 x, s32 y) {
    cGUIObject* object = this;
    cGUIObject* hit = 0;
    bool back = false;
    do {
        if (!back && (object->mFlag & FLAG_VISIBLE)) {
            object->mFlag |= FLAG_VISIT;
        }
        if (!back && (object->mFlag & FLAG_VISIT) && object->mpChild) {
            object = object->mpChild;
        } else if (object->mpNext) {
            back = false;
            if (object->mFlag & FLAG_VISIT) {
                hit = findChild(object, x, y);
                object->mFlag &= ~FLAG_VISIT;
            }
            object = object->mpNext;
        } else {
            object->mFlag &= ~FLAG_VISIT;
            object = object->mpParent;
            if (!object) {
                break;
            }
            back = true;
            if (object->mFlag & FLAG_VISIT) {
                hit = findChild(object, x, y);
                object->mFlag &= ~FLAG_VISIT;
            }
        }
        if (hit) {
            return hit->mId;
        }
    } while (object != this);
    mFlag &= ~FLAG_VISIT;
    return -1;
}
#endif

void cGUIObject::setFixFrame(bool fix) {
    if (fix) {
        mFlag |= FLAG_FIX_FRAME;
    } else {
        mFlag &= ~FLAG_FIX_FRAME;
    }
}

void cGUIObject::setPriority(u32 priority) {
    if (mPriority != priority) {
        mPriority = priority < 0xffff ? priority : 0xffff;
        if (mpParent) {
            mpParent->mFlag |= FLAG_SORT;
        }
    }
}

// The original tests the flags and clears them in another way.
#ifdef NON_MATCHING
void cGUIObject::FUN_0012f968(const MtMatrix& matrix, bool force) {
    cGUIObject* object = this;
    cGUIObject* parent = mpParent;
    bool back = false;
    if (force) {
        mFlag |= FLAG_MATRIX_CHANGED;
    }
    do {
        if (!back) {
            if (parent) {
                if (parent->mFlag & FLAG_MATRIX_CHANGED) {
                    object->mFlag |= FLAG_MATRIX_CHANGED;
                }
                if (object->mFlag & FLAG_MATRIX_CHANGED) {
                    object->vf30(parent->mMatrix);
                }
            } else if (object->mFlag & FLAG_MATRIX_CHANGED) {
                object->vf30(matrix);
            }
            object->mFlag |= FLAG_VISIT;
        }
        if (!back && (object->mFlag & FLAG_VISIT) && object->mpChild) {
            parent = object;
            object = object->mpChild;
        } else if (object->mpNext) {
            back = false;
            if (object->mFlag & FLAG_VISIT) {
                object->mFlag &= ~(FLAG_MATRIX_CHANGED | FLAG_VISIT);
            }
            object = object->mpNext;
        } else {
            if (object->mFlag & FLAG_VISIT) {
                object->mFlag &= ~(FLAG_MATRIX_CHANGED | FLAG_VISIT);
            }
            object = object->mpParent;
            if (!object) {
                break;
            }
            parent = object->mpParent;
            back = true;
        }
    } while (object != this);
    mFlag &= ~(FLAG_MATRIX_CHANGED | FLAG_VISIT);
}
#endif

void cGUIObject::vf40() {
}

void cGUIObject::FUN_0012fdf4(u32 num) {
    mUnk64Num = num;
    mpUnk64 = static_cast<Unk64*>(vf38(mUnk64Num * sizeof(Unk64)));
}

cGUIObject* cGUIObject::vf18(u32 id) {
    if (mId == id) {
        return this;
    }
    for (cGUIObject* child = mpChild; child; child = child->mpNext) {
        cGUIObject* found = child->vf18(id);
        if (found) {
            return found;
        }
    }
    return 0;
}

void cGUIObject::FUN_0012fe74(bool force, f32 frame) {
    if (!force && (mFlag & FLAG_FIX_FRAME)) {
        return;
    }
    if (mFlag & FLAG_LOOP) {
        if (mFrameNum < static_cast<u32>(frame)) {
            f32 start = mLoopStartFrame;
            f32 rest = fmodf(frame, mFrameNum + 1);
            frame = start + rest;
        }
    }
    f32 prevFrame = mFrame;
    if (prevFrame != frame) {
        mFrame = frame;
        mFlag |= FLAG_FRAME_CHANGED;
        Unk64* track = mpUnk64;
        for (u32 i = 0; i < mUnk64Num; i++, track++) {
            const TrackData* data = track->mpData;
            if ((data->type == 12 || data->type == 15) && mFrame != prevFrame) {
                const Key* key = data->mpKey;
                for (u32 j = 0; j < data->keyNum; j++, key++) {
                    if (key->frame == static_cast<u32>(mFrame)) {
                        track->FUN_00469b00(true, mFrame, -1.0f);
                    }
                }
            }
        }
    }
}

void cGUIObject::setLoopStartFrame(u16 frame) {
    mLoopStartFrame = frame;
}

void cGUIObject::vf28(void* context) {
}

// The original calls the constructor of MtPropertyList, which is inline here.
#ifdef NON_MATCHING
void cGUIObject::vf1C() {
    mFrame = -1.0f;
    mMatrix = DAT_008edb80;
    mFlag |= FLAG_MATRIX_CHANGED;
    if (mpParent) {
        mpParent->mFlag |= FLAG_SORT;
    }
    Unk60* initial = mpUnk60;
    MtPropertyList list;
    vf10(&list);
    for (u32 i = 0; i < mUnk60Num; i++, initial++) {
        initial->FUN_004697f8(&list);
    }
    Unk64* track = mpUnk64;
    for (u32 j = 0; j < mUnk64Num; j++, track++) {
        track->FUN_00469b00(true, 0.0f, 0.0f);
    }
}

void cGUIObject::vf20(f32 delta) {
    if (mFlag & FLAG_ANIMATION) {
        f32 prevFrame = mFrame;
        if (prevFrame < 0.0f) {
            Unk60* initial = mpUnk60;
            MtPropertyList list;
            vf10(&list);
            for (u32 i = 0; i < mUnk60Num; i++, initial++) {
                initial->FUN_004697f8(&list);
            }
            mFrame = 0.0f;
            prevFrame = -1.0f;
        }
        if (mFrame < 65535.0f) {
            mFrame += delta;
        }
        if (mFlag & FLAG_LOOP) {
            if (mFrameNum < static_cast<u32>(mFrame)) {
                f32 start = mLoopStartFrame;
                f32 rest = fmodf(mFrame, mFrameNum + 1);
                mFrame = start + rest;
                start = mLoopStartFrame;
                rest = fmodf(prevFrame, mFrameNum + 1);
                prevFrame = start + rest;
            }
        }
        if (mFrame != prevFrame || (mFlag & FLAG_FRAME_CHANGED)) {
            Unk64* track = mpUnk64;
            for (u32 j = 0; j < mUnk64Num; j++, track++) {
                track->FUN_00469b00(false, mFrame, prevFrame);
            }
            mFlag &= ~FLAG_FRAME_CHANGED;
        }
    }
}
#endif

// The registers of the original loops differ.
#ifdef NON_MATCHING
void cGUIObject::FUN_001302f4() {
    u32 num = 0;
    for (cGUIObject* child = mpChild; child; child = child->mpNext) {
        num++;
    }
    for (u32 i = 0; i < num; i++) {
        cGUIObject* child = mpChild;
        cGUIObject* prev = 0;
        for (u32 j = 0; j < num; j++) {
            cGUIObject* next = child->mpNext;
            if (next && next->mPriority < child->mPriority) {
                child->FUN_00130748(next->mpNext);
                next->FUN_00130748(child);
                if (prev) {
                    prev->FUN_00130748(next);
                } else {
                    FUN_00130788(next);
                }
                prev = next;
            } else {
                prev = child;
                child = next;
            }
        }
    }
    mFlag &= ~FLAG_SORT;
}
#endif

void cGUIObject::FUN_001303d4() {
}

void cGUIObject::vf2C(void* context) {
}

// The original has the sort inline.
#ifdef NON_MATCHING
void cGUIObject::FUN_001303dc(void* context) {
    cGUIObject* object = mpChild;
    if (!object) {
        return;
    }
    if (mFlag & FLAG_SORT) {
        FUN_001302f4();
    }
    bool back = false;
    do {
        if (!back) {
            if (object->mFlag & FLAG_VISIBLE) {
                object->vf24(context);
                object->vf28(context);
                object->mFlag |= FLAG_VISIT;
            }
            if (object->mFlag & FLAG_SORT) {
                object->FUN_001302f4();
            }
        }
        if (!back && (object->mFlag & FLAG_VISIT) && object->mpChild) {
            object = object->mpChild;
        } else if (object->mpNext) {
            back = false;
            if (object->mFlag & FLAG_VISIT) {
                object->vf2C(context);
                object->mFlag &= ~FLAG_VISIT;
            }
            object = object->mpNext;
        } else {
            if (object->mFlag & FLAG_VISIT) {
                object->vf2C(context);
                object->mFlag &= ~FLAG_VISIT;
            }
            object = object->mpParent;
            if (!object) {
                break;
            }
            back = true;
        }
    } while (object != this);
    mFlag &= ~FLAG_VISIT;
}
#endif

void cGUIObject::FUN_001305f0() {
    vf1C();
    for (cGUIObject* child = mpChild; child; child = child->mpNext) {
        child->FUN_001305f0();
    }
}

// The flag tests of the original differ.
#ifdef NON_MATCHING
void cGUIObject::FUN_0013062c(f32 delta) {
    cGUIObject* object = this;
    bool back = false;
    do {
        if (!back) {
            object->mFlag |= FLAG_VISIT;
            if ((object->mFlag & FLAG_400000) && !(static_cast<cGUIObjChildAnimationRoot*>(object)->unkB8 & 1)) {
                object->mFlag &= ~FLAG_VISIT;
            }
            object->vf20((object->mFlag & FLAG_FIX_FRAME) ? 0.0f : delta);
            if (object->mFlag & FLAG_MATRIX_CHANGED) {
                mFlag |= FLAG_MATRIX_CHANGED;
            }
        }
        if (!back && (object->mFlag & FLAG_VISIT) && object->mpChild) {
            object = object->mpChild;
        } else if (object->mpNext) {
            back = false;
            object->mFlag &= ~FLAG_VISIT;
            object = object->mpNext;
        } else {
            object->mFlag &= ~FLAG_VISIT;
            object = object->mpParent;
            if (!object) {
                break;
            }
            back = true;
        }
    } while (object != this);
    mFlag &= ~FLAG_VISIT;
}
#endif

void cGUIObject::setLoop(bool loop) {
    if (loop) {
        mFlag |= FLAG_LOOP;
    } else {
        mFlag &= ~FLAG_LOOP;
    }
}

void cGUIObject::FUN_00130748(cGUIObject* next) {
    mpNext = next;
    if (next) {
        next->mpParent = mpParent;
    }
}

void* cGUIObject::vf38(u32 size) {
    return DTI.getAllocator()->alloc(size, 16);
}

void cGUIObject::FUN_00130788(cGUIObject* child) {
    mpChild = child;
    if (child) {
        child->mpParent = this;
    }
}

void cGUIObject::vf24(void* context) {
}

bool cGUIObject::isFixFrame() const {
    return mFlag & FLAG_FIX_FRAME ? true : false;
}

u32 cGUIObject::getPriority() const {
    return mPriority;
}

u32 cGUIObject::getLoopStartFrame() const {
    return mLoopStartFrame;
}

bool cGUIObject::isLoop() const {
    return mFlag & FLAG_LOOP ? true : false;
}

bool cGUIObject::vf34(s32 x, s32 y) const {
    return false;
}

bool cGUIObject::isVisible() const {
    return mFlag & FLAG_VISIBLE ? true : false;
}
