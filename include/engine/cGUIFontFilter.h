#ifndef ENGINE_C_GUI_FONT_FILTER_H
#define ENGINE_C_GUI_FONT_FILTER_H

#include "engine/Draw.h"
#include "engine/MtColor.h"
#include "engine/MtObject.h"
#include "engine/ResourceHolder.h"
#include "engine/cDraw.h"
#include "engine/nDrawResource.h"
#include "engine/MtMath.h"
#include "engine/rGUIFont.h"

class cGUIFontFilter;

// What drawing a text carries from one step to the next, and what the filters read of it. The names are ours.
struct cGUITextState {
    rGUIFont* mpFont;
    cGUIFontFilter* mpFilter;
    f32 unk08;
    f32 mTop; // of the line being drawn, probably
    f32 mHeight;
    u32 unk14;    // probably the colour of the letters
    f32 mSize[2]; // the size the letters are drawn at, or 0 for the font's own
    f32 unk20;
    f32 unk24;
};

// An effect on the letters a GUI object draws.
class cGUIFontFilter : public MtObject {
    MT_CLASS(cGUIFontFilter)

    // What a letter is drawn with; the names are ours.
    struct Vertex {
        f32 mPos[4];
        u32 mColor[4];
        u32 unk20[5];
    };

    virtual void vf18(MtPropertyList* list) { // adds the filter's properties
    }
    virtual void vf1C(Draw& draw, const cGUITextState& state) {
    }
    virtual void vf20(Draw& draw) {
    }
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter) { // draws under a letter
    }
    virtual void vf28(Draw& draw) {
    }
    virtual bool vf2C() const {
        return true;
    }

    char unk04[8];
};

// The parts of a texture that drawing reads. The names are ours.
struct FontFilterTexture {
    char unk00[0xcc];
    nDraw::Texture* mpTexture;
    f32 unkD0; // probably the two sizes of a texel
    f32 unkD4;

    // The resource a filter holds, seen as its texture.
    static const FontFilterTexture* from(const cResource* resource) {
        return reinterpret_cast<const FontFilterTexture*>(resource);
    }
};

// An entry of a table of drawing states, indexed by two settings of the context. The names are ours.
struct FontFilterState {
    u32 unk00;
    u32 unk04;
    u32 unk08[3];
};
extern const FontFilterState DAT_008bfe40[];

// The letter drawn around in one colour. Its draw function and factory are not written yet. The names of the members
// are ours.
class cGUIFontFilterBorder : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterBorder)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter);

    u32 getType() const;
    void setType(u32 type);
    s32 getDistance() const;
    void setDistance(s32 distance);
    MtColor getColor() const;
    void setColor(const MtColor& color);

    u32 mType : 4;
    s32 mDistance : 12;
    u32 unk0C_16 : 16;
    MtColor mColor;
};

// Its draw function is empty, so probably the colour is put on the letters elsewhere.
class cGUIFontFilterShading : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterShading)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter);

    MtColor getColor() const;
    void setColor(const MtColor& color);

    MtColor mColor;
};

// Its other functions are not written yet. The names of the members are ours.
class cGUIFontFilterGradationOverlay : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterGradationOverlay)

    cGUIFontFilterGradationOverlay() {
        mTexture.mp = 0;
    }
    virtual ~cGUIFontFilterGradationOverlay() {
        mTexture.release();
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter);
    virtual void vf1C(Draw& draw, const cGUITextState& state); // sets the gradation over a line
    virtual void vf20(Draw& draw);                             // sets the state and the texture
    virtual void vf28(Draw& draw);
    virtual bool vf2C() const;

    cResource* getTexture(); // probably a texture, as the property is named; not const, by the link order
    void setTexture(cResource* texture);

    ResourceHolder mTexture;
};

// Its other functions are not written yet. The names of the members are ours.
class cGUIFontFilterTextureBlend : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterTextureBlend)

    cGUIFontFilterTextureBlend() {
        mType = 1;
        mTexture.mp = 0;
    }
    virtual ~cGUIFontFilterTextureBlend() {
        mTexture.release();
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter);
    virtual void vf1C(Draw& draw, const cGUITextState& state);
    virtual void vf20(Draw& draw); // sets the state and the texture
    virtual void vf28(Draw& draw);
    virtual bool vf2C() const;

    u32 getType() const;
    void setType(u32 type);
    cResource* getTexture();
    void setTexture(cResource* texture);

    u32 mType : 4;
    u32 unk0C_4 : 28;
    ResourceHolder mTexture;
};

// The letter again, moved by a distance in a direction. The names of the members are ours.
class cGUIFontFilterShadow : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterShadow)

    cGUIFontFilterShadow() : mDistance(5), mRotation(45), mOffsetX(0.0f), mOffsetY(0.0f), mColor(DAT_008b6494) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Draw& draw, const cGUITextState& state, const Vertex& letter);

    u32 getDistance() const;
    void setDistance(u32 distance);
    u32 getRotation() const;
    void setRotation(u32 rotation); // in degrees
    MtColor getColor() const;
    void setColor(const MtColor& color);

    // The names of the two below are ours. A step is one of 4096 in a full turn.
    static f32 sine(f32 step) {
        return DAT_008e5990[static_cast<s32>(step) & 0xfff];
    }
    void updateOffset() {
        mOffsetX = DAT_008e5990[(static_cast<s32>(mRotation * (4096.0f / 360.0f)) + 1024) & 0xfff] * mDistance;
        mOffsetY = sine(mRotation * (4096.0f / 360.0f)) * mDistance;
    }

    u32 mDistance : 12;
    u32 mRotation : 10;
    u32 unk0C_22 : 10;
    f32 mOffsetX;
    f32 mOffsetY;
    MtColor mColor;
};

#endif
