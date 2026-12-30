#ifndef ENGINE_C_PRIM_H
#define ENGINE_C_PRIM_H

#include "engine/Unk0023505c.h"
#include "engine/cPrimBuffer.h"
#include "engine/cPrimTagList.h"
#include "engine/MtColor.h"
#include "engine/MtMath.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cPrimTexHandle.h"
#include "engine/cDraw.h"
#include "engine/nPrim.h"
#include "engine/sCamera.h"

#include <string.h>

extern const cPrimTagList::Tag::Head DAT_008be768; // probably the head a plain primitive starts with

// Probably what primitives are drawn through. The names of the nested types, of the inline helpers and of the
// unknown members are ours.
class cPrim : public cPrimObj {
    MT_CLASS(cPrim)

    // The state word, built a field at a time; the type is its low five bits.
    struct State {
        State() : mValue(0) {
        }
        State& type(u32 type) {
            mValue |= type << 27;
            mValue >>= 27;
            return *this;
        }

        u32 mValue;
    };

    // One level of what FUN_00492314 saves.
    struct Saved {
        u32 unk0;
        cDraw* unk4;
    };

    // What a particle leaves with its primitives for the drawing; probably.
    struct Unk74 {
        MtFloat3 unk00; // where its joint is
        u32 unk0C;
    };

    struct Block {
        Block() {
            memset(this, 0, sizeof(*this));
        }
        const Unk74* unk0;
        u32 unk4[6];
    };
    struct Quad {
        Quad() : unk0(0), unk4(0), unk8(0), unkC(0) {
        }
        u32 unk0;
        u32 unk4;
        u32 unk8;
        u32 unkC;
    };

    struct Block1E8 {
        Block1E8() {
            unk00 = 0;
            unk04 = 0;
            unk0C = 0;
            unk10 = 0;
            unk18 = 0;
            unk1C = 0;
        }
        u32 unk00;
        u32 unk04;
        u32 unk08;
        u32 unk0C;
        u32 unk10;
        u32 unk14;
        u32 unk18;
        u32 unk1C;
    };

    cPrim();
    virtual ~cPrim();
    virtual void vf10(MtPropertyList* list);

    void setState(const State& state, const void* owner) {
        unk5C = state.mValue;
        unk60 = reinterpret_cast<u32>(owner) >> 8;
    }

    cPrimTagList::Result FUN_004922d4();              // probably: pop
    cPrimTagList::Result FUN_00492314();              // probably: push
    void FUN_0049236c();                              // probably: reset
    void FUN_004923d4(cDraw* context);                // probably: begin
    void FUN_004925e0(cPrimTagList::SortEntry* work); // probably: sort

    // Draws a rectangle of one colour. The name is ours.
    void fillRect(f32 z, f32 x, f32 y, const MtColor& color, u16 width, u16 height, const cPrimTagList::Tag::Head& head,
                  s32 depth = DAT_0083997c) {
        addRect(z, x, y, width, height, 0, 0, 0, 0, false, 0, color, head, depth);
    }

    // How far into the view a point is, which primitives are sorted by: along the view for the two kinds that are
    // drawn in space, otherwise against the plane, times scale. The name is ours.
    s32 getDepth(const MtVector3& pos, f32 scale) const {
        cDraw* context = getContext();
        if (unk5C == 6 || unk5C == 10) {
            const MtMatrix* view = context->FUN_00489930();
            MtVector3 world = pos + context->unkE0;
            f32 z = MtDot(MtVector3(view->v[0].z, view->v[1].z, view->v[2].z), world) + view->v[3].z;
            s32 depth = MtMax(0, MtMin(static_cast<s32>(-z), 0x7fff));
            return 0x7fff - ((0x7fff - depth) & 0xfffff);
        }
        return nPrim::FUN_00602adc(pos, unk40, scale);
    }

    s32 FUN_006f0f28(const MtVector3& pos) const; // getDepth with a scale of 1

    // Draws a picture, turned, at a point of the world. uv is the part of the texture that is drawn. The name is ours.
    void drawSprite(const MtVector3& pos, f32 width, f32 height, nPrim::TexRect uv, s16 angle, u32 param,
                    const MtColor& color, const cPrimTagList::Tag::Head& head, s32 depth = DAT_0083997c) {
        addSprite(false, 0.0f, 0.0f, pos, width, height, uv, angle, param, color, head, depth);
    }

    // The same with three more values in the first element, probably a tilt about the axes across the view. The
    // name is ours.
    void drawTiltedSprite(const MtVector3& pos, f32 tiltX, f32 tiltY, f32 width, f32 height, nPrim::TexRect uv,
                          s16 angle, u32 param, const MtColor& color, const cPrimTagList::Tag::Head& head,
                          s32 depth = DAT_0083997c) {
        addSprite(true, tiltX, tiltY, pos, width, height, uv, angle, param, color, head, depth);
    }

