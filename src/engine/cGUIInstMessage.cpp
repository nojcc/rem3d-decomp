#include "engine/MtPropertyList.h"
#include "engine/cGUIInstText.h"
#include "engine/cGUIFontFilter.h"
#include "engine/rGUI.h"
#include "engine/Draw.h"

cGUIInstMessage::MyDTI cGUIInstMessage::DTI("cGUIInstMessage", dtiOf<cGUIInstNull>(), sizeof(cGUIInstMessage));
cGUIInstText::MyDTI cGUIInstText::DTI("cGUIInstText", dtiOf<cGUIInstMessage>(), sizeof(cGUIInstText));

MtObject* cGUIInstMessage::MyDTI::newInstance() const {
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
    sGUI::getInstance()->FUN_004717f8(&mpText);
}
#endif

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
    list->FUN_002234b8(
        MtProperty(this, "Message Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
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
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END, MtProperty::ATTR_GROUP));
}

void cGUIInstMessage::vf28(f32 delta) {
    cGUIInstNull::vf28(delta);
}

void cGUIInstMessage::vf50(const char* text, u32 arg) {
    sGUI::getInstance()->FUN_004717f8(&mpText);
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

void cGUIInstMessage::vf54(Draw* context, cGUITextState* state) {
    for (const cGUITextNode* node = mpText; node; node = node->mpNext) {
        switch (node->mType) {
            case 0:
                vf58(context, state, &node->u.mpFont);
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
            case cGUITextNode::TYPE_POLYGON_A:
            case cGUITextNode::TYPE_POLYGON_B:
                vf64(context, state, node);
                break;
            case 16:
                vf60(context, state, node);
                break;
            case 1:
                state->mSize[0] = node->u.mSize[0];
                state->mSize[1] = node->u.mSize[1];
                break;
        }
    }
}

void cGUIInstMessage::vf58(Draw* context, cGUITextState* state, rGUIFont* const* font) {
    if (state->mpFont != *font) {
        state->mpFont = *font;
    }
}

void cGUIInstMessage::vf5C(Draw* context, cGUITextState* state, const cGUITextNode* node) {
    state->unk14 = (node->mFlag & 1) ? mColor.rgba : node->u.mColor;
}

void cGUIInstMessage::vf60(Draw* context, cGUITextState* state, const cGUITextNode* node) {
    state->mHeight = node->unk08;
    state->mTop = node->u.mTop;
    if (state->mpFilter) {
        state->mpFilter->vf1C(*context, *state);
    }
}

rGUIFont* cGUIInstMessage::FUN_0024d254(u32 no) {
    if (!unk4C) {
        return sGUI::mpInstance->FUN_00472344(no);
    }
    rGUI::Font* font = unk4C->FUN_006f0334(no);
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

void cGUIInstMessage::FUN_0024d288(const MtFloat2& point) {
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
                case cGUITextNode::TYPE_POLYGON_A:
                case cGUITextNode::TYPE_POLYGON_B:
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

MtFloat2 cGUIInstMessage::FUN_006c6ef0() const {
    return unkF0;
}

MtColor cGUIInstMessage::FUN_006c7f1c() const {
    return mColor;
}

u32 cGUIInstMessage::FUN_006c7f28() const {
    return mLayout;
}

MtObject* cGUIInstText::MyDTI::newInstance() const {
    return new cGUIInstText;
}

// The same words, but it calls cGUIInstNull's destructor by name; see cGUIInstMessage's above.
#ifdef NON_MATCHING
cGUIInstText::~cGUIInstText() {
}
#endif

// The same words, but the list of events below adds entries to the table of member pointers before these, and it does
// not match.
#ifdef NON_MATCHING
void cGUIInstText::vf10(MtPropertyList* list) {
    cGUIInstMessage::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "Text Property", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "TypingSpeed", MtProperty::TYPE_F32, &cGUIInstText::FUN_006bfbac,
                                  &cGUIInstText::vf68, MtProperty::ATTR_ACCESSOR));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END, MtProperty::ATTR_GROUP));
}
#endif

