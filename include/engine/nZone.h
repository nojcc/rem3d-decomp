#ifndef ENGINE_N_ZONE_H
#define ENGINE_N_ZONE_H

#include "engine/MtCapsule.h"
#include "engine/MtCylinder.h"
#include "engine/MtLineSegment.h"
#include "engine/MtOBB.h"
#include "engine/MtObject.h"
#include "engine/MtSphere.h"
#include "engine/MtVector.h"

namespace nZone {

// Probably the base of the shapes of a zone.
class ShapeInfoBase : public MtObject {
    MT_CLASS(ShapeInfoBase)

    ShapeInfoBase();
    virtual ~ShapeInfoBase();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other); // copies the shape
    virtual void vf1C();                           // removed from every vtable in the image
    virtual u32 vf20() const;                      // probably the kind of shape
    virtual bool vf24(const MtVector3& pos) const; // whether the position is inside
    virtual void vf28();                           // removed from every vtable in the image
    virtual void vf2C();                           // removed from every vtable in the image
    virtual void vf30();                           // removed from every vtable in the image
    virtual MtVector3 vf34() const;                // the center
    virtual void vf38(const MtVector3& pos);       // moves the center
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();

    // Sets the decay, kept from 0.1 to 1.
    void FUN_006044d8(f32 decay);

    f32 mDecay;
};

// A prism: a quadrilateral seen from above, from one height up to another.
class ShapeInfoArea : public ShapeInfoBase {
    MT_CLASS(ShapeInfoArea)

    ShapeInfoArea();
    virtual ~ShapeInfoArea();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    // The getters and setters of the properties.
    MtVector3 getVertex(u32 index) const;
    void setVertex(const MtVector3& pos, u32 index);
    u32 FUN_007174e0() const;
    void FUN_00603e70(u32 count);
    f32 getBottom() const;
    void setBottom(f32 bottom);

    MtVector3 FUN_00717418() const;                // what vf34 returns
    bool FUN_007175c8(const MtVector3& pos) const; // whether the position is inside, seen from above

    f32 mBottom;
    f32 mHeight;
    MtVector3 mVertex[4];
};

// An axis-aligned box. Its corners are the properties "v000" to "v111", whose digits say for z, y and x whether
// the least or the greatest value is meant.
class ShapeInfoAABB : public ShapeInfoBase {
    MT_CLASS(ShapeInfoAABB)

    // The bits of a corner: which value of each axis it takes.
    enum Corner { MIN_X = 1, MAX_X = 2, MIN_Y = 4, MAX_Y = 8, MIN_Z = 16, MAX_Z = 32 };

    ShapeInfoAABB();
    virtual ~ShapeInfoAABB();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    // The getters and setters of the corners, and what they call.
    MtVector3 FUN_0071714c() const;
    MtVector3 FUN_00717154() const;
    MtVector3 FUN_0071715c() const;
    MtVector3 FUN_00717164() const;
    MtVector3 FUN_0071716c() const;
    MtVector3 FUN_00717174() const;
    MtVector3 FUN_0071717c() const;
    MtVector3 FUN_007172a8() const;
    MtVector3 FUN_007172b0(u32 corner) const;
    void FUN_006036ec(const MtVector3& pos);
    void FUN_006036f4(const MtVector3& pos);
    void FUN_006036fc(const MtVector3& pos);
    void FUN_00603704(const MtVector3& pos);
    void FUN_0060370c(const MtVector3& pos);
    void FUN_00603714(const MtVector3& pos);
    void FUN_0060371c(const MtVector3& pos);
    void FUN_00603cec(const MtVector3& pos);
    void FUN_00603cf4(const MtVector3& pos, u32 corner);

    MtAABB mAABB;
};

// A box at any angle.
class ShapeInfoOBB : public ShapeInfoBase {
    MT_CLASS(ShapeInfoOBB)

    ShapeInfoOBB();
    virtual ~ShapeInfoOBB();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    // The getter and the setter of the property "Height".
    f32 getHeight() const;
    void setHeight(f32 height);

    MtOBB mOBB;
    f32 mDecayY; // mDecay is the one along x when the extended decay is on
    f32 mDecayZ;
    bool mIsEnableExtendedDecay;
};

// A sphere.
class ShapeInfoSphere : public ShapeInfoBase {
    MT_CLASS(ShapeInfoSphere)

    ShapeInfoSphere();
    virtual ~ShapeInfoSphere();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    MtSphere mSphere;
};

// A capsule.
class ShapeInfoCapsule : public ShapeInfoBase {
    MT_CLASS(ShapeInfoCapsule)

