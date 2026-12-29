#include <string.h>

#include "engine/MtPropertyList.h"
#include "engine/nDrawTexture.h"
#include "engine/sLtRender.h"

template <class T> inline T Max(T a, T b) {
    return a > b ? a : b;
}

namespace nDraw {

RenderTargetView::MyDTI RenderTargetView::DTI("nDraw::RenderTargetView", dtiOf<Resource>(), sizeof(RenderTargetView));
DepthStencilView::MyDTI DepthStencilView::DTI("nDraw::DepthStencilView", dtiOf<Resource>(), sizeof(DepthStencilView));
Texture::MyDTI Texture::DTI("nDraw::Texture", dtiOf<Buffer>(), sizeof(Texture));

MT_NEW_INSTANCE(RenderTargetView)
MT_NEW_INSTANCE(DepthStencilView)
MT_NEW_INSTANCE(Texture)

MT_ALIGNED_NEW(Texture)

// Not matching: the same size, but the width and the height of the storage take each other's registers, the clear of
// unk14 is scheduled earlier and GL_RENDERBUFFER is loaded later. Other forms of these statements did not bring it
// closer.
#ifdef NON_MATCHING
DepthStencilView::DepthStencilView(Texture* texture, u32 arg1) {
    u32 count = texture->getLevelCount();
    unk14 = 0;
    u32 width = texture->getWidth();
    u32 level = arg1 % count;
    mWidth = Max<u32>(width >> level, 1);
    mHeight = Max<u32>(texture->getHeight() >> level, 1);
    unk1C8 = texture->getMiscFlags();
    unk1C0 = arg1;
    unk10 = texture;
    unk20 = texture->unk28;
    switch (texture->mFormat) {
        case 18:
            unk20 = 0x81a6;
            break;
        case 19:
            unk20 = 0x88f0;
            break;
    }
    unk30 = 0;

    const u32 renderbuffer = 0x8d41;
    u32 usage = texture->mAllocTarget;
    u32 target = usage == 3 || usage == 6 || usage == 8 ? renderbuffer | 0x30000 : renderbuffer | 0x20000;
    width = mWidth;
    u32 height = mHeight;
    if (unk1C8 & 0x300) {
        width <<= 1;
    }
    if (unk1C8 & 0x200) {
        height <<= 1;
    }
    FUN_00799890(1, &unk14);
    FUN_00797508(renderbuffer, unk14);
    if (texture->unk30) {
        Unk008be748::getInstance()->unk18 = texture->unk18;
        Unk008be748::getInstance()->setUnk20(1);
        unk30 = 1;
    }
    if (unk1C8 & 0x20) {
        Unk008be748::getInstance()->unk21 = 1;
    }
    FUN_0079d418(target, unk20, width, height);

    unk24 = DAT_0084004c;
    unk24.mWidth = width;
    unk24.mHeight = height - 1;
    switch (unk20) {
        case 0x81a6:
            unk24.mFormat = 2;
            break;
        case 0x88f0:
            unk24.mFormat = 3;
            break;
    }
    u32 address;
    FUN_0079a514(renderbuffer, 0x792, &address);
    unk24.mAddress = FUN_003aa3cc(address) >> 3;
}
#endif

RenderTargetView::~RenderTargetView() {
    Unk008be748::getInstance()->setUnk20(unk34);
    if (unk1C8 & 0x40) {
        FUN_00798a58(1, &unk14);
    }
    if (unk1C8 & 1) {
        FUN_007987e4(1, &unk24);
        unk24 = 0;
    }
    unk14 = 0;
}

DepthStencilView::~DepthStencilView() {
    Unk008be748::getInstance()->setUnk20(unk30);
    if (unk1C8 & 0x20) {
        Unk008be748::getInstance()->unk21 = 1;
    }
    FUN_00798a58(1, &unk14);
    unk14 = 0;
}

Texture::Texture(u32 width, u32 height, u32 arg2, u32 format, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
                 const void* data)
    : Buffer(arg4, arg6) {
    FUN_005ff4ac(arg2 > 1 ? 4 : 1, width, 1, 1, height, arg2, format, arg5, 0, 0);
    FUN_005ff674(arg7, arg8, data);
}

// Not matching: after the last of the three calls the original jumps to the store of unk18 that the branch above has,
// as after the other two; armcc keeps a store of its own there (864 bytes of 872).
#ifdef NON_MATCHING
Texture::~Texture() {
    if (unk1C30) {
        sLtRender::getInstance()->FUN_0069ee94(this);
    }
    if (unk34) {
        for (u32 i = 0; i < unk3C; i++) {
            if (unk34[i]) {
                unk34[i]->FUN_006024dc();
                unk34[i] = 0;
            }
        }
        DTI.getAllocator()->memFree(unk34);
        unk34 = 0;
    }
    if (unk38) {
        for (u32 i = 0; i < unk3C; i++) {
            if (unk38[i]) {
                unk38[i]->FUN_006024dc();
                unk38[i] = 0;
            }
        }
        DTI.getAllocator()->memFree(unk38);
        unk38 = 0;
    }
    unk3C = 0;
    DTI.getAllocator()->memFree(unk48);
    if (unk74) {
        if (unk74->unk18) {
            unk74->unk18->FUN_006024dc();
            unk74->unk18 = 0;
        }
        if (unk74->unk1C) {
            unk74->unk1C->FUN_006024dc();
            unk74->unk1C = 0;
        }
        if (unk74->unk20) {
            unk74->unk20->FUN_006024dc();
            unk74->unk20 = 0;
        }
        if (unk74->unk24) {
            unk74->unk24->FUN_006024dc();
            unk74->unk24 = 0;
        }
        if (unk74->unk28) {
            unk74->unk28->FUN_006024dc();
            unk74->unk28 = 0;
        }
        if (unk74->unk2C) {
            unk74->unk2C->FUN_006024dc();
            unk74->unk2C = 0;
        }
        if (unk74->unk30) {
            unk74->unk30->FUN_006024dc();
            unk74->unk30 = 0;
        }
        DTI.getAllocator()->memFree(unk74);
        unk74 = 0;
    }
    switch (mUsageType) {
        case 2:
            if (unk2C) {
                FUN_00797650(0x8513, 0);
                if (unk30) {
                    Unk008be748::getInstance()->setUnk20(1);
                }
                if (mMisc & 0x20) {
                    Unk008be748::getInstance()->unk21 = 1;
                }
                FUN_00798cc0(1, &unk2C);
                unk2C = 0;
                unk18 = 0;
            } else if (unk18) {
                if (mAllocTarget == 1 || mAllocTarget == 4 || mAllocTarget == 7 || mAllocTarget == 8) {
                    FUN_005fb1b0(reinterpret_cast<u32>(unk18), unk2028);
                }
            }
        case 5:
            unk18 = 0;
            break;
    }
    if (unk30) {
        unk30->FUN_006024dc();
        unk30 = 0;
        unk18 = 0;
    } else if (unk18) {
        switch (mAllocTarget) {
            case 2:
            case 6:
                Unk008be748::getInstance()->FUN_005f8a54(0, 1, unk18);
                break;
            case 3:
            case 5:
                Unk008be748::getInstance()->FUN_005f8a54(1, 1, unk18);
                break;
            default:
                FUN_005fb1b0(reinterpret_cast<u32>(unk18), unk2028);
                break;
        }
        unk18 = 0;
    }
}
#endif

// Not matching: the same size, but the clear of unk1C30 and unk1C31 is scheduled ahead of the store of unk3C, and the
// registers after it differ (19 of 92 words). Other orders of these statements did not bring it closer than 18.
#ifdef NON_MATCHING
void Texture::FUN_005ff4ac(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8,
                           const void* data) {
    unk2C = 0;
    unk1C0 = arg1;
    unk1C16 = arg2;
    unk2016 = arg3;
    unk2008 = arg4;
    unk2000 = arg5;
    mFormat = arg6;
    mMisc = arg7;
    unk30 = 0;
    unk2028 = arg0;
    unk3C = 0;
    unk34 = 0;
    unk1C30 = 0;
    unk1C31 = 0;
    unk38 = 0;
    unk48 = 0;
    unk74 = 0;
    unk40 = 0;
    unk44 = 0;
    unk78 = 0;
    unk7C = 0;
    memset(unk4C, 0, sizeof(unk4C));
    mCRC = (mMisc >> 12) & 0xff;
    if (unk2008 == 0) {
        u32 size = Max<u32>(Max<u32>(unk1C0, unk1C16), unk2016);
        u32 count = 0;
        while ((1u << count) <= size) {
            count++;
        }
        unk2008 = count;
    }
    unk1C29 = 0;
    unk28 = DAT_00840268[mFormat];
}
#endif

void Texture::vf10(MtPropertyList* list) {
    const u32 attr = MtProperty::ATTR_READ_ONLY;
    Buffer::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Desc", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "Width", MtProperty::TYPE_U32, &Texture::getWidth, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "Height", MtProperty::TYPE_U32, &Texture::getHeight, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "Depth", MtProperty::TYPE_U32, &Texture::getDepth, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "LevelCount", MtProperty::TYPE_U32, &Texture::getLevelCount, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "ArrayCount", MtProperty::TYPE_U32, &Texture::getArrayCount, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "Format", MtProperty::TYPE_U32, &Texture::getFormat, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "GPUFormat", MtProperty::TYPE_U32, &Texture::getGPUFormat, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(MtProperty(this, "SRGB", MtProperty::TYPE_BOOL, &Texture::isSRGB, &Texture::FUN_00602178, attr));
    list->FUN_002234b8(
        MtProperty(this, "MiscFlags", MtProperty::TYPE_U32, &Texture::getMiscFlags, &Texture::FUN_00602554, attr));
    list->FUN_002234b8(
        MtProperty(this, "EncodeMode", MtProperty::TYPE_U32, &Texture::getEncodeMode, &Texture::setEncodeMode, attr));
    list->FUN_002234b8(
        MtProperty(this, "DecodeMode", MtProperty::TYPE_U32, &Texture::getDecodeMode, &Texture::setDecodeMode, attr));
    list->FUN_002234b8(
        MtProperty(this, "MSAAMode", MtProperty::TYPE_U32, &Texture::getMSAAMode, &Texture::setMSAAMode, attr));
}

u32 Texture::getMSAAMode() {
    return mMisc & 0xf00;
}

void Texture::setMSAAMode(u32 mode) {
    mMisc = (mMisc & ~0xf00) | mode;
}

u32 Texture::FUN_005fdc68(u32 format) {
    switch (format) {
        case 3:
        case 8:
        case 9:
        case 13:
        case 19:
            return 32;
        case 17:
        case 18:
            return 24;
        case 1:
        case 2:
        case 4:
        case 7:
        case 10:
            return 16;
        case 5:
        case 6:
        case 12:
        case 16:
            return 8;
        case 11:
        case 14:
        case 15:
            return 4;
        default:
            return 0;
    }
}

u32 Texture::getDecodeMode() {
    return mMisc & 0xff000;
}

u32 Texture::getEncodeMode() {
    return mMisc & 0xf00000;
}

void Texture::setDecodeMode(u32 mode) {
    mMisc = (mMisc & ~0xff000) | mode;
}

void Texture::setEncodeMode(u32 mode) {
    mMisc = (mMisc & ~0xf00000) | mode;
}

// Not matching: the original calls FUN_005fdc68, which armcc inlines here.
#ifdef NON_MATCHING
Texture::Unk005fdd54 Texture::FUN_005fdd54(u32 width, u32 height, u32 level, u32 format) {
    width = Max<u32>(width >> level, 1);
    height = Max<u32>(height >> level, 1);
    Unk005fdd54 size;
    switch (format) {
        case 12:
            size.unk0 = Max<s32>((s32)(width + 3) / 4, 1) << 4;
            size.unk4 = Max<s32>((s32)(height + 3) / 4, 1);
            break;
        case 11:
            size.unk0 = Max<s32>((s32)(width + 3) / 4, 1) << 3;
            size.unk4 = Max<s32>((s32)(height + 3) / 4, 1);
            break;
        default:
            size.unk0 = ((FUN_005fdc68(format) * width >> 3) + 3) & ~3;
            size.unk4 = height;
            break;
    }
    return size;
}
#endif

} // namespace nDraw
