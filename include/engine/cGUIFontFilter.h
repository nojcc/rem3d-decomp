#ifndef ENGINE_C_GUI_FONT_FILTER_H
#define ENGINE_C_GUI_FONT_FILTER_H

#include "engine/MtColor.h"
#include "engine/MtObject.h"
#include "engine/ResourceHolder.h"

extern const f32 DAT_008e5990[];   // the sine of a full turn in 4096 steps
extern const MtColor DAT_008b6494; // probably opaque black

// An effect on the letters a GUI object draws.
class cGUIFontFilter : public MtObject {
    MT_CLASS(cGUIFontFilter)

    // What a letter is drawn with; the names are ours.
    struct FontData {
        char unk00[0x78];
        u32 unk78_0 : 8;
        u32 mSize : 16; // probably the size of the font in pixels
        u32 unk78_24 : 8;
    };
    struct DrawInfo {
        const FontData* mpFont;
        char unk04[8];
        f32 mTop; // of the line being drawn, probably
        f32 mHeight;
        char unk14[4];
        f32 mSize; // the size the letters are drawn at, or 0 for the font's own
    };
    struct Vertex {
        f32 mPos[4];
        u32 mColor[4];
        u32 unk20[5];
    };
    struct DrawBuffer;
    struct Context {
        u32 unk00;
        DrawBuffer* mpBuffer;
        u32 unk08_0 : 8;
        u32 unk08_8 : 12;
        u32 unk08_20 : 4;
        u32 unk08_24 : 8;
        u32 unk0C_0 : 1;
        u32 unk0C_1 : 31;
    };

    virtual void vf18(MtPropertyList* list) { // adds the filter's properties
    }
    virtual void vf1C(Context& context, const DrawInfo& info) {
    }
    virtual void vf20(Context& context) {
    }
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter) { // draws under a letter
    }
    virtual void vf28(Context& context) {
    }
    virtual bool vf2C() const {
        return true;
    }

    char unk04[8];
};

// The parts of a texture and of its handle that drawing reads. The names are ours.
struct TextureHandle {
    u32 unk00;
    u32 mUsed; // probably the last frame that drew with it
};
struct FontFilterTexture {
    char unk00[0xcc];
    TextureHandle* mpHandle;
    f32 unkD0; // probably the two sizes of a texel
    f32 unkD4;
};
extern u32 DAT_008bfd2c; // probably the number of the frame

// As much of the engine's draw buffer as the filters use; the names are ours.
struct ShaderInfo {
    char unk00[0x14];
    u32 mConstantNum; // the low half is the number of words of the constants, probably
};
struct ShaderState {
    char unk00[0x508];
    const ShaderInfo* mpInfo;
};

struct cGUIFontFilter::DrawBuffer {
    char unk00[8];
    const ShaderState* mpShader;
    char unk0C[8];
    u8* mpTop; // of the memory the frame's constants come from
    u8* mpEnd;
    char unk1C[0x30];
    u32 mFlag;
    char unk50[0x150];
    u32 mDirty;
    char unk1A4[0x58c];
    f32* mpConstants;
    char unk734[0xd4];
    TextureHandle* mpTexture;

    void setTexture(TextureHandle* texture) {
        if (mpTexture != texture) {
            if (texture) {
                texture->mUsed = DAT_008bfd2c + 1;
            }
            mpTexture = texture;
            mDirty |= 1;
        }
    }
    // Memory for the constants of the shader that is set.
    f32* allocConstants();
};

// Probably makes room in the buffer.
void FUN_0048993c(cGUIFontFilter::DrawBuffer* buffer);

inline f32* cGUIFontFilter::DrawBuffer::allocConstants() {
    u32 size = ((mpShader->mpInfo->mConstantNum & 0xffff) * 4 + 15) & ~15;
    if (mpTop + size > mpEnd) {
        FUN_0048993c(this);
    }
    u8* top = mpTop;
    mpConstants = reinterpret_cast<f32*>(top);
    mpTop = top + size;
    mDirty |= 1;
    return reinterpret_cast<f32*>(top);
}

// An entry of a table of drawing states, indexed by two settings of the context. The names are ours.
struct FontFilterState {
    u32 unk00;
    u32 unk04;
    u32 unk08[3];
};
extern const FontFilterState DAT_008bfe40[];

// Probably two more functions of the engine's buffers: one finishes what is pending, one sets a state by the hash of
// its name.
void FUN_0048fdf4(cGUIFontFilter::DrawBuffer* buffer);
void FUN_0048df98(cGUIFontFilter::DrawBuffer* buffer, u32 hash, u32 value);

// Probably the functions of the engine's buffers that gives memory for a number of items.
void* FUN_0048fb9c(cGUIFontFilter::DrawBuffer* buffer, s32 num, u32 size);

// The letter drawn around in one colour. Its draw function and factory are not written yet.
class cGUIFontFilterBorder : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterBorder)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter);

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
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter);

    MtColor getColor() const;
    void setColor(const MtColor& color);

    MtColor mColor;
};

// Its other functions are not written yet.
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
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter);
    virtual void vf1C(Context& context, const DrawInfo& info); // sets the gradation over a line
    virtual void vf20(Context& context);                       // sets the state and the texture
    virtual void vf28(Context& context);
    virtual bool vf2C() const;

    cResource* getTexture(); // probably a texture, as the property is named; not const, by the link order
    void setTexture(cResource* texture);

    ResourceHolder mTexture;
};

// Its other functions are not written yet.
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
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter);
    virtual void vf1C(Context& context, const DrawInfo& info);
    virtual void vf20(Context& context); // sets the state and the texture
    virtual void vf28(Context& context);
    virtual bool vf2C() const;

    u32 getType() const;
    void setType(u32 type);
    cResource* getTexture();
    void setTexture(cResource* texture);

    u32 mType : 4;
    u32 unk0C_4 : 28;
    ResourceHolder mTexture;
};

// The letter again, moved by a distance in a direction.
class cGUIFontFilterShadow : public cGUIFontFilter {
    MT_CLASS(cGUIFontFilterShadow)

    cGUIFontFilterShadow() : mDistance(5), mRotation(45), mOffsetX(0.0f), mOffsetY(0.0f), mColor(DAT_008b6494) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(MtPropertyList* list);
    virtual void vf24(const Context& context, const DrawInfo& info, const Vertex& letter);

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