    // Draws a picture as one point of the hardware's, which is square: size is its width and aspect its height over
    // that. The name is ours.
    void drawPointSprite(const MtVector3& pos, f32 size, f32 aspect, nPrim::TexRect uv, s16 angle, u32 param,
                         const MtColor& color, const cPrimTagList::Tag::Head& head, s32 depth = DAT_0083997c) {
        if (!sortDepth(pos, color, depth)) {
            return;
        }
        cPrimTagList::Tag::Head tagHead = head;
        tagHead.bits.mTexture = unk68;
        u32 base = 0;
        u32 index = 0;
        cPrimBuffer::Element* elements = mpBuffer->lock(2, &base, &index);
        if (!elements) {
            return;
        }
        memset(&elements[0], 0, sizeof(cPrimBuffer::Element));
        elements[0].head.unk1F = 10;
        cPrimBuffer::Element::PointSprite& vertex = elements[1].pointSprite;
        MtVector3 world = pos + DAT_008be7a8->unkD18;
        vertex.setPosition(world);
        vertex.mColor = color.rgba;
        vertex.mU = uv.x;
        vertex.mV = uv.y;
        vertex.unk14 = param;
        vertex.mSize = static_cast<u32>(size * 256.0f);
        vertex.setAngle(angle & 0xfffu);
        vertex.mFlip = getFlip(tagHead);
        vertex.setTexSize(uv.w >> 3, uv.h >> 3);
        vertex.mAspect = static_cast<s32>(aspect * 16.0f);
        if (mpBuffer->FUN_001ca3a0(2) != cPrimBuffer::RESULT_OK) {
            return;
        }
        tagHead.bits4.unk4_22 = 1;
        add(tagHead, 4, depth, base, index);
    }

    // Takes the texture the next primitives use. The name is ours.
    void setTexture(const rTexture* texture) {
        unk54.unk0 = 1;
        unk54.unk4 = texture;
        unk68 = unk208.find(unk54);
    }

    // A rectangle with a texture: uv is the part of the texture that is drawn.
    void drawRect(f32 z, f32 x, f32 y, const MtVector2& size, const nPrim::TexRect& uv, const MtColor& color,
                  const cPrimTagList::Tag::Head& head, s32 depth) {
        addRect(z, x, y, size.x, size.y, uv.x, uv.y, uv.w, uv.h, true, unk68, color, head, depth);
    }

    // What the primitives being made are drawn with. The name is ours.
    cDraw* getContext() const {
        return unk0C[unk3C].unk4;
    }

  private:
    // The depth of what is drawn flat at z. The original calls one of its functions that only return 0 here, and
    // which one cannot be told: its one instruction stands in place of the call. The name is ours.
    static s32 getFlatDepth(const MtVector4& plane, f32 z) {
        return 0;
    }
    // The mirroring the head asks for. The name is ours.
    static u32 getFlip(const cPrimTagList::Tag::Head& head) {
        u32 flip = 0;
        if (head.bits4.mFlipU) {
            flip = 1;
        }
        if (head.bits4.mFlipV) {
            flip |= 2;
        }
        if (head.bits4.mFlipDiagonal) {
            flip |= 4;
        }
        return flip;
    }
    // What the two rectangles are written by. u, v, w and h are the part of the texture that is drawn, and textured
    // is set for the one that has a texture. The name is ours.
    void addRect(f32 z, f32 x, f32 y, u16 width, u16 height, u16 u, u16 v, u16 w, u16 h, bool textured, u32 texture,
                 const MtColor& color, const cPrimTagList::Tag::Head& head, s32 depth) {
        if (!(color.rgba & 0xff000000)) {
            return;
        }
        if (depth == DAT_0083997c) {
            depth = getFlatDepth(unk40, z);
        }
        if (depth < 0) {
            return;
        }
        cPrimTagList::Tag::Head tagHead = head;
        tagHead.bits.mTexture = texture;
        depth = MtMin(depth, DAT_00839978);
        u32 base = 0;
        u32 index = 0;
        cPrimBuffer::Element* elements = mpBuffer->lock(2, &base, &index);
        if (!elements) {
            return;
        }
        memset(&elements[0], 0, sizeof(cPrimBuffer::Element));
        cPrimBuffer::Element::Head& first = elements[0].head;
        first.unk1F = 10;
        first.mWidth = width;
        first.mHeight = height;
        first.unk1E = tagHead.bits.unk0_30;
        first.unk16 = 256;
        cPrimBuffer::Element::Rect& vertex = elements[1].rect;
        vertex.x = x;
        vertex.y = y;
        vertex.z = z;
        vertex.mColor = color.rgba;
        vertex.mU = u;
        vertex.mV = v;
        vertex.unk14 = 0;
        vertex.mFlip = getFlip(tagHead);
        vertex.mTexWidth = w;
        vertex.mTexHeight = h;
        vertex.unk1E = tagHead.bits.unk0_30;
        if (mpBuffer->FUN_001ca3a0(2) != cPrimBuffer::RESULT_OK) {
            return;
        }
        if (textured) {
            tagHead.bits4.unk4_22 = 1;
        }
        add(tagHead, 13, depth, base, index);
    }