    ShapeInfoCapsule();
    virtual ~ShapeInfoCapsule();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    MtCapsule mCapsule;
};

// A cylinder.
class ShapeInfoCylinder : public ShapeInfoBase {
    MT_CLASS(ShapeInfoCylinder)

    ShapeInfoCylinder();
    virtual ~ShapeInfoCylinder();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    MtCylinder mCylinder;
};

// A cone standing on its position, its radius given at the foot and at the top.
class ShapeInfoCone : public ShapeInfoBase {
    MT_CLASS(ShapeInfoCone)

    ShapeInfoCone();
    virtual ~ShapeInfoCone();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    f32 getHeight() const;
    void setHeight(f32 height);

    f32 mHeight;
    f32 mTopRadius;
    MtVector3 mPos;
    f32 mBottomRadius;
};

// A single point.
class ShapeInfoPoint : public ShapeInfoBase {
    MT_CLASS(ShapeInfoPoint)

    ShapeInfoPoint();
    virtual ~ShapeInfoPoint();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    MtVector3 mPos;
};

// A line segment.
class ShapeInfoLine : public ShapeInfoBase {
    MT_CLASS(ShapeInfoLine)

    ShapeInfoLine();
    virtual ~ShapeInfoLine();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    MtLineSegment mLineSegment;
};

// A flat four-cornered panel.
class ShapeInfoPanel : public ShapeInfoBase {
    MT_CLASS(ShapeInfoPanel)

    ShapeInfoPanel();
    virtual ~ShapeInfoPanel();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18(const ShapeInfoBase& other);
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
    virtual void vf38(const MtVector3& pos);

    // Moves every corner to the next one's place.
    void FUN_00605374();

    MtVector3 mVertex[4];
};

// Everywhere: every position is inside.
class ShapeInfoGlobal : public ShapeInfoBase {
    MT_CLASS(ShapeInfoGlobal)

    ShapeInfoGlobal();
    virtual ~ShapeInfoGlobal();
    virtual u32 vf20() const;
    virtual bool vf24(const MtVector3& pos) const;
    virtual MtVector3 vf34() const;
};

// A zone's shape, held by pointer so that it can be of any kind.
class cZoneShape : public MtObject {
    MT_CLASS(cZoneShape)

    cZoneShape() : mpShapeInfo(new ShapeInfoBase) {
    }
    virtual ~cZoneShape();
    virtual void vf10(MtPropertyList* list); // not written yet

    ShapeInfoBase* mpShapeInfo;
};

// A grid over the zones, each cell of which lists the layout entries that reach into it.
class Grid : public MtObject {
    MT_CLASS(Grid)

    // The names of the members are ours.
    class Cell : public MtObject {
        MT_CLASS(Cell)

        Cell() : mpLayoutIDList(0), mLayoutIDNum(0) {
        }
        virtual ~Cell();
        virtual void vf10(MtPropertyList* list); // not written yet

        // Copies the other cell's list. No address: the compiler puts it inline.
        Cell& operator=(const Cell& other) {
            FUN_00606c38(other.mLayoutIDNum);
            for (u32 i = 0; i < mLayoutIDNum; ++i) {
                mpLayoutIDList[i] = other.mpLayoutIDList[i];
            }
            return *this;
        }
        // Frees the list. The name is ours.
        void clear() {
            if (mpLayoutIDList) {
                DTI.getAllocator()->memFree(mpLayoutIDList);
                mpLayoutIDList = 0;
                mLayoutIDNum = 0;
            }
        }
        s32 getLayoutIDList(u32 index) const;
        void setLayoutIDList(s32 id, u32 index);
        u32 FUN_007183cc() const; // the count getter of the property mLayoutIDList
        // Its count setter: makes a list of num empty places.
        void FUN_00606c38(u32 num);

        s32* mpLayoutIDList;
        u32 mLayoutIDNum;
    };

    Grid();
    virtual ~Grid();
    Grid& operator=(const Grid& other);
    // Probably empties every cell.
    void FUN_00606a2c();
    // Probably the cell over the position, or null when the grid does not cover it.
    const Cell* FUN_007182fc(const MtVector3& pos) const;
    virtual void vf10(MtPropertyList* list); // not written yet

    u32 getCellNum() const {
        return sizeof(mCell) / sizeof(mCell[0]);
    } // the name is ours

    MtVector3 mMinGridPos;
    MtVector3 mMaxGridPos;
    Cell mCell[1024];
};

} // namespace nZone

#endif
