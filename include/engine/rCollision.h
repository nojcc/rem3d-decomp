#ifndef ENGINE_R_COLLISION_H
#define ENGINE_R_COLLISION_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/Unk0031b96c.h"
#include "engine/cBVHCollision.h"
#include "engine/cGridCollision.h"
#include "engine/cResource.h"
#include <string.h>

class MtGeometry;
class sCollision;
class Unk0014c964;

// A collision mesh: triangles in parts, with a tree or a grid over them. The names of the header's members are those
// of the property labels.
class rCollision : public cResource {
    MT_CLASS(rCollision)

    // The values of SpaceSplitType; the names are ours.
    enum { SPLIT_BVH = 0, SPLIT_BVH_2 = 1, SPLIT_GRID = 2 };
    // The entries of SpaceSplitType; the names are ours.
    enum { SPLIT_OF_PARTS = 0, SPLIT_OF_TRIANGLES = 1 };

    // What the file starts with. The names of the struct and of those below are ours.
    struct Header {
        u8 Id[4]; // "SBC"
        u32 Version;
        u32 SpaceSplitType[2];
        u16 PartsInfoNum;
        u16 MaterialNum;
        u32 LeafNum;
        u32 PolygonNum;
        u32 VertexNum;
        u32 ModifyNum;
        MtAABB BoundingAABB;
    };

    struct PartsInfo {
        MtAABB unk00; // the box around the part
        cBVHCollision* unk20;
        cGridCollision* unk24;
        Unk0031b96c* unk28;
        char unk2C[0x4];
        u16 unk30; // the number of entries at unk28
        char unk32[0x2];
        u32 unk34; // the first polygon
        char unk38[0x4];
        u32 unk3C; // the first vertex
        char unk40[0x4];
        u32 unk44;
    };

    struct Material {
        u32 unk00; // the attribute word
        u32 unk04[7];
    };

    struct Leaf {
        void copyTo(Leaf& dst) const {
            for (u32 i = 0; i < 2; i++) {
                dst.unk00[i] = unk00[i];
                dst.unk04[i] = unk04[i];
                dst.unk06[i] = unk06[i];
            }
            dst.unk08 = unk08;
        }

        u16 unk00[2];
        u8 unk04[2];
        u8 unk06[2];
        u16 unk08;
    };

    struct Polygon {
        // Everything but the normal.
        void copyTo(Polygon& dst) const {
            for (u32 i = 0; i < 3; i++) {
                dst.unk0C[i] = unk0C[i];
            }
            dst.unk12 = unk12;
            dst.unk14 = unk14;
            dst.unk18 = unk18;
            dst.unk1C = unk1C;
            for (u32 i = 0; i < 3; i++) {
                dst.unk18b[i] = unk18b[i];
            }
        }

        MtFloat3 unk00; // the normal
        u16 unk0C[3];   // the vertices, counted from the part's first
        u16 unk12;
        u32 unk14;
        union {
            u32 unk18;
            u8 unk18b[3];
        };
        u32 unk1C;
    };

    struct Vertex {
        MtFloat3 unk00;
        u32 unk0C;
    };

    rCollision() {
        mAttr = 22;
        memset(&mHeader, 0, sizeof(mHeader));
        unkB4 = 0;
        unkBC = 0;
        unkC0 = 0;
        unkC4 = 0;
        unkB8 = 0;
        unkA8 = 0;
        unkAC = 0;
        unkB0 = 0;
        unkC8 = 0;
    }
    virtual ~rCollision();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "sbc";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C();

    // One thread's share of a copy: a function to call for each of num entries from start.
    struct Job {
        const rCollision* unk00; // the mesh copied from
        const MtMatrix* unk04;   // what the copy is moved by
        u32 unk08;               // the first entry
        u32 unk0C;               // the number of entries
        void (rCollision::*unk10)(const rCollision& src, u32 no, const MtMatrix& mat);
    };

    // These copy the entry at no from src, moved by mat: a vertex, a polygon with its normal made again, and a leaf.
    void FUN_0013e9f0(const rCollision& src, u32 no, const MtMatrix& mat);
    void FUN_0013ea84(const rCollision& src, u32 no, const MtMatrix& mat);
    void FUN_00143e40(const rCollision& src, u32 no, const MtMatrix& mat);
    void FUN_0013f270(const Job& job);
    void FUN_0013f128(u32 num); // makes room for num parts
    void FUN_0013f2d4(u32 num); // makes room for num materials, keeping the old ones
    PartsInfo* FUN_0016b938(u32 no);
    Vertex* FUN_0016d768(u32 no); // the first vertex of the part at no
    // Gives func, a test of owner, the triangles of the part at index that shape reaches; true if one said so.
    typedef bool (sCollision::*TriangleFunc)(Unk0014c964& work, u32 index, u32 flag);
    bool FUN_00140400(u32 index, MtGeometry* shape, sCollision* owner, TriangleFunc func, Unk0014c964& work,
                      u32 thread);

    // These free the old array and make a cleared one, or for the vertices an unset one. The names are ours.
    void resizeLeaf(u32 num) {
        if (unkBC) {
            operator delete(unkBC);
            unkBC = 0;
        }
        if (num) {
            unkBC = allocArray<Leaf>(DTI, num);
            memset(unkBC, 0, num * sizeof(Leaf));
        }
        mHeader.LeafNum = num;
    }
    void resizePolygon(u32 num) {
        if (unkC0) {
            operator delete(unkC0);
            unkC0 = 0;
        }
        if (num) {
            unkC0 = allocArray<Polygon>(DTI, num);
            memset(unkC0, 0, num * sizeof(Polygon));
        }
        mHeader.PolygonNum = num;
    }
    void resizeVertex(u32 num) {
        if (unkC4) {
            operator delete(unkC4);
            unkC4 = 0;
        }
        if (num) {
            unkC4 = allocArray<Vertex>(DTI, num);
        }
        mHeader.VertexNum = num;
    }

    Header mHeader;
    cBVHCollision* unkA8;  // over the parts, for SPLIT_BVH
    cGridCollision* unkAC; // over the parts, for SPLIT_GRID
    Unk0031b96c* unkB0;    // one for each part, beside the grid
    PartsInfo* unkB4;      // mHeader.PartsInfoNum of them
    Material* unkB8;       // mHeader.MaterialNum of them
    Leaf* unkBC;           // mHeader.LeafNum of them
    Polygon* unkC0;        // mHeader.PolygonNum of them
    Vertex* unkC4;         // mHeader.VertexNum of them
    u8* unkC8;
};

#endif
