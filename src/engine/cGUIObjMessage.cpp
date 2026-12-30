#include "engine/cGUIObjMessage.h"

#include "engine/cGUIFontFilter.h"
#include "engine/rGUI.h"
#include "engine/sGUI.h"

// NON_MATCHING: the original calls the constructor, which is inlined here.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(cGUIObjMessage)
#endif

void cGUIObjMessage::FUN_0022626c(bool value) {
    if (value) {
        mTextFlag |= cGUIInstMessage::TEXT_USE_RUBY;
    } else {
        mTextFlag &= ~cGUIInstMessage::TEXT_USE_RUBY;
    }
}

void cGUIObjMessage::FUN_00226284(bool value) {
    if (value) {
        mTextFlag |= cGUIInstMessage::TEXT_AUTO_WRAP;
    } else {
        mTextFlag &= ~cGUIInstMessage::TEXT_AUTO_WRAP;
    }
}

void cGUIObjMessage::FUN_0022629c(const MtSize& size) {
    mFontSize = size;
}

void cGUIObjMessage::FUN_002262ac(u32 no) {
    mFont = no;
}

void cGUIObjMessage::vf4C(Draw* context, cGUITextState* state, rGUIFont* const* font) {
    if (state->mpFont != *font) {
        state->mpFont = *font;
    }
}

void cGUIObjMessage::vf54(Draw* context, cGUITextState* state, const cGUITextNode* node) {
    state->mHeight = node->unk08;
    state->mTop = node->u.mTop;
    if (state->mpFilter) {
        state->mpFilter->vf1C(*context, *state);
    }
}

void cGUIObjMessage::FUN_00226834(bool value) {
    if (value) {
        mTextFlag |= cGUIInstMessage::TEXT_AUTO_SCALE;
    } else {
        mTextFlag &= ~cGUIInstMessage::TEXT_AUTO_SCALE;
    }
}

void cGUIObjMessage::FUN_0022684c(s32 value) {
    mLineSpace = value;
}

void cGUIObjMessage::FUN_00226854(bool value) {
    if (value) {
        mTextFlag |= cGUIInstMessage::TEXT_MONOSPACE;
    } else {
        mTextFlag &= ~cGUIInstMessage::TEXT_MONOSPACE;
    }
}

void cGUIObjMessage::vf50(Draw* context, cGUITextState* state, const cGUITextNode* node) {
    state->unk14 = (node->mFlag & 1) ? mColor.rgba : node->u.mColor;
}

void cGUIObjMessage::FUN_00226884(bool value) {
    if (value) {
        mTextFlag |= cGUIInstMessage::TEXT_ANALYZE_TAG;
    } else {
        mTextFlag &= ~cGUIInstMessage::TEXT_ANALYZE_TAG;
    }
}

void cGUIObjMessage::FUN_0022689c(u32 value) {
    if (value == 0xffffffff) {
        mFontFilter |= 0x7fffffff;
    } else {
        mFontFilter = (mFontFilter & cGUIInstMessage::USE_SYSTEM_FONT_FILTER) | (value & 0xffffff);
    }
}

void cGUIObjMessage::vf44(const char* text, u32 arg) {
    sGUI::getInstance()->FUN_004717f8(&mpText);
    if (text) {
        Unk002f6840 layout(this);
        layout.FUN_002f473c(FUN_00227a24(mFont));
        layout.FUN_002f47d4(static_cast<f32>(mFontSize.w), static_cast<f32>(mFontSize.h));
        mpText = layout.FUN_002f654c(text, arg);
        unkA8 = layout.unk10;
        unkAC = layout.unk14;
    }
}

void cGUIObjMessage::FUN_002271ec(s32 value) {
    mLetterSpace = value;
}

void cGUIObjMessage::FUN_002271f4(u32 value) {
    mLetterHAlign = value;
}

void cGUIObjMessage::FUN_00227210(u32 value) {
    mLetterVAlign = value;
}

void cGUIObjMessage::FUN_0022722c(u32 state) {
    if (mSamplerState != state) {
        mSamplerState = state;
    }
}

bool cGUIObjMessage::FUN_00227254() {
    return mFontFilter >> 31;
}

void cGUIObjMessage::FUN_00227260(bool value) {
    if (value) {
        mFontFilter |= cGUIInstMessage::USE_SYSTEM_FONT_FILTER;
    } else {
        mFontFilter &= ~cGUIInstMessage::USE_SYSTEM_FONT_FILTER;
    }
}

