#include "engine/cGUIObjPolygon.h"

#include "engine/Draw.h"
#include "engine/sGUI.h"

// NON_MATCHING: the original calls the constructor, which is inlined here.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(cGUIObjPolygon)
#endif

void cGUIObjPolygon::FUN_00227cd4(u32 mask) {
    mMask = mask;
}

void cGUIObjPolygon::FUN_00227cec(u32 state) {
    mBlendState = state;
}

void cGUIObjPolygon::FUN_0022840c(const MtColor& color) {
    if (color.rgba != mVertexColorLT.rgba) {
        mVertexColorLT = mVertexColorRT = mVertexColorLB = mVertexColorRB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_00228440(const MtColor& color) {
    if (color.rgba != mVertexColorLB.rgba) {
        mVertexColorLB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_00228468(const MtColor& color) {
    if (color.rgba != mVertexColorLT.rgba) {
        mVertexColorLT = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_00228490(const MtColor& color) {
    if (color.rgba != mVertexColorRB.rgba) {
        mVertexColorRB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_002284b8(const MtColor& color) {
    if (color.rgba != mVertexColorRT.rgba) {
        mVertexColorRT = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_002284e0(const MtColor& color) {
    if (color.rgba != mVertexColorLT.rgba) {
        mVertexColorLT = mVertexColorRT = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_0022850c(const MtColor& color) {
    if (color.rgba != mVertexColorLB.rgba) {
        mVertexColorLB = mVertexColorRB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_00228538(const MtColor& color) {
    if (color.rgba != mVertexColorLT.rgba) {
        mVertexColorLT = mVertexColorLB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::FUN_00228564(bool reverse) {
    mReverse = reverse ? 1 : 0;
    setUnk5E(0, 3 | 3 << 3 | 3 << 6); // all three of the settings
}

void cGUIObjPolygon::FUN_0022858c(const MtColor& color) {
    if (color.rgba != mVertexColorRT.rgba) {
        mVertexColorRT = mVertexColorRB = color;
        setUnk5E(3, 3);
    }
}

void cGUIObjPolygon::vf2C(Draw* context) {
    if (mMask == 1 || mMask == 2) {
        context->FUN_0046aac0();
    }
}

void cGUIObjPolygon::FUN_00228e88(const MtFloat2& size) {
    if (mSize.x != size.x || mSize.y != size.y) {
        mSize = size;
        setUnk5E(0, 3);
    }
}

void cGUIObjPolygon::vf24(Draw* context) {
    if (mMask == 1 || mMask == 2) {
        context->FUN_0046acc4();
    }
}

cGUIObjPolygon::cGUIObjPolygon() : mSize(32.0f, 32.0f), mMask(0), mBlendState(1) {
    mVertexColorRB = mVertexColorLB = mVertexColorRT = mVertexColorLT = DAT_008b6490;
    mPolygon = sGUI::getInstance()->FUN_004717ac();
}

cGUIObjPolygon::~cGUIObjPolygon() {
    sGUI::getInstance()->FUN_00471670(mPolygon);
}

u32 cGUIObjPolygon::FUN_006c4128() const {
    return mMask;
}

u32 cGUIObjPolygon::FUN_006c4134() const {
    return mBlendState;
}

MtColor cGUIObjPolygon::FUN_006c4144() const {
    return mVertexColorLT;
}

MtColor cGUIObjPolygon::FUN_006c4150() const {
    return mVertexColorLB;
}

MtColor cGUIObjPolygon::FUN_006c415c() const {
    return mVertexColorLT;
}

MtColor cGUIObjPolygon::FUN_006c4168() const {
    return mVertexColorRB;
}

MtColor cGUIObjPolygon::FUN_006c4174() const {
    return mVertexColorRT;
}

MtColor cGUIObjPolygon::FUN_006c4180() const {
    return mVertexColorLT;
}

MtColor cGUIObjPolygon::FUN_006c418c() const {
    return mVertexColorLB;
}

MtColor cGUIObjPolygon::FUN_006c4198() const {
    return mVertexColorLT;
}

u32 cGUIObjPolygon::FUN_006c41a4() const {
    return mReverse;
}

MtColor cGUIObjPolygon::FUN_006c41b4() const {
    return mVertexColorRT;
}

MtFloat2 cGUIObjPolygon::FUN_006c420c() const {
    return mSize;
}
