#ifndef ENGINE_N_DRAW_TEXTURE_H
#define ENGINE_N_DRAW_TEXTURE_H

#include "engine/nDrawBuffer.h"

// Probably the state of what draws; only what is written here is declared.
class Unk008be748 {
  public:
    static Unk008be748* mpInstance; // the only one; not volatile
    static Unk008be748* getInstance() {
        return mpInstance;
    }

    void setUnk20(u8 value) {
        unk20 = value;
    }

    u8 unk00[0x20];
    u8 unk20;
    u8 unk21;

    void FUN_005f8a54(u32 arg0, u32 arg1, void* buffer); // probably takes a buffer back
};

// Probably two functions of the graphics library that delete names.
void FUN_00798a58(s32 count, u32* names);
void FUN_007987e4(s32 count, u32* names);

struct Unk008bfd08 {
    u32 unk0; // probably a width
    u32 unk4; // probably a height
};

extern Unk008bfd08 DAT_008bfd08;

struct Unk00840040 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
};

extern const Unk00840040 DAT_00840040;

namespace nDraw {

class Texture;

// Probably a texture as something to draw colour into, and as something to draw depth into.
class RenderTargetView : public Resource {
    MT_CLASS(RenderTargetView)

    RenderTargetView() {
        unk14 = 0;
        mWidth = DAT_008bfd08.unk0;
        mHeight = DAT_008bfd08.unk4;
        unk1C8 = 0;
        unk1C0 = 0;
        unk1831 = 0;
        unk10 = 0;
        unk24 = 0;
        unk28 = DAT_00840040;
        unk34 = 0;
    }
    virtual ~RenderTargetView();

    Texture* unk10; // probably
    u32 unk14;
    u32 mWidth : 16;
    u32 mHeight : 15;
    u32 unk1831 : 1;
    u32 unk1C0 : 8;
    u32 unk1C8 : 24; // flags
    u32 unk20;
    u32 unk24;
    Unk00840040 unk28;
    u8 unk34;
};

class DepthStencilView : public Resource {
    MT_CLASS(DepthStencilView)

    DepthStencilView(Texture* texture = 0, u32 arg1 = 0);
    virtual ~DepthStencilView();

    Texture* unk10; // probably
    u32 unk14;
    u16 mWidth;
    u16 mHeight;
    u32 unk1C0 : 8;
    u32 unk1C8 : 24; // flags
    u32 unk20;
    u8 unk24[0xc];
    u8 unk30;
};

class Texture : public Buffer {
    MT_CLASS(Texture)

    // The size of one level of an image.
    struct Unk005fdd54 {
        u32 unk0; // probably the bytes of a row
        u32 unk4; // probably the number of rows
    };

    Texture() : Buffer(2, 1) {
        FUN_005ff4ac(2, 0, 0, 1, 1, 1, 0, 0, 0, 0);
        unk1C31 = 1;
        FUN_005ff674(0, 0, 0);
    }
    Texture(u32 width, u32 height, u32 arg2, u32 format, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
            const void* data);
    // One argument more; here the kind of texture comes from arg2 and the mode argument.
    Texture(u32 width, u32 height, u32 arg2, u32 format, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8, u32 arg9,
            const void* data);
    virtual ~Texture();
    virtual void vf10(MtPropertyList* list);

    u32 getMSAAMode();
    void setMSAAMode(u32 mode);
    u32 getDecodeMode();
    u32 getEncodeMode();
    void setDecodeMode(u32 mode);
    void setEncodeMode(u32 mode);

    static u32 FUN_005fdc68(u32 format); // probably the bits of a pixel
    static Unk005fdd54 FUN_005fdd54(u32 width, u32 height, u32 level, u32 format);

    void FUN_005ff4ac(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
                      const void* data); // probably makes the image
    void FUN_005ff674(u32 arg0, u32 arg1, const void* data);

    u32 unk1C0 : 16;
    u32 unk1C16 : 13;
    u32 unk1C29 : 1;
    u32 unk1C30 : 1;
    u32 unk1C31 : 1;
    u32 unk20;
    u32 mFormat : 8;
    u32 mMisc : 24; // probably its flags and modes
    u8 unk28[0x58];
};

} // namespace nDraw

#endif
