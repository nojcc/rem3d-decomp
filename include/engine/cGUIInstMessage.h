#ifndef ENGINE_C_GUI_INST_MESSAGE_H
#define ENGINE_C_GUI_INST_MESSAGE_H

#include "engine/MtFloat2.h"
#include "engine/MtRect.h"
#include "engine/cGUIInstNull.h"
#include "engine/sGUI.h"

class cGUIObjMessage;
class rGUIFont;
struct cGUITextState;

// The names of this file's helper types and of their members are ours.

// One step of a laid out text. The steps make a list. The names of the members, the union's among them, are ours.
struct cGUITextNode {
    // Values of mType.
    static const u32 TYPE_POLYGON_A = 4; // holds a polygon of the system
    static const u32 TYPE_POLYGON_B = 5; // likewise
    static const u32 TYPE_DATA = 17;     // holds what sGUI::vf3C frees

    u32 mType : 8; // 0, 1, 2, 4, 5 and 16 are drawn, 3 and 9 to 17 time a text that is typed out
    u32 mFlag : 8;
    u32 mPolygon : 16; // of TYPE_POLYGON_A and TYPE_POLYGON_B
    u32 unk04;
    f32 unk08; // of type 16, probably the height of a line
    cGUITextNode* mpNext;
    union {
        rGUIFont* mpFont; // of type 0
        u32 mColor;       // of type 2
        u32 mTime;        // of types 9 and 12
        f32 mTop;         // of type 16
        f32 mInterval;    // of type 3
        f32 mSize[2];     // of type 1
    } u;
    cGUITextData* unk18; // of TYPE_DATA; what a subclass of sGUI puts there is not known
    u32 unk1C[2];
};

// Lays a text out; lives on the stack while it does.
class Unk002f6840 {
  public:
    explicit Unk002f6840(const MtObject* instance);
    explicit Unk002f6840(const cGUIObjMessage* object);
    ~Unk002f6840();
    void FUN_002f473c(rGUIFont* font);
    void FUN_002f47d4(f32 width, f32 height);
    void FUN_002f4e40(f32 value);
    cGUITextNode* FUN_002f654c(const char* text, u32 arg);

    char unk00[0x10];
    f32 unk10;
    f32 unk14;
    char unk18[0x54];
};

// Probably a GUI instance that shows a text. Where a property's label lacks the m, the member's name adds it; the names
// that no property gives are ours.
class cGUIInstMessage : public cGUIInstNull {
    MT_CLASS(cGUIInstMessage)

    cGUIInstMessage();
    virtual ~cGUIInstMessage();
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(f32 delta);
    virtual void vf30(Draw* context);
    virtual void vf3C() const;
    virtual void vf50(const char* text, u32 arg); // lays the text out
    virtual void vf54(Draw* context, cGUITextState* state);
    virtual void vf58(Draw* context, cGUITextState* state, rGUIFont* const* font);
    virtual void vf5C(Draw* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf60(Draw* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf64(Draw* context, cGUITextState* state, const cGUITextNode* node);

    // Behind the properties, from Billboard to FontSize and the pair after it.
    u32 FUN_006c6e24() const;
    void FUN_0024b9ec(u32 value);
    MtColor FUN_006c7f1c() const;
    void FUN_0024d3ac(const MtColor& color);
    u32 FUN_006c6dfc() const;
    void FUN_0024b44c(u32 no);
    bool FUN_0024c598(); // not const, by the link order
    void FUN_0024c5a4(bool value);
    u32 FUN_006c6e50() const;
    void FUN_0024ba70(u32 value);
    u32 FUN_006c6e94() const;
    void FUN_0024c570(u32 state);
    bool FUN_006c6de0() const;
    void FUN_0024b424(bool value);
    bool FUN_006c6e04() const;
    void FUN_0024b9d4(bool value);
    bool FUN_006c6e14() const;
    void FUN_0024ba28(bool value);
    bool FUN_006c6e40() const;
    void FUN_0024ba58(bool value);
    bool FUN_006c7f34() const;
    void FUN_0024b40c(bool value);
    s32 FUN_006c6e34() const;
    void FUN_0024ba20(s32 value);
    s32 FUN_006c6e68() const;
    void FUN_0024c530(s32 value);
    u32 FUN_006c7f28() const;
    void FUN_0024d410(u32 value);
    u32 FUN_006c6e74() const;
    void FUN_0024c538(u32 value);
    u32 FUN_006c6e84() const;
    void FUN_0024c554(u32 value);
    MtSize FUN_006c6dec() const;
    void FUN_0024b43c(const MtSize& size);
    MtFloat2 FUN_006c6ef0() const;
    void FUN_0024d288(const MtFloat2& point);

    rGUIFont* FUN_0024d254(u32 no);               // the font of a number
    void FUN_0024b400(const char* text, u32 arg); // calls vf50

    enum { TEXT_AUTO_WRAP = 1, TEXT_ANALYZE_TAG = 2, TEXT_AUTO_SCALE = 4, TEXT_MONOSPACE = 8, TEXT_USE_RUBY = 0x10 };

    static const u32 USE_SYSTEM_FONT_FILTER = 0x80000000; // in mFontFilter; the name is ours

    cGUITextNode* mpText;
    f32 unkC4;
    f32 unkC8;
    u32 unkCC;
    u32 mTextFlag;
    u32 mFontNo;
    u32 mLayout : 8;
    u32 mLetterHAlign : 2;
    u32 mLetterVAlign : 2;
    u32 mBillboard : 4;
    u32 mSamplerState : 4;
    u32 unkD8_20 : 12;
    s32 mLineSpace : 16;
    s32 mLetterSpace : 16;
    u32 mFontFilter; // the filter in the low bits, and the flag below
    MtColor mColor;
    MtSize mFontSize;
    MtFloat2 unkF0;
};

#endif
