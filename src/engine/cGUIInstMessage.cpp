#include "engine/cGUIInstMessage.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk0046b3d0.h"

MtObject* cGUIInstMessage::Dti::newInstance() const {
    return new cGUIInstMessage;
}

cGUIInstMessage::cGUIInstMessage()
    : mpText(0), unkC4(0.0f), unkC8(0.0f), mTextFlag(0), mFontNo(0), mLayout(0), mLetterHAlign(0), mLetterVAlign(2),
      mBillboard(0), mSamplerState(0), mLineSpace(0), mLetterSpace(0), mFontFilter(0x7fffffff), mColor(DAT_008b6490),
      mFontSize(16, 16), unkF0(0.0f, 0.0f) {
}

// The original calls cGUIInstance's destructor here: it sees cGUIInstNull's as inline, which would cost cGUIInstNull
// its table while its vf10 does not match.
#ifdef NON_MATCHING
cGUIInstMessage::~cGUIInstMessage() {
    Unk008be7b8::getInstance()->FUN_004717f8(&mpText);
}
#endif

// The words differ only in offsets into the table of member pointers that the file's property lists share.
#ifdef NON_MATCHING
void cGUIInstMessage::vf10(MtPropertyList* list) {
    cGUIInstNull::vf10(list);
    MtProperty* prop = list->FUN_006c34a8("SclX");
    if (prop) {
        prop->mAttr |= MtProperty::ATTR_READ_ONLY;
    }
    prop = list->FUN_006c34a8("SclY");
    if (prop) {
        prop->mAttr |= MtProperty::ATTR_READ_ONLY;
    }
    prop = list->FUN_006c34a8("ScaleLock");
    if (prop) {
        prop->mAttr |= MtProperty::ATTR_READ_ONLY;
    }
    list->FUN_002234b8(MtProperty(this, "Message Property", MtProperty::TYPE_PAGE_BEGIN, 6));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, 6));
    list->FUN_002234b8(MtProperty(this, "Billboard", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6e24,
                                  &cGUIInstMessage::FUN_0024b9ec));
    list->FUN_002234b8(MtProperty(this, "Color", MtProperty::TYPE_COLOR, &cGUIInstMessage::FUN_006c7f1c,
                                  &cGUIInstMessage::FUN_0024d3ac));
    list->FUN_002234b8(
        MtProperty(this, "Font", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6dfc, &cGUIInstMessage::FUN_0024b44c));
    list->FUN_002234b8(MtProperty(this, "UseSystemFontFilter", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_0024c598,
                                  &cGUIInstMessage::FUN_0024c5a4));
    list->FUN_002234b8(MtProperty(this, "FontFilter", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6e50,
                                  &cGUIInstMessage::FUN_0024ba70));
    list->FUN_002234b8(MtProperty(this, "SamplerState", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6e94,
                                  &cGUIInstMessage::FUN_0024c570));
    list->FUN_002234b8(MtProperty(this, "AutoWrap", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_006c6de0,
                                  &cGUIInstMessage::FUN_0024b424));
    list->FUN_002234b8(MtProperty(this, "AutoScale", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_006c6e04,
                                  &cGUIInstMessage::FUN_0024b9d4));
    list->FUN_002234b8(MtProperty(this, "Monospace", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_006c6e14,
                                  &cGUIInstMessage::FUN_0024ba28));
    list->FUN_002234b8(MtProperty(this, "AnalyzeTag", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_006c6e40,
                                  &cGUIInstMessage::FUN_0024ba58));
    list->FUN_002234b8(MtProperty(this, "UseRuby", MtProperty::TYPE_BOOL, &cGUIInstMessage::FUN_006c7f34,
                                  &cGUIInstMessage::FUN_0024b40c));
    list->FUN_002234b8(MtProperty(this, "LineSpace", MtProperty::TYPE_S32, &cGUIInstMessage::FUN_006c6e34,
                                  &cGUIInstMessage::FUN_0024ba20));
    list->FUN_002234b8(MtProperty(this, "LetterSpace", MtProperty::TYPE_S32, &cGUIInstMessage::FUN_006c6e68,
                                  &cGUIInstMessage::FUN_0024c530));
    list->FUN_002234b8(MtProperty(this, "Layout", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c7f28,
                                  &cGUIInstMessage::FUN_0024d410));
    list->FUN_002234b8(MtProperty(this, "LetterHAlign", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6e74,
                                  &cGUIInstMessage::FUN_0024c538));
    list->FUN_002234b8(MtProperty(this, "LetterVAlign", MtProperty::TYPE_U32, &cGUIInstMessage::FUN_006c6e84,
                                  &cGUIInstMessage::FUN_0024c554));
    list->FUN_002234b8(MtProperty(this, "FontSize", MtProperty::TYPE_SIZE, &cGUIInstMessage::FUN_006c6dec,
                                  &cGUIInstMessage::FUN_0024b43c));
    list->FUN_002234b8(MtProperty(this, "Size", static_cast<MtProperty::Type>(0x22), &cGUIInstMessage::FUN_006c6ef0,
                                  &cGUIInstMessage::FUN_0024d288));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 2));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END, 2));
}
#endif