rGUIFont* cGUIObjMessage::FUN_00227a24(u32 no) {
    rGUIFont* font = 0;
    if (!unk78) {
        font = sGUI::mpInstance->FUN_00472344(no);
    } else {
        rGUI::Font* entry = unk78->FUN_006f0334(no);
        if (entry) {
            font = entry->mpFont;
        }
    }
    return font;
}

void cGUIObjMessage::FUN_00227a68(const MtFloat2& size) {
    mSize = size;
}

void cGUIObjMessage::vf48(Draw* context, cGUITextState* state) {
    for (const cGUITextNode* node = mpText; node; node = node->mpNext) {
        switch (node->mType) {
            case 0:
                vf4C(context, state, &node->u.mpFont);
                break;
            case 2:
                vf50(context, state, node);
                break;
            case 3: // the other types draw nothing; the original has them in its table
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            case cGUITextNode::TYPE_POLYGON_A:
            case cGUITextNode::TYPE_POLYGON_B:
                vf58(context, state, node);
                break;
            case 16:
                vf54(context, state, node);
                break;
            case 1:
                state->mSize[0] = node->u.mSize[0];
                state->mSize[1] = node->u.mSize[1];
                break;
        }
    }
}

void cGUIObjMessage::FUN_00227b8c(const MtColor& color) {
    if (color.rgba != mColor.rgba) {
        mColor = color;
        for (cGUITextNode* node = mpText; node; node = node->mpNext) {
            switch (node->mType) {
                case cGUITextNode::TYPE_POLYGON_A:
                case cGUITextNode::TYPE_POLYGON_B:
                    node->mFlag |= 0x10;
                    node->mFlag |= 0x20;
                    break;
            }
        }
    }
}

void cGUIObjMessage::FUN_00227bf0(u32 value) {
    mLayout = value;
}

// NON_MATCHING: the original saves lr alone, which it would do only with cGUIObj2D's constructor in the same file.
#ifdef NON_MATCHING
cGUIObjMessage::cGUIObjMessage()
    : mpText(0), unkA8(0.0f), unkAC(0.0f), mColor(DAT_008b6490), mFontSize(16, 16), mSize(0.0f, 0.0f), mTextFlag(0),
      mFont(0), mLayout(0), mLetterHAlign(0), mLetterVAlign(2), mSamplerState(0), mLineSpace(0), mLetterSpace(0),
      mFontFilter(0x7fffffff) {
}
#endif

cGUIObjMessage::~cGUIObjMessage() {
    sGUI::getInstance()->FUN_004717f8(&mpText);
}

void cGUIObjMessage::vf20(f32 delta) {
    cGUIObject::vf20(delta);
}

bool cGUIObjMessage::FUN_006c3778() const {
    return (mTextFlag & cGUIInstMessage::TEXT_AUTO_WRAP) != 0;
}

MtSize cGUIObjMessage::FUN_006c3784() const {
    return mFontSize;
}

u32 cGUIObjMessage::FUN_006c3794() const {
    return mFont;
}

bool cGUIObjMessage::FUN_006c379c() const {
    return (mTextFlag & cGUIInstMessage::TEXT_AUTO_SCALE) != 0;
}

bool cGUIObjMessage::FUN_006c37ac() const {
    return (mTextFlag & cGUIInstMessage::TEXT_MONOSPACE) != 0;
}

s32 cGUIObjMessage::FUN_006c37bc() const {
    return mLineSpace;
}

bool cGUIObjMessage::FUN_006c37c8() const {
    return (mTextFlag & cGUIInstMessage::TEXT_ANALYZE_TAG) != 0;
}

u32 cGUIObjMessage::FUN_006c37d8() const {
    // All the other bits set stand for no filter; the flag is not part of the value.
    if ((mFontFilter | cGUIInstMessage::USE_SYSTEM_FONT_FILTER) == 0xffffffff) {
        return 0xffffffff;
    }
    return mFontFilter & 0xffffff;
}

s32 cGUIObjMessage::FUN_006c37f0() const {
    return mLetterSpace;
}

u32 cGUIObjMessage::FUN_006c37fc() const {
    return mLetterHAlign;
}

u32 cGUIObjMessage::FUN_006c380c() const {
    return mLetterVAlign;
}

u32 cGUIObjMessage::FUN_006c381c() const {
    return mSamplerState;
}

MtFloat2 cGUIObjMessage::FUN_006c3878() const {
    return mSize;
}

MtColor cGUIObjMessage::FUN_006c4100() const {
    return mColor;
}

u32 cGUIObjMessage::FUN_006c410c() const {
    return mLayout;
}

bool cGUIObjMessage::FUN_006c4118() const {
    return (mTextFlag & cGUIInstMessage::TEXT_USE_RUBY) != 0;
}
