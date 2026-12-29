#ifndef ENGINE_S_GUI_H
#define ENGINE_S_GUI_H

#include "engine/MtRect.h"
#include "engine/MtSingleton.h"
#include "engine/cSystem.h"
#include "engine/rGUI.h"
#include "engine/rGUIFont.h"
#include "engine/rGUIIconInfo.h"

struct cGUITextData;
struct cGUITextNode;
struct MtMatrix;

// Turns a layout over for a screen that is drawn the other way up: a quarter turn about z, which sGUI makes.
extern MtMatrix DAT_00917548;

void FUN_00125cd0(char* text); // probably makes it lower case

namespace nDraw {
class VertexBuffer;
}

// The system of the GUIs: the fonts, the icons looked up by name, and the text steps and polygons of the GUI's
// instances. The game creates the derived sBioGUI. The names of its members are those of its properties, or ours.
class sGUI : public cSystem {
    MT_CLASS(sGUI)
    MT_PLAIN_SINGLETON(sGUI)

    static const u32 FONT_NUM = 8; // the name is ours

    sGUI(u32 textNodeNum = 2048, u32 polygonNum = 1024);
    virtual ~sGUI();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf28() {
    } // removed from the vtable in the image
    virtual void vf2C(); // probably starts a frame: takes the next vertex buffer and locks it
    virtual void vf30() {
    } // removed from the vtable in the image
    virtual void vf34(); // probably unlocks the vertex buffer
    virtual void vf38() {
    } // removed from the vtable in the image
    virtual void vf3C(cGUITextData* data); // frees what a text step of type 17 holds
    virtual void vf40();                   // empty here; sBioGUI's override takes arguments of unknown types
    virtual s32 vf44(const char* name);    // looks name up in the loaded icons
    virtual s32 vf48(const char* name, const rGUIIconInfo::Entry* list); // the value of name in list, else -1
    virtual void vf4C() {
    } // removed from the vtable in the image
    virtual void vf50(void* p); // frees p

    // Frees p and clears it, if it is set; the name is ours.
    template <class T> void release(T*& p) {
        if (p) {
            vf50(p);
            p = 0;
        }
    }

    void FUN_004716b4(cResource* font);     // the setter of "IconFont"
    void FUN_004716f0(rGUIIconInfo* info);  // loads the icons of info
    void FUN_00471770(rGUIFont* font);      // the setter of "RubyFont"
    u32 FUN_004717ac();                     // takes a free polygon, else 0xffff
    void FUN_004717f8(cGUITextNode** text); // frees the steps
    void FUN_004718bc(cGUITextNode* node);  // frees one step
    void freeNode(cGUITextNode* node);      // what both frees do; the name is ours
    void FUN_00471960(u32 num);
    void FUN_00471964(u32 value);
    void FUN_0047196c(f32 ratio);
    void FUN_00471974(u32 value);
    cGUIFontFilter* FUN_0047197c(u32 id); // a filter of the system's layout
    void FUN_00471990(s32 language);
    void FUN_004720e4(u32 num);
    void FUN_004720ec(s32 space);
    cGUITextNode* FUN_004720f4(u32 num); // a list of num cleared steps, else null
    void FUN_004721bc(const MtPoint& offset);
    void FUN_004721cc(u32 num);
    void FUN_004721d0(char* dst, const char* src); // probably puts the language into a path
    rGUIFont* FUN_00472344(u32 no);                // one of the fonts
    void FUN_00472380(rGUIFont* font, u32 no);

    // The getters of the properties.
    cResource* FUN_006f06bc() const {
        return mpIconFont;
    }
    rGUIFont* FUN_006f06c4() const {
        return mpRubyFont;
    }
    u32 FUN_006f06cc() const {
        return FONT_NUM;
    }
    u32 FUN_006f06d4() const {
        return mLowerView;
    }
    f32 FUN_006f06e4() const {
        return mRubyRatio;
    }
    u32 FUN_006f06ec() const {
        return mUpperView;
    }
    s8 FUN_006f06f8() const {
        return mLanguage;
    }
    u32 FUN_006f0700() const {
        return mPolygonCount;
    }
    s32 FUN_006f0708() const {
        return mRubyLineSpace;
    }
    MtPoint FUN_006f0710() const {
        return mLowerViewOffset;
    }
    u32 FUN_006f0720() const {
        return mPolygonCount - mFreePolygon - 1;
    }

    s8 mLanguage;
    u32 mEnableRubySpace;
    s32 mRubyLineSpace;
    f32 mRubyRatio;
    rGUIFont* mpFonts[FONT_NUM]; // "FontSlot"
    rGUIFont* mpRubyFont;
    rGUI* unk44; // probably the layout with the system's font filters; no store of a layout into it was found
    cResource* mpIconFont;
    rGUIIconInfo::Entry* mpIcon;
    char* mpIconName; // the names of the icons
    u32 mFreeNodeNum;
    u32 mNodeNum;
    cGUITextNode* mpNode;
    cGUITextNode** mpFreeNode; // a stack
    u32 mUpperView : 8;
    u32 mLowerView : 8;
    MtPoint mLowerViewOffset;
    u32 mBufferNo;
    s32 mFreePolygon; // the top of the stack of free polygons
    u32 unk78;        // the size of a vertex buffer
    u32 mPolygonCount;
    u16* mpFreePolygon; // a stack
    nDraw::VertexBuffer* mpVertexBuffer[2];
    u8* mpVertex; // the locked vertex buffer
};

#endif
