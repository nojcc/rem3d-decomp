#ifndef ENGINE_C_GUI_INST_TEXT_H
#define ENGINE_C_GUI_INST_TEXT_H

#include "engine/cGUIInstMessage.h"

// Probably a text that is typed out over time, a page at a time.
class cGUIInstText : public cGUIInstMessage {
    MT_CLASS(cGUIInstText)

    cGUIInstText() : unkF8(0), unkFC(10.0f), unk100(STATE_END), unk104(0.0f), unk10C(0), unk114(0) {
        mTextFlag |= TEXT_ANALYZE_TAG;
    }
    virtual ~cGUIInstText();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(MtPropertyList* list);
    virtual void vf28(f32 delta);
    virtual void vf50(const char* text, u32 arg);
    virtual void vf54(Draw* context, cGUITextState* state);
    virtual void vf68(f32 speed);          // of the property TypingSpeed
    virtual void vf6C(cGUITextData* data); // probably for a derived class, at a step of type 17
    virtual void vf70(Draw* context, cGUITextState* state, cGUITextData* data); // likewise, to draw one

    // The names are ours.
    enum { FLAG_STAY_CANCEL = 1, FLAG_NEXT_PAGE = 2, FLAG_SKIP = 4 };
    enum State { STATE_END, STATE_TYPING, STATE_WAIT, STATE_STAY, STATE_PAGE, STATE_CLOSE };

    f32 FUN_006bfbac() const;
    void FUN_001eeda4(); // probably the event NextPage
    void FUN_001eedb8(); // probably the event StayCancel
    void FUN_001ee948(); // types the steps that are due

    u32 unkF8;            // the flags
    f32 unkFC;            // the typing speed
    u32 unk100;           // a State
    f32 unk104;           // the time passed
    f32 unk108;           // the time a letter takes
    u32 unk10C;           // the letters typed
    cGUITextNode* unk110; // the first step of the page
    cGUITextNode* unk114; // the step reached
};

#endif
