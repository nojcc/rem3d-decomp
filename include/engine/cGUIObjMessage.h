#ifndef ENGINE_C_GUI_OBJ_MESSAGE_H
#define ENGINE_C_GUI_OBJ_MESSAGE_H

#include "engine/MtColor.h"
#include "engine/MtFloat2.h"
#include "engine/MtRect.h"
#include "engine/cGUIInstMessage.h"
#include "engine/cGUIObj2D.h"
#include "engine/rGUI.h"
#include "engine/sGUI.h"

struct cGUITextState;

// Probably an element that shows a text, as cGUIInstMessage does. Where a property's label lacks the m, the member's
// name adds it; the names that no property gives are ours.
class cGUIObjMessage : public cGUIObj2D {
    MT_CLASS(cGUIObjMessage)

    cGUIObjMessage();
    // The destructor of cGUIObjText holds its body.
    virtual ~cGUIObjMessage() {
        sGUI::getInstance()->FUN_004717f8(&mpText);
    }
    virtual void vf20(f32 delta); // declared first: the table of virtual functions goes with it
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(Draw* context);
    virtual bool vf34(s32 x, s32 y) const;
    virtual void vf44(const char* text, u32 arg); // lays the text out
    virtual void vf48(Draw* context, cGUITextState* state);
    virtual void vf4C(Draw* context, cGUITextState* state, rGUIFont* const* font);
    virtual void vf50(Draw* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf54(Draw* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf58(Draw* context, cGUITextState* state, const cGUITextNode* node);

    rGUIFont* FUN_00227a24(u32 no); // the font of a number
    // The body of the above, which cGUIObjText holds too: the font of the layout, or of the system without one. The
    // name is ours.
    rGUIFont* findFont(u32 no) {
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

    // Behind the properties, from Color to Size.
    MtColor FUN_006c4100() const; // Color
    void FUN_00227b8c(const MtColor& color);
    u32 FUN_006c3794() const; // Font
    void FUN_002262ac(u32 no);
    bool FUN_00227254(); // UseSystemFontFilter; not const, by the link order
    void FUN_00227260(bool value);
    u32 FUN_006c37d8() const; // FontFilter
    void FUN_0022689c(u32 value);
    u32 FUN_006c381c() const; // SamplerState
    void FUN_0022722c(u32 state);
    bool FUN_006c3778() const; // AutoWrap
    void FUN_00226284(bool value);
    bool FUN_006c379c() const; // AutoScale
    void FUN_00226834(bool value);
    bool FUN_006c37ac() const; // Monospace
    void FUN_00226854(bool value);
    bool FUN_006c37c8() const; // AnalyzeTag
    void FUN_00226884(bool value);
    bool FUN_006c4118() const; // UseRuby
    void FUN_0022626c(bool value);
    s32 FUN_006c37bc() const; // LineSpace
    void FUN_0022684c(s32 value);
    s32 FUN_006c37f0() const; // LetterSpace
    void FUN_002271ec(s32 value);
    u32 FUN_006c410c() const; // Layout
    void FUN_00227bf0(u32 value);
    u32 FUN_006c37fc() const; // LetterHAlign
    void FUN_002271f4(u32 value);
    u32 FUN_006c380c() const; // LetterVAlign
    void FUN_00227210(u32 value);
    MtSize FUN_006c3784() const; // FontSize
    void FUN_0022629c(const MtSize& size);
    MtFloat2 FUN_006c3878() const; // Size
    void FUN_00227a68(const MtFloat2& size);

    cGUITextNode* mpText;
    f32 unkA8; // the two come from the layout, as cGUIInstMessage's unkC4 and unkC8 do
    f32 unkAC;
    u32 unkB0;
    MtColor mColor;
    MtSize mFontSize;
    MtFloat2 mSize;
    u32 mTextFlag; // of cGUIInstMessage's TEXT_ bits
    u32 mFont;
    u32 mLayout : 8;
    u32 mLetterHAlign : 2;
    u32 mLetterVAlign : 2;
    u32 mSamplerState : 4;
    u32 unkD0_16 : 16;
    s32 mLineSpace : 16;
    s32 mLetterSpace : 16;
    u32 mFontFilter; // as cGUIInstMessage's
};

#endif
