#include "engine/cGUIObjNull.h"

#include <float.h>

#ifdef NON_MATCHING
// Two registers that hold the scale's constants are the other way round (6 words).
MT_NEW_INSTANCE(cGUIObjNull)
#endif
MT_NEW_INSTANCE(cGUIObjChildAnimationRoot)

void cGUIObjNull::FUN_001c9808(f32 scale) {
    if (mScale.x != scale) {
        if (isYUp() && scale < FLT_EPSILON) {
            scale = FLT_EPSILON;
        }
        mScale.x = scale;
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

void cGUIObjNull::FUN_001c9848(f32 scale) {
    if (mScale.y != scale) {
        if (isYUp() && scale < FLT_EPSILON) {
            scale = FLT_EPSILON;
        }
        mScale.y = scale;
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

void cGUIObjNull::FUN_001c9888(f32 scale) {
    if (mScale.z != scale) {
        if (isYUp() && scale < FLT_EPSILON) {
            scale = FLT_EPSILON;
        }
        mScale.z = scale;
        mFlag |= FLAG_MATRIX_CHANGED;
    }
}

cGUIObjNull::~cGUIObjNull() {
}

cGUIObject* cGUIObjChildAnimationRoot::vf18(u32 id) {
    return mId == id ? this : 0;
}

void cGUIObjChildAnimationRoot::FUN_0031eefc(bool value) {
    mChildAnimPlay = value ? 1 : 0;
}

void cGUIObjChildAnimationRoot::FUN_0031ef14(s32 frame) {
    for (cGUIObject* child = mpChild; child; child = child->mpNext) {
        FUN_0031ef84(child, static_cast<f32>(frame));
    }
}

void cGUIObjChildAnimationRoot::FUN_0031ef84(cGUIObject* object, f32 frame) {
    object->FUN_0012fe74(true, frame);
    for (cGUIObject* child = object->mpChild; child; child = child->mpNext) {
        FUN_0031ef84(child, frame);
    }
}

cGUIObjChildAnimationRoot::~cGUIObjChildAnimationRoot() {
}

f32 cGUIObjNull::FUN_006bd7a4() const {
    return mScale.x;
}

f32 cGUIObjNull::FUN_006bd7ac() const {
    return mScale.y;
}

f32 cGUIObjNull::FUN_006bd7b4() const {
    return mScale.z;
}

bool cGUIObjChildAnimationRoot::FUN_006d5988() const {
    return mChildAnimPlay;
}