    // What both kinds of sprite ask first: whether anything is drawn, and what it is sorted by, which goes to depth.
    // The name is ours.
    bool sortDepth(const MtVector3& pos, const MtColor& color, s32& depth) const {
        if (!(color.rgba & 0xff000000)) {
            return false;
        }
        if (depth == DAT_0083997c) {
            depth = getDepth(pos, 1.0f);
        }
        if (depth < 0) {
            return false;
        }
        depth = MtMin(depth, DAT_00839978);
        return true;
    }

    // The sprite of the two above that are turned. The name is ours.
    void addSprite(bool tilted, f32 tiltX, f32 tiltY, const MtVector3& pos, f32 width, f32 height, nPrim::TexRect uv,
                   s16 angle, u32 param, const MtColor& color, const cPrimTagList::Tag::Head& head, s32 depth) {
        if (!sortDepth(pos, color, depth)) {
            return;
        }
        cPrimTagList::Tag::Head tagHead = head;
        tagHead.bits.mTexture = unk68;
        u32 base = 0;
        u32 index = 0;
        cPrimBuffer::Element* elements = mpBuffer->lock(2, &base, &index);
        if (!elements) {
            return;
        }
        memset(&elements[0], 0, sizeof(cPrimBuffer::Element));
        elements[0].head.unk16 = 10;
        if (tilted) {
            MtFloat3 tilt(tiltX, tiltY, 1.0f);
            memcpy(elements[0].head.mTilt, &tilt, sizeof(tilt));
        }
        cPrimBuffer::Element::Sprite& vertex = elements[1].sprite;
        MtVector3 world = pos + DAT_008be7a8->unkD18;
        vertex.setPosition(world);
        vertex.mColor = color.rgba;
        vertex.mU = uv.x;
        vertex.mV = uv.y;
        vertex.unk14 = param;
        vertex.mFlip = getFlip(tagHead);
        vertex.mAngle = angle;
        vertex.mWidth = static_cast<u32>(width);
        vertex.mHeight = static_cast<u32>(height);
        vertex.mTexSize = ((uv.w >> 3) << 8) + (uv.h >> 3);
        if (mpBuffer->FUN_001ca3a0(2) != cPrimBuffer::RESULT_OK) {
            return;
        }
        tagHead.bits4.unk4_22 = 0;
        add(tagHead, 4, depth, base, index);
    }

  public:
    // Adds the tag of the elements just written; unk0C and unk10 go to the tag as they are. The name is ours.
    void add(const cPrimTagList::Tag::Head& head, u32 kind, s32 depth, u32 base, u32 index, u32 unk0C = 2,
             u32 unk10 = 2) {
        cPrimTagList::Tag tag;
        cPrimTagList::Tag::Key key = { 0, 0, 0 };
        key.mDepth = depth;
        key.mType = unk5C;
        key.mPriority = unk60;
        tag.mKey = key;
        tag.unk0C = unk0C;
        tag.unk00 = head;
        tag.unk00.bits.mKind = kind;
        tag.unk10 = unk10;
        tag.unk14 = base;
        tag.unk18 = index;
        mpTagList->FUN_001f04cc(&tag);
    }

    cPrimTagList* mpTagList;
    cPrimBuffer* mpBuffer;
    Saved unk0C[6];
    u32 unk3C;       // the levels saved
    MtVector4 unk40; // probably the plane that depths are measured from
    u32 unk50;
    cPrimTexHandle::Key unk54; // of the texture the next primitives use
    u32 unk5C;
    u32 unk60; // probably what the primitives are grouped by: their owner's address
    s32 unk64;
    u32 unk68;
    u32 unk6C;
    u32 unk70;
    Block unk74;
    u32 unk90;
    bool unk94;
    char unk95[3];
    MtMatrix unk98; // the view matrix of what is drawn with
    char unkD8[0x80];
    Quad unk158;
    char unk168[0x80];
    Block1E8 unk1E8;
    cPrimTexHandle unk208;
    bool unk228;
    char unk229[0xf];
};

#endif