// Close: two constants are loaded in the other order.
#ifdef NON_MATCHING
void cGUIInstText::vf1C(MtPropertyList* list) {
    cGUIInstMessage::vf1C(list);
    list->FUN_002234b8(MtProperty(this, "StayCancel", static_cast<MtProperty::Func>(&cGUIInstText::FUN_001eedb8),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "NextPage", static_cast<MtProperty::Func>(&cGUIInstText::FUN_001eeda4),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}
#endif

f32 cGUIInstText::FUN_006bfbac() const {
    return unkFC;
}

void cGUIInstText::vf68(f32 speed) {
    unkFC = speed;
}

void cGUIInstText::FUN_001eeda4() {
    unkF8 |= FLAG_NEXT_PAGE;
}

void cGUIInstText::FUN_001eedb8() {
    unkF8 |= FLAG_STAY_CANCEL;
}

void cGUIInstText::vf6C(cGUITextData* data) {
}

void cGUIInstText::vf70(Draw* context, cGUITextState* state, cGUITextData* data) {
}

void cGUIInstText::FUN_001ee948() {
    u32 count = unk10C;
    bool waiting = false;
    while (unk114) {
        switch (unk114->mType) {
            case 0: // these do nothing here; the original has them in its table
            case 1:
            case 2:
            case 7:
            case 8:
            case 13:
            case 15:
            case 16:
                break;
            case 3:
                unk108 = unk114->u.mInterval;
                break;
            case cGUITextNode::TYPE_POLYGON_A:
            case cGUITextNode::TYPE_POLYGON_B:
            case 6:
                if (!waiting) {
                    if (unk104 >= unk108) {
                        unk10C++;
                        unk104 -= unk108;
                    }
                    if (unk10C <= count) {
                        return;
                    }
                    count++;
                }
                break;
            case 9:
                unk104 = 0.0f;
                unk100 = STATE_WAIT;
                return;
            case 10:
                unk100 = STATE_STAY;
                return;
            case 11:
                unk100 = STATE_PAGE;
                return;
            case 12:
                unk104 = 0.0f;
                unk100 = STATE_CLOSE;
                return;
            case 14:
                if (unk114->mFlag & 1) {
                    waiting = false;
                } else {
                    waiting = true;
                }
                break;
            case cGUITextNode::TYPE_DATA:
                vf6C(unk114->unk18);
                break;
        }
        unk114 = unk114->mpNext;
    }
    unk100 = STATE_END;
}

void cGUIInstText::vf50(const char* text, u32 arg) {
    sGUI::getInstance()->FUN_004717f8(&mpText);
    if (text) {
        Unk002f6840 layout(this);
        MtSize size = mFontSize;
        layout.FUN_002f473c(FUN_0024d254(mFontNo));
        layout.FUN_002f47d4(static_cast<f32>(size.w), static_cast<f32>(size.h));
        layout.FUN_002f4e40(unkFC);
        mpText = layout.FUN_002f654c(text, arg);
        unkC4 = layout.unk10;
        unkC8 = layout.unk14;
        unk110 = mpText;
        unk114 = mpText;
        unk100 = STATE_TYPING;
        unkF8 = 0;
        unk104 = 0.0f;
        unk10C = 0;
    }
}

// Close: the original moves the constant 1 into its register before the addition of the time.
#ifdef NON_MATCHING
void cGUIInstText::vf28(f32 delta) {
    cGUIInstMessage::vf28(delta);
    if (!mpText) {
        return;
    }
    if (unkF8 & FLAG_SKIP) {
        bool going = true;
        while (unk114 && going) {
            if (unk114->mType == 11) {
                going = false;
                unk100 = STATE_PAGE;
            }
            if (going) {
                unk114 = unk114->mpNext;
            }
        }
        unkF8 &= ~FLAG_SKIP;
        return;
    }
    unk104 += delta;
    switch (unk100) {
        case STATE_END:
            break;
        case STATE_TYPING:
            FUN_001ee948();
            break;
        case STATE_WAIT:
            if (static_cast<u32>(unk104) >= unk114->u.mTime) {
                u32 time = unk114->u.mTime;
                unk104 -= static_cast<f32>(time);
                unk100 = STATE_TYPING;
                unk114 = unk114->mpNext;
                return;
            }
            break;
        case STATE_STAY:
            if (unkF8 & FLAG_STAY_CANCEL) {
                unkF8 &= ~FLAG_STAY_CANCEL;
                unk100 = STATE_TYPING;
                unk104 = 0.0f;
                unk114 = unk114->mpNext;
            }
            break;
        case STATE_PAGE:
            if (unkF8 & FLAG_NEXT_PAGE) {
                unkF8 &= ~FLAG_NEXT_PAGE;
                unk100 = STATE_TYPING;
                unk104 = 0.0f;
                unk10C = 0;
                unk110 = unk114->mpNext;
                unk114 = unk110;
            }
            break;
        case STATE_CLOSE:
            if (static_cast<u32>(unk104) >= unk114->u.mTime) {
                mFlag &= ~1;
                unk100 = STATE_END;
            }
            break;
    }
}
#endif

void cGUIInstText::vf54(Draw* context, cGUITextState* state) {
    for (const cGUITextNode* node = unk110; node != unk114; node = node->mpNext) {
        switch (node->mType) {
            case 0:
                vf58(context, state, &node->u.mpFont);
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
            case cGUITextNode::TYPE_POLYGON_A:
            case cGUITextNode::TYPE_POLYGON_B:
                vf64(context, state, node);
                break;
            case 16:
                vf60(context, state, node);
                break;
            case 1:
                state->mSize[0] = node->u.mSize[0];
                state->mSize[1] = node->u.mSize[1];
                break;
            case cGUITextNode::TYPE_DATA:
                vf70(context, state, node->unk18);
                break;
        }
    }
}
