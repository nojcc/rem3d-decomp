#include "engine/rCollision.h"
#include "engine/MtMath.h"
#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/MtTriangle.h"
#include "engine/Unk001de250.h"

rCollision::MyDTI rCollision::DTI("rCollision", dtiOf<cResource>(), sizeof(rCollision), 0, 0);

MT_NEW_INSTANCE(rCollision)

#ifdef NON_MATCHING
// 0013e9f0. The original loads the matrix and the source vertex in another order, with other registers.
void rCollision::FUN_0013e9f0(const rCollision& src, u32 no, const MtMatrix& mat) {
    const Vertex& from = src.unkC4[no];
    f32 x = from.unk00.x, y = from.unk00.y, z = from.unk00.z;
    MtVector3 pos(mat.v[3].x + mat.v[0].x * x + (mat.v[1].x * y + mat.v[2].x * z),
                  mat.v[3].y + mat.v[0].y * x + (mat.v[1].y * y + mat.v[2].y * z),
                  mat.v[3].z + mat.v[0].z * x + (mat.v[1].z * y + mat.v[2].z * z));
    Vertex& dst = unkC4[no];
    dst.unk00 = pos;
    dst.unk0C = from.unk0C;
}
#endif

#ifdef NON_MATCHING
// 0013ea84. The size is the original's. The registers differ, and the order in which the part is read and
// the cross product is worked out.
void rCollision::FUN_0013ea84(const rCollision& src, u32 no, const MtMatrix&) {
    Polygon& dst = unkC0[no];
    src.unkC0[no].copyTo(dst);

    MtTriangle triangle;
    u32 part = 0;
    for (u32 i = 0; i < mHeader.PartsInfoNum; i++) {
        part = mHeader.PartsInfoNum - i - 1;
        if (unkB4[part].unk34 < no) {
            break;
        }
    }
    u32 local = no - unkB4[part].unk34;
    const Polygon* polygons = unkC0 + unkB4[part].unk34;
    const Vertex* vertices = unkC4 + unkB4[part].unk3C;
    const Polygon& polygon = polygons[local];
    triangle.p0 = vertices[polygon.unk0C[0]].unk00;
    triangle.p1 = vertices[polygon.unk0C[1]].unk00;
    triangle.p2 = vertices[polygon.unk0C[2]].unk00;

    MtVector3 normal = MtCross(triangle.p1 - triangle.p0, triangle.p2 - triangle.p0);
    f32 length = normal.length();
    if (length >= FLT_EPSILON) {
        normal *= 1.0f / length;
        dst.unk00 = normal;
    }
}
#endif