void cGUIInstMessage::vf28(f32 delta) {
    cGUIInstNull::vf28(delta);
}

void cGUIInstMessage::vf50(const char* text, u32 arg) {
    Unk008be7b8::getInstance()->FUN_004717f8(&mpText);
    if (text) {
        Unk002f6840 layout(this);
        MtSize size = mFontSize;
        layout.FUN_002f473c(FUN_0024d254(mFontNo));
        layout.FUN_002f47d4(static_cast<f32>(size.w), static_cast<f32>(size.h));
        mpText = layout.FUN_002f654c(text, arg);
        unkC4 = layout.unk10;
        unkC8 = layout.unk14;
    }
}

void cGUIInstMessage::vf54(Unk0046b3d0* context, cGUITextState* state) {
    for (const cGUITextNode* node = mpText; node; node = node->mpNext) {
        switch (node->mType) {
            case 0:
                vf58(context, state, &node->u.mColor);
                break;
            case 2:
                vf5C(context, state, node);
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
            case 4:
            case 5:
                vf64(context, state, node);
                break;
            case 16:
                vf60(context, state, node);
                break;
            case 1:
                state->mOffset[0] = node->u.mOffset[0];
                state->mOffset[1] = node->u.mOffset[1];
                break;
        }
    }
}

void cGUIInstMessage::vf58(Unk0046b3d0* context, cGUITextState* state, const u32* color) {
    if (state->mColor != *color) {
        state->mColor = *color;
    }
}

void cGUIInstMessage::vf5C(Unk0046b3d0* context, cGUITextState* state, const cGUITextNode* node) {
    state->unk14 = (node->mFlag & 1) ? mColor.rgba : node->u.mColor;
}

void cGUIInstMessage::vf60(Unk0046b3d0* context, cGUITextState* state, const cGUITextNode* node) {
    state->unk10 = node->unk08;
    state->unk0C = node->u.mWidth;
    if (state->unk04) {
        state->unk04->vf1C(context, state);
    }
}

void* cGUIInstMessage::FUN_0024d254(u32 no) {
    if (!unk4C) {
        return DAT_008be7b8->FUN_00472344(no);
    }
    Unk006f0334::Font* font = unk4C->FUN_006f0334(no);
    return font ? font->mpFont : 0;
}

void cGUIInstMessage::FUN_0024b40c(bool value) {
    if (value) {
        mTextFlag |= TEXT_USE_RUBY;
    } else {
        mTextFlag &= ~TEXT_USE_RUBY;
    }
}

void cGUIInstMessage::FUN_0024b424(bool value) {
    if (value) {
        mTextFlag |= TEXT_AUTO_WRAP;
    } else {
        mTextFlag &= ~TEXT_AUTO_WRAP;
    }
}

void cGUIInstMessage::FUN_0024b9d4(bool value) {
    if (value) {
        mTextFlag |= TEXT_AUTO_SCALE;
    } else {
        mTextFlag &= ~TEXT_AUTO_SCALE;
    }
}

void cGUIInstMessage::FUN_0024ba28(bool value) {
    if (value) {
        mTextFlag |= TEXT_MONOSPACE;
    } else {
        mTextFlag &= ~TEXT_MONOSPACE;
    }
}

void cGUIInstMessage::FUN_0024ba58(bool value) {
    if (value) {
        mTextFlag |= TEXT_ANALYZE_TAG;
    } else {
        mTextFlag &= ~TEXT_ANALYZE_TAG;
    }
}

bool cGUIInstMessage::FUN_006c6de0() const {
    return (mTextFlag & TEXT_AUTO_WRAP) != 0;
}

