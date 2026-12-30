#ifndef ENGINE_C_GUI_OBJ_TEXT_H
#define ENGINE_C_GUI_OBJ_TEXT_H

#include "engine/cGUIInstText.h"
#include "engine/cGUIObjMessage.h"

// Probably a text that is typed out over time, a page at a time, as cGUIInstText does. Its flags and states are that
// class's. Where a property's label lacks the m, the member's name adds it; the other names are ours.
class cGUIObjText : public cGUIObjMessage {
    MT_CLASS(cGUIObjText)

    cGUIObjText() : unkDC(0), mTypingSpeed(10.0f), unkE4(cGUIInstText::STATE_END), unkE8(0.0f), unkF0(0), unkF8(0) {
        mTextFlag |= cGUIInstMessage::TEXT_ANALYZE_TAG;
    }
    // The first is declared first: the table of virtual functions goes with it.
    virtual void vf5C(f32 speed); // of the property TypingSpeed
    virtual void vf20(f32 delta);
    virtual void vf10(MtPropertyList* list);
    virtual void vf44(const char* text, u32 arg);
    virtual void vf48(Draw* context, cGUITextState* state);
    virtual void vf60(cGUITextData* data); // probably for a derived class, at a step of type 17
    virtual void vf64(Draw* context, cGUITextState* state, cGUITextData* data); // likewise, to draw one

    f32 FUN_006bd818() const; // TypingSpeed
    void FUN_001c9bb4();      // types the steps that are due

    u32 unkDC; // the flags
    f32 mTypingSpeed;
    u32 unkE4;           // a cGUIInstText::State
    f32 unkE8;           // the time passed
    f32 unkEC;           // the time a letter takes
    u32 unkF0;           // the letters typed
    cGUITextNode* unkF4; // the first step of the page
    cGUITextNode* unkF8; // the step reached
};

#endif
