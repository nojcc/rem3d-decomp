#include "engine/nDrawTexture.h"

namespace nDraw {

RenderTargetView::Dti RenderTargetView::DTI("nDraw::RenderTargetView", dtiOf<Resource>(), sizeof(RenderTargetView));
DepthStencilView::Dti DepthStencilView::DTI("nDraw::DepthStencilView", dtiOf<Resource>(), sizeof(DepthStencilView));
Texture::Dti Texture::DTI("nDraw::Texture", dtiOf<Buffer>(), sizeof(Texture));

MT_NEW_INSTANCE(RenderTargetView)
MT_NEW_INSTANCE(DepthStencilView)
MT_NEW_INSTANCE(Texture)

MT_ALIGNED_NEW(Texture)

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
template <class T> inline T Max(T a, T b) {
    return a > b ? a : b;
}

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
