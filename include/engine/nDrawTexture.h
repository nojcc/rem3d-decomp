#ifndef ENGINE_N_DRAW_TEXTURE_H
#define ENGINE_N_DRAW_TEXTURE_H

#include "engine/MtSingleton.h"
#include "engine/nDrawBuffer.h"

// Probably the state of what draws; only what is written here is declared.
class Unk008be748 {
    MT_PLAIN_SINGLETON(Unk008be748)

    void setUnk20(u8 value) {
        unk20 = value;
    }

    u8 unk00[0x18];
    void* unk18; // probably the memory the next buffer is made in
    u8 unk1C[4];
    u8 unk20;
    u8 unk21;

    void FUN_005f8a54(u32 arg0, u32 arg1, void* buffer);         // probably takes a buffer back
    void* FUN_005f8a6c(u32 arg0, u32 arg1, u32 size, u32 align); // probably makes a buffer
};

// Probably two functions of the graphics library that delete names.
void FUN_00798a58(s32 count, u32* names);
void FUN_007987e4(s32 count, u32* names);
void FUN_00798cc0(s32 count, u32* names);
void FUN_00797650(u32 target, u32 name);                          // probably binds a name of the graphics library
void FUN_005fb1b0(void* memory, u32 kind);                        // frees an image's memory
void FUN_00799890(s32 count, u32* names);                         // probably makes names
void FUN_00797508(u32 target, u32 name);                          // probably binds one
void FUN_0079d418(u32 target, u32 format, u32 width, u32 height); // probably gives it memory
void FUN_0079a514(u32 target, u32 parameter, u32* value);         // probably asks about it
u32 FUN_003aa3cc(u32 address);                                    // probably the physical address

// Probably what the graphics hardware is told of a buffer of depth. The names of the members are ours.
struct Unk0084004c {
    u32 mWidth : 11;
    u32 : 1;
    u32 mHeight : 10; // one less than the height
    u32 mFormat;
    u32 mAddress; // an eighth of it
};

extern const Unk0084004c DAT_0084004c;

extern const u32 DAT_00840268[];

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
    u32 mWidth : 16;
    u32 mHeight : 16;
    u32 unk1C0 : 8;
    u32 unk1C8 : 24; // flags
    u32 unk20;       // the format of the graphics library
    Unk0084004c unk24;
    u8 unk30; // whether it lies in the memory of the texture's owner
};

// Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
class Texture : public Buffer {
    MT_CLASS(Texture)

    // The size of one level of an image.
    struct Unk005fdd54 {
        u32 unk0; // probably the bytes of a row
        u32 unk4; // probably the number of rows
    };

    // Probably where the pixels of a locked level lie, and the bytes of a row and of a slice.
    struct Unk005ff2a8 {
        void* unk0;
        u32 unk4;
        u32 unk8;
    };

    // Probably other views of the image.
    struct Unk00600bb4 {
        u8 unk00[0x18];
        Resource* unk18;
        Resource* unk1C;
        Resource* unk20;
        Resource* unk24;
        Resource* unk28;
        Resource* unk2C;
        Resource* unk30;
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
    // One whose memory goes by the two names; probably.
    Texture(const char* owner, const char* name, u32 width, u32 height, u32 arg4, u32 arg5, u32 arg6, u32 arg7,
            u32 arg8, u32 arg9);
    virtual ~Texture();
    virtual void vf10(MtPropertyList* list);

    // The getters of vf10's properties.
    u32 getWidth() const {
        return unk1C0;
    }
    u32 getHeight() const {
        return unk1C16;
    }
    u32 getDepth() const {
        return unk2016;
    }
    u32 getLevelCount() const {
        return unk2008;
    }
    u32 getArrayCount() const {
        return unk2000;
    }
    u32 getFormat() const {
        return mFormat;
    }
    u32 getGPUFormat() const {
        return unk28;
    }
    bool isSRGB() const {
        return unk1C29;
    }
    u32 getMiscFlags() const {
        return mMisc;
    }
    RenderTargetView* getRenderTargetView(u32 no) const { // the name is ours
        return unk34 ? unk34[no] : 0;
    }

    u32 getMSAAMode();
    void setMSAAMode(u32 mode);
    u32 getDecodeMode();
    u32 getEncodeMode();
    void setDecodeMode(u32 mode);
    void setEncodeMode(u32 mode);

    static u32 FUN_005fdc68(u32 format); // probably the bits of a pixel
    static u32 FUN_005fec1c(u32 value);  // the number of bits of a value
    static Unk005fdd54 FUN_005fdd54(u32 width, u32 height, u32 level, u32 format);

    void FUN_005ff4ac(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
                      const void* data); // probably makes the image
    void FUN_005ff674(u32 arg0, u32 arg1, const void* data);
    Unk005ff2a8 FUN_005ff2a8(u32 level, u32 mode, u32 arg2); // probably locks a level
    void FUN_005ff620(u32 level);                            // probably unlocks it

    u32 unk1C0 : 16;  // probably the width
    u32 unk1C16 : 13; // probably the height
    u32 unk1C29 : 1;
    u32 unk1C30 : 1;
    u32 unk1C31 : 1;
    u32 unk2000 : 8;
    u32 unk2008 : 8;  // probably the number of levels
    u32 unk2016 : 12; // probably the depth
    u32 unk2028 : 4;  // probably the kind of image
    u32 mFormat : 8;
    u32 mMisc : 24; // probably its flags and modes
    u32 unk28;      // by the format
    u32 unk2C;      // probably a name of the graphics library
    Texture* unk30; // probably the one whose memory it uses
    RenderTargetView** unk34;
    DepthStencilView** unk38;
    u32 unk3C; // the number of each
    u32 unk40;
    u32 unk44;
    void* unk48;
    u32 unk4C[10];
    Unk00600bb4* unk74;
    u32 unk78;
    u32 unk7C;
};

} // namespace nDraw

#endif