bool cGUIInstMessage::FUN_006c6e04() const {
    return (mTextFlag & TEXT_AUTO_SCALE) != 0;
}

bool cGUIInstMessage::FUN_006c6e14() const {
    return (mTextFlag & TEXT_MONOSPACE) != 0;
}

bool cGUIInstMessage::FUN_006c6e40() const {
    return (mTextFlag & TEXT_ANALYZE_TAG) != 0;
}

bool cGUIInstMessage::FUN_006c7f34() const {
    return (mTextFlag & TEXT_USE_RUBY) != 0;
}

void cGUIInstMessage::FUN_0024b43c(const MtSize& size) {
    mFontSize = size;
}

void cGUIInstMessage::FUN_0024b44c(u32 no) {
    mFontNo = no;
}

void cGUIInstMessage::FUN_0024b9ec(u32 value) {
    if (mBillboard != value) {
        mBillboard = value;
        mFlag |= FLAG_DIRTY;
    }
}

void cGUIInstMessage::FUN_0024ba20(s32 value) {
    mLineSpace = value;
}

void cGUIInstMessage::FUN_0024ba70(u32 value) {
    if (value == 0xffffffff) {
        mFontFilter |= 0x7fffffff;
    } else {
        mFontFilter = (mFontFilter & USE_SYSTEM_FONT_FILTER) | (value & 0xffffff);
    }
}

void cGUIInstMessage::FUN_0024c530(s32 value) {
    mLetterSpace = value;
}

void cGUIInstMessage::FUN_0024c538(u32 value) {
    mLetterHAlign = value;
}

void cGUIInstMessage::FUN_0024c554(u32 value) {
    mLetterVAlign = value;
}

void cGUIInstMessage::FUN_0024c570(u32 state) {
    if (mSamplerState != state) {
        mSamplerState = state;
    }
}

bool cGUIInstMessage::FUN_0024c598() {
    return mFontFilter >> 31;
}

void cGUIInstMessage::FUN_0024c5a4(bool value) {
    if (value) {
        mFontFilter |= USE_SYSTEM_FONT_FILTER;
    } else {
        mFontFilter &= ~USE_SYSTEM_FONT_FILTER;
    }
}

void cGUIInstMessage::FUN_0024d288(const cGUIMessagePoint& point) {
    unkF0 = point;
}

// Close: the operands of the first comparison are the other way round.
#ifdef NON_MATCHING
void cGUIInstMessage::FUN_0024d3ac(const MtColor& color) {
    u32 rgba = color.rgba;
    if (mColor.rgba != rgba) {
        mColor.rgba = rgba;
        for (cGUITextNode* node = mpText; node; node = node->mpNext) {
            switch (node->mType) {
                case 4:
                case 5:
                    node->mFlag |= 0x10;
                    node->mFlag |= 0x20;
                    break;
            }
        }
    }
}
#endif

void cGUIInstMessage::FUN_0024d410(u32 value) {
    mLayout = value;
}

MtSize cGUIInstMessage::FUN_006c6dec() const {
    return mFontSize;
}

u32 cGUIInstMessage::FUN_006c6dfc() const {
    return mFontNo;
}

u32 cGUIInstMessage::FUN_006c6e24() const {
    return mBillboard;
}

s32 cGUIInstMessage::FUN_006c6e34() const {
    return mLineSpace;
}

u32 cGUIInstMessage::FUN_006c6e50() const {
    // All the other bits set stand for no filter; the flag is not part of the value.
    if ((mFontFilter | USE_SYSTEM_FONT_FILTER) == 0xffffffff) {
        return 0xffffffff;
    }
    return mFontFilter & 0xffffff;
}

s32 cGUIInstMessage::FUN_006c6e68() const {
    return mLetterSpace;
}

u32 cGUIInstMessage::FUN_006c6e74() const {
    return mLetterHAlign;
}

u32 cGUIInstMessage::FUN_006c6e84() const {
    return mLetterVAlign;
}

u32 cGUIInstMessage::FUN_006c6e94() const {
    return mSamplerState;
}

cGUIMessagePoint cGUIInstMessage::FUN_006c6ef0() const {
    return unkF0;
}

MtColor cGUIInstMessage::FUN_006c7f1c() const {
    return mColor;
}

u32 cGUIInstMessage::FUN_006c7f28() const {
    return mLayout;
}
