#ifndef ENGINE_C_PRIM_BUFFER_H
#define ENGINE_C_PRIM_BUFFER_H

#include "engine/MtVector.h"
#include "engine/cPrimObj.h"

// Probably a part of the vertex memory that primitives are written into.
class cPrimBuffer : public cPrimObj {
    MT_CLASS(cPrimBuffer)

    // One element of the memory, 32 bytes, in one of the forms the primitives write. The names are ours.
    union Element {
        // The element before the vertices of a primitive.
        struct Head {
            f32 mTilt[3]; // what a tilted sprite starts with
            char unk0C[0xa];
            u16 unk16;
            u16 mWidth;
            u16 mHeight;
            char unk1C[2];
            u8 unk1E;
            u8 unk1F;
        };

        // The vertex of a rectangle.
        struct Rect {
            f32 x, y, z;
            u32 mColor;
            u16 mU, mV;
            u16 unk14;
            char unk16[2];
            u16 mTexWidth;
            u16 mTexHeight;
            char unk1C[2];
            u8 unk1E;
            u8 mFlip;
        };

        // How the vertex of either kind of sprite starts.
        struct Point {
            void setPosition(const MtVector3& pos) {
                x = pos.x;
                y = pos.y;
                z = pos.z;
            }

            f32 x, y, z;
            u32 mColor;
            u16 mU, mV;
        };

        // The vertex of a sprite that is turned, one for the whole picture.
        struct Sprite : Point {
            u32 unk14 : 16;
            u32 mFlip : 16;
            u16 mAngle; // a full turn is 0x10000
            u16 mWidth;
            u16 mHeight;
            u16 mTexSize; // the picture's size in eighths, the width in the high byte
        };

        // The vertex of a sprite that is one point of the hardware's.
        struct PointSprite : Point {
            // The angle, in 0x1000 to a turn.
            void setAngle(f32 angle) {
                mAngle = static_cast<u32>(angle);
            }
            // The picture's size in eighths.
            void setTexSize(f32 width, f32 height) {
                mTexWidth = static_cast<u32>(width);
                mTexHeight = static_cast<u32>(height);
            }

            u32 unk14 : 16;
            char unk16[2];
            u16 mSize; // in 0x100 to a unit
            u16 mAngle;
            u8 mTexWidth;
            u8 mTexHeight;
            u8 mAspect; // in 0x10 to 1
            u8 mFlip;
        };

        Head head;
        Rect rect;
        PointSprite pointSprite;
        Sprite sprite;
    };

    enum Result {
        RESULT_OK = 0,
        RESULT_NOT_STARTED = 17, // probably
    };

    cPrimBuffer();
    virtual ~cPrimBuffer() {
    }
    virtual void vf10(MtPropertyList* list);

    // Room for num elements, or 0: where the buffer's block is and which element of it is the first go to base and
    // index. The elements are taken by FUN_001ca3a0. The name is ours.
    Element* lock(u32 num, u32* base, u32* index) {
        Element* elements = 0;
        if (!unk08 || unk0C < num) {
            FUN_001ca3ec(MtMax<u32>(num, 0x20000));
        }
        if (unk08) {
            *base = unk14;
            *index = unk10;
            elements = unk08;
            unk04 = num;
        }
        return elements;
    }

    void FUN_001ca380();           // probably: reset
    void FUN_001ca3ec(u32 num);    // probably: asks for num elements
    Result FUN_001ca3a0(u32 used); // probably: takes the elements last asked for

    u32 unk04;      // the elements asked for and not yet taken
    Element* unk08; // where the next ones go
    u32 unk0C;      // the elements left
    u32 unk10;      // the elements taken
    u32 unk14;
};

#endif
