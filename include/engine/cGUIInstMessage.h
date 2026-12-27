#ifndef ENGINE_C_GUI_INST_MESSAGE_H
#define ENGINE_C_GUI_INST_MESSAGE_H

#include "engine/MtRect.h"
#include "engine/cGUIInstNull.h"

// The names of this file's helper types and of their members are ours.

// One step of a laid out text. The steps make a list.
struct cGUITextNode {
    u32 mType : 8; // 0, 1, 2, 4, 5 and 16 are drawn, 3 and 9 to 17 time a text that is typed out
    u32 mFlag : 8;
    u32 : 16;
    u32 unk04;
    f32 unk08;
    cGUITextNode* mpNext;
    union {
        u32 mColor;     // of type 0
        u32 mTime;      // of types 9 and 12
        f32 mWidth;     // of type 16
        f32 mInterval;  // of type 3
        f32 mOffset[2]; // of type 1
    } u;
    u32 unk18; // of type 17
};

// What drawing a text carries from one step to the next.
struct cGUITextState {
    struct Target {
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C(Unk0046b3d0* context, void* state); // probably what the step changes
    };

    u32 mColor;
    Target* unk04;
    u32 unk08;
    f32 unk0C;
    f32 unk10;
    u32 unk14;
    f32 mOffset[2];
};

// Lays a text out; lives on the stack while it does.
class Unk002f6840 {
  public:
    explicit Unk002f6840(const MtObject* instance);
    ~Unk002f6840();
    void FUN_002f473c(void* font);
    void FUN_002f47d4(f32 width, f32 height);
    void FUN_002f4e40(f32 value);
    cGUITextNode* FUN_002f654c(const char* text, u32 arg);

    char unk00[0x10];
    f32 unk10;
    f32 unk14;
    char unk18[0x54];
};

// Holds the default fonts and takes back laid out texts. Probably the GUI's system.
class Unk008be7b8 {
  public:
    void FUN_004717f8(cGUITextNode** text); // frees the steps
    void* FUN_00472344(u32 no);             // one of eight default fonts
    static Unk008be7b8* getInstance();
};

extern Unk008be7b8* DAT_008be7b8;
inline Unk008be7b8* Unk008be7b8::getInstance() {
    return DAT_008be7b8;
}

// What the instance's unk4C points at.
class Unk006f0334 {
  public:
    struct Font {
        u32 unk00;
        void* mpFont;
    };

    Font* FUN_006f0334(u32 no);
};

struct cGUIMessagePoint {
    f32 x, y;

    cGUIMessagePoint(f32 x, f32 y) : x(x), y(y) {
    }
};

// Probably a GUI instance that shows a text.
class cGUIInstMessage : public cGUIInstNull {
    MT_CLASS(cGUIInstMessage)

    cGUIInstMessage();
    virtual ~cGUIInstMessage();
    virtual void vf10(MtPropertyList* list);
    virtual void vf28(f32 delta);
    virtual void vf30(Unk0046b3d0* context);
    virtual void vf3C() const;
    virtual void vf50(const char* text, u32 arg); // lays the text out
    virtual void vf54(Unk0046b3d0* context, cGUITextState* state);
    virtual void vf58(Unk0046b3d0* context, cGUITextState* state, const u32* color);
    virtual void vf5C(Unk0046b3d0* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf60(Unk0046b3d0* context, cGUITextState* state, const cGUITextNode* node);
    virtual void vf64(Unk0046b3d0* context, cGUITextState* state, const cGUITextNode* node);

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
    cGUIMessagePoint FUN_006c6ef0() const;
    void FUN_0024d288(const cGUIMessagePoint& point);

    void* FUN_0024d254(u32 no); // the font of a number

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
    cGUIMessagePoint unkF0;
};

#endif