#ifdef NON_MATCHING
// 0013ec5c. The original's constant data for this file begins with the member pointers of a function that the
// executable no longer has, so every offset into it here is 40 bytes short.
void rCollision::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(
        MtProperty(this, "mHeader.Id", mHeader.Id, MtProperty::ATTR_ARRAY | MtProperty::ATTR_READ_ONLY, 4));
    list->FUN_002234b8(MtProperty(this, "mHeader.Version", &mHeader.Version, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "SpaceSplitType[Parts]", &mHeader.SpaceSplitType[SPLIT_OF_PARTS], MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "SpaceSplitType[Triangle]", &mHeader.SpaceSplitType[SPLIT_OF_TRIANGLES],
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Data Num", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "PartsInfoNum", &mHeader.PartsInfoNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "MaterialNum", &mHeader.MaterialNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "PolygonNum", &mHeader.PolygonNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "VertexNum", &mHeader.VertexNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "LeafNum", &mHeader.LeafNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "ModifyNum", &mHeader.ModifyNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "BoundingAABB", &mHeader.BoundingAABB, MtProperty::ATTR_READ_ONLY));
}
#endif

void rCollision::FUN_0013f128(u32 num) {
    for (u32 i = 0; i < mHeader.PartsInfoNum; i++) {
        if (unkB4[i].unk20) {
            delete unkB4[i].unk20;
            unkB4[i].unk20 = 0;
        }
        if (unkB4[i].unk24) {
            delete unkB4[i].unk24;
            unkB4[i].unk24 = 0;
        }
        if (unkB4[i].unk28) {
            delete[] unkB4[i].unk28;
            unkB4[i].unk28 = 0;
        }
    }
    if (unkB4) {
        operator delete(unkB4);
        unkB4 = 0;
    }
    if (num) {
        unkB4 = allocArray<PartsInfo>(DTI, num);
        memset(unkB4, 0, num * sizeof(PartsInfo));
    }
    mHeader.PartsInfoNum = num;
}

#ifdef NON_MATCHING
// 0013f270. The original keeps the job's fields in other registers.
void rCollision::FUN_0013f270(const Job& job) {
    u32 start = job.unk08;
    u32 end = start + job.unk0C;
    for (u32 i = 0; i < end - start; i++) {
        (this->*job.unk10)(*job.unk00, start + i, *job.unk04);
    }
}
#endif

void rCollision::FUN_0013f2d4(u32 num) {
    Material* materials = 0;
    if (num) {
        materials = allocArray<Material>(DTI, num);
        if (materials && unkB8) {
            memcpy(materials, unkB8, MtMin<u16>(num, mHeader.MaterialNum) * sizeof(Material));
        }
    }
    if (unkB8) {
        operator delete(unkB8);
        unkB8 = 0;
    }
    unkB8 = materials;
    mHeader.MaterialNum = num;
}

#ifdef NON_MATCHING
// 001436d4. The original calls FUN_0013f2d4 and keeps result in a register; here the function goes inline.
bool rCollision::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    vf3C();
    Header header;
    reader.FUN_001ddd30(&header, sizeof(header));
    bool result = false;
    if (header.Id[0] == 'S' && header.Id[1] == 'B' && header.Id[2] == 'C' && header.Version == 0x77cf8df8) {
        FUN_0013f128(header.PartsInfoNum);
        reader.FUN_001ddd30(unkB4, header.PartsInfoNum * sizeof(PartsInfo));
        for (u32 i = 0; i < header.PartsInfoNum; i++) {
            unkB4[i].unk20 = 0;
            unkB4[i].unk24 = 0;
            unkB4[i].unk28 = 0;
        }
        resizeLeaf(header.LeafNum);
        reader.FUN_001ddd30(unkBC, header.LeafNum * sizeof(Leaf));
        resizePolygon(header.PolygonNum);
        reader.FUN_001ddd30(unkC0, header.PolygonNum * sizeof(Polygon));
        resizeVertex(header.VertexNum);
        reader.FUN_001ddd30(unkC4, header.VertexNum * sizeof(Vertex));
        FUN_0013f2d4(header.MaterialNum);
        reader.FUN_001ddd30(unkB8, header.MaterialNum * sizeof(Material));
        for (u32 i = 0; i < header.MaterialNum; i++) {
            if (unkB8[i].unk00 != 0x3fffffff) {
                unkB8[i].unk00 ^= 0xffc0;
            }
        }

        bool loaded = true;
        for (u32 i = 0; i < header.PartsInfoNum; i++) {
            switch (header.SpaceSplitType[SPLIT_OF_TRIANGLES]) {
                case SPLIT_BVH:
                case SPLIT_BVH_2:
                    unkB4[i].unk20 = new (16) cBVHCollision;
                    if (!unkB4[i].unk20->FUN_002054d8(reader)) {
                        loaded = false;
                    }
                    break;
                case SPLIT_GRID:
                    unkB4[i].unk24 = new (16) cGridCollision;
                    if (!unkB4[i].unk24->FUN_0022e738(reader)) {
                        loaded = false;
                        break;
                    }
                    u32 num = unkB4[i].unk30;
                    unkB4[i].unk28 = new Unk0031b96c[num];
                    for (u32 j = 0; j < num; j++) {
                        unkB4[i].unk28[j].FUN_0031b96c(reader);
                    }
                    break;
            }
            if (!loaded) {
                break;
            }
        }

        if (loaded) {
            switch (header.SpaceSplitType[SPLIT_OF_PARTS]) {
                case SPLIT_BVH:
                case SPLIT_BVH_2:
                    if (unkA8) {
                        delete unkA8;
                        unkA8 = 0;
                    }
                    unkA8 = new (16) cBVHCollision;
                    if (!unkA8->FUN_002054d8(reader)) {
                        loaded = false;
                    }
                    break;
                case SPLIT_GRID:
                    if (unkAC) {
                        delete unkAC;
                        unkAC = 0;
                    }
                    unkAC = new (16) cGridCollision;
                    if (!unkAC->FUN_0022e738(reader)) {
                        loaded = false;
                        break;
                    }
                    u32 num = mHeader.PartsInfoNum;
                    unkB0 = new Unk0031b96c[num];
                    for (u32 j = 0; j < num; j++) {
                        unkB0[j].FUN_0031b96c(reader);
                    }
                    break;
            }
        }
        if (!loaded) {
            vf3C();
        } else {
            mHeader = header;
            result = true;
        }
    }
    return result;
}
#endif

rCollision::~rCollision() {
    vf3C();
}

#ifdef NON_MATCHING
// 00143cfc. The original calls FUN_0013f2d4; here the function goes inline.
void rCollision::vf3C() {
    FUN_0013f128(0);
    resizeLeaf(0);
    resizePolygon(0);
    resizeVertex(0);
    FUN_0013f2d4(0);
    if (unkA8) {
        delete unkA8;
        unkA8 = 0;
    }
    if (unkAC) {
        delete unkAC;
        unkAC = 0;
    }
    if (unkB0) {
        delete[] unkB0;
        unkB0 = 0;
    }
    if (unkC8) {
        operator delete(unkC8);
        unkC8 = 0;
    }
}
#endif

void rCollision::FUN_00143e40(const rCollision& src, u32 no, const MtMatrix&) {
    src.unkBC[no].copyTo(unkBC[no]);
}

rCollision::PartsInfo* rCollision::FUN_0016b938(u32 no) {
    return &unkB4[no];
}

rCollision::Vertex* rCollision::FUN_0016d768(u32 no) {
    PartsInfo& part = unkB4[no];
    return unkC4 + part.unk3C;
}
