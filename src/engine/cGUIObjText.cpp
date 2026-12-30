#include "engine/cGUIObjText.h"

#include "engine/cGUIFontFilter.h"

MT_NEW_INSTANCE(cGUIObjText)

void cGUIObjText::FUN_001c9bb4() {
    u32 count = unkF0;
    bool waiting = false;
    while (unkF8) {
        switch (unkF8->mType) {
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
                unkEC = unkF8->u.mInterval;
                break;
            case cGUITextNode::TYPE_POLYGON_A:
            case cGUITextNode::TYPE_POLYGON_B:
            case 6:
                if (!waiting) {
                    if (unkE8 >= unkEC) {
                        unkF0++;
                        unkE8 -= unkEC;
                    }
                    if (unkF0 <= count) {
                        return;
                    }
                    count++;
                }
                break;
            case 9:
                unkE8 = 0.0f;
                unkE4 = cGUIInstText::STATE_WAIT;
                return;
            case 10:
                unkE4 = cGUIInstText::STATE_STAY;
                return;
            case 11:
                unkE4 = cGUIInstText::STATE_PAGE;
                return;
            case 12:
                unkE8 = 0.0f;
                unkE4 = cGUIInstText::STATE_CLOSE;
                return;
            case 14:
                if (unkF8->mFlag & 1) {
                    waiting = false;
                } else {
                    waiting = true;
                }
                break;
            case cGUITextNode::TYPE_DATA:
                vf60(unkF8->unk18);
                break;
        }
        unkF8 = unkF8->mpNext;
    }
    unkE4 = cGUIInstText::STATE_END;
}

void cGUIObjText::vf44(const char* text, u32 arg) {
    sGUI::getInstance()->FUN_004717f8(&mpText);
    if (text) {
        Unk002f6840 layout(this);
        layout.FUN_002f473c(findFont(mFont));
        layout.FUN_002f47d4(static_cast<f32>(mFontSize.w), static_cast<f32>(mFontSize.h));
        layout.FUN_002f4e40(mTypingSpeed);
        mpText = layout.FUN_002f654c(text, arg);
        unkA8 = layout.unk10;
        unkAC = layout.unk14;
        unkF4 = mpText;
        unkF8 = mpText;
        unkE4 = cGUIInstText::STATE_TYPING;
        unkDC = 0;
        unkE8 = 0.0f;
        unkF0 = 0;
    }
}

// The original moves the constant 1 into its register before the addition of the time (2 words).
#ifdef NON_MATCHING
void cGUIObjText::vf20(f32 delta) {
    cGUIObject::vf20(delta);
    if (!mpText) {
        return;
    }
    if (unkDC & cGUIInstText::FLAG_SKIP) {
        bool going = true;
        while (unkF8 && going) {
            if (unkF8->mType == 11) {
                going = false;
                unkE4 = cGUIInstText::STATE_PAGE;
            }
            if (going) {
                unkF8 = unkF8->mpNext;
            }
        }
        unkDC &= ~cGUIInstText::FLAG_SKIP;
        return;
    }
    unkE8 += delta;
    switch (unkE4) {
        case cGUIInstText::STATE_END:
            break;
        case cGUIInstText::STATE_TYPING:
            FUN_001c9bb4();
            break;
        case cGUIInstText::STATE_WAIT: {
            cGUITextNode* step = unkF8;
            if (static_cast<u32>(unkE8) >= step->u.mTime) {
                unkE8 -= static_cast<f32>(step->u.mTime);
                unkE4 = cGUIInstText::STATE_TYPING;
                unkF8 = step->mpNext;
                return;
            }
            break;
        }
        case cGUIInstText::STATE_STAY:
            if (unkDC & cGUIInstText::FLAG_STAY_CANCEL) {
                unkDC &= ~cGUIInstText::FLAG_STAY_CANCEL;
                unkE4 = cGUIInstText::STATE_TYPING;
                unkE8 = 0.0f;
                unkF8 = unkF8->mpNext;
            }
            break;
        case cGUIInstText::STATE_PAGE:
            if (unkDC & cGUIInstText::FLAG_NEXT_PAGE) {
                unkDC &= ~cGUIInstText::FLAG_NEXT_PAGE;
                unkE4 = cGUIInstText::STATE_TYPING;
                unkE8 = 0.0f;
                unkF0 = 0;
                unkF4 = unkF8->mpNext;
                unkF8 = unkF4;
            }
            break;
        case cGUIInstText::STATE_CLOSE:
            if (static_cast<u32>(unkE8) >= unkF8->u.mTime) {
                mFlag &= ~FLAG_VISIBLE;
                unkE4 = cGUIInstText::STATE_END;
            }
            break;
    }
}
#endif

void cGUIObjText::vf48(Draw* context, cGUITextState* state) {
    for (const cGUITextNode* node = unkF4; node != unkF8; node = node->mpNext) {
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
            case cGUITextNode::TYPE_DATA:
                vf64(context, state, node->unk18);
                break;
        }
    }
}

void cGUIObjText::vf5C(f32 speed) {
    mTypingSpeed = speed;
}

void cGUIObjText::vf60(cGUITextData* data) {
}

void cGUIObjText::vf64(Draw* context, cGUITextState* state, cGUITextData* data) {
}

f32 cGUIObjText::FUN_006bd818() const {
    return mTypingSpeed;
}
