#ifndef ENGINE_MT_PROPERTY_LIST_H
#define ENGINE_MT_PROPERTY_LIST_H

#include "engine/MtColor.h"
#include "engine/MtEaseCurve.h"
#include "engine/MtCapsule.h"
#include "engine/MtCylinder.h"
#include "engine/MtFloat2.h"
#include "engine/MtHermiteCurve.h"
#include "engine/MtMatrix.h"
#include "engine/MtOBB.h"
#include "engine/MtObject.h"
#include "engine/MtQuaternion.h"
#include "engine/MtRect.h"
#include "engine/MtSphere.h"
#include "engine/MtString.h"
#include "engine/MtVector.h"

class cResource;
struct MtAABB4;
struct MtPlane;
struct MtPlaneXZ;
struct MtRay;
struct MtTriangle;
struct MtSphere;
struct MtCapsule;
struct MtCylinder;
struct MtLineSegment;
struct MtOBB;
struct MtMatrix;

// The type of the attributes that follow a setter of type Set. An integer has none, so that it is not taken for a
// setter: it is the attributes of a getter alone.
template <class Set> struct MtPropertySetter {
    typedef u16 Attr;
};

template <> struct MtPropertySetter<int> {};

// One property of an object: either a member at mpData, or functions that read and write the value. The names of the
// members, the unions' among them, are ours.
class MtProperty {
  public:
    // Named after the table of type names at 0x8be5e8, which these numbers index.
    enum Type {
        TYPE_CLASS = 0x01,
        TYPE_CLASS_REF = 0x02,
        TYPE_BOOL = 0x03,
        TYPE_U8 = 0x04,
        TYPE_U16 = 0x05,
        TYPE_U32 = 0x06,
        TYPE_S8 = 0x08,
        TYPE_S16 = 0x09,
        TYPE_U64 = 0x07,
        TYPE_S32 = 0x0a,
        TYPE_S64 = 0x0b,
        TYPE_F32 = 0x0c,
        TYPE_STRING = 0x0e,
        TYPE_COLOR = 0x0f,
        TYPE_POINT = 0x10,
        TYPE_SIZE = 0x11,
        TYPE_RECT = 0x12,
        TYPE_MATRIX = 0x13,
        TYPE_VECTOR3 = 0x14,
        TYPE_VECTOR4 = 0x15,
        TYPE_QUATERNION = 0x16,
        TYPE_EVENT = 0x18,
        TYPE_GROUP = 0x19,
        TYPE_PAGE_BEGIN = 0x1a,
        TYPE_PAGE_END = 0x1b,
        TYPE_EVENT32 = 0x1c, // an event that passes a number
        TYPE_GROUP_END = 0x1f,
        TYPE_CSTRING = 0x20,
        TYPE_FLOAT2 = 0x22,
        TYPE_FLOAT3 = 0x23,
        TYPE_EASE_CURVE = 0x28,
        TYPE_LINESEGMENT = 0x2a,
        TYPE_RAY = 0x2b,
        TYPE_PLANE = 0x2c,
        TYPE_SPHERE = 0x2d,
        TYPE_CAPSULE = 0x2e,
        TYPE_AABB = 0x2f,
        TYPE_OBB = 0x30,
        TYPE_CYLINDER = 0x31,
        TYPE_TRIANGLE = 0x32,
        TYPE_RANGEF = 0x37,
        TYPE_HERMITE_CURVE = 0x39,
        TYPE_AABB4 = 0x3d,
        TYPE_VECTOR2 = 0x40,
        TYPE_PLANE_XZ = 0x45,
        TYPE_SEPARATOR = 0x46, // past the end of the table; a guess
        TYPE_RESOURCE = 0x80   // plus the kind of resource; a guess
    };
    // A bit whose meaning the executable does not show is named after its value.
    enum Attr {
        ATTR_READ_ONLY = 0x01, // a guess
        ATTR_GROUP = 0x02,     // on the entries that open and close a group, and some members; a guess
        ATTR_4 = 0x04,
        ATTR_BUTTON = 0x08, // a guess
        ATTR_10 = 0x10,
        ATTR_ARRAY = 0x20,    // a guess
        ATTR_ACCESSOR = 0x80, // a guess
        ATTR_100 = 0x100,
        ATTR_200 = 0x200,
        ATTR_400 = 0x400,
        ATTR_800 = 0x800,
        ATTR_2000 = 0x2000
    };
    typedef void (MtObject::*Func)();
    typedef void (MtObject::*Event32)(u32);
    typedef cResource* (MtObject::*GetResource)() const;
    typedef void (MtObject::*SetResource)(cResource*);

    // Every constructor takes the object first. A member's constructor also takes the length of an array, else 0.
    // Keep the order of those of the members: their constants are laid out in it, and the original's tables fix it.
    MtProperty()
        : mName(""), mType(0), mAttr(0), mpOwner(0), mpData(0), mCount(0), mSet(0), mSetCount(0), mIndex(0), mpNext(0),
          mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtObject& data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_CLASS), mAttr(attr), mpOwner(owner), mpData(&data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtObject** data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_CLASS_REF), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, bool* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_BOOL), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, u8* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_U8), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, u16* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_U16), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, u32* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_U32), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, u64* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_U64), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, s8* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_S8), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, s16* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_S16), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, s32* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_S32), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, s64* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_S64), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, f32* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_F32), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtString* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_STRING), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtColor* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_COLOR), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtPoint* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_POINT), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtSize* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_SIZE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtRect* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_RECT), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtVector2* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_VECTOR2), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtVector3* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_VECTOR3), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtVector4* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_VECTOR4), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtHermiteCurve* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_HERMITE_CURVE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtFloat2* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_FLOAT2), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtFloat3* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_FLOAT3), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtMatrix* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_MATRIX), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtQuaternion* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_QUATERNION), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtEaseCurve* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_EASE_CURVE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtLineSegment* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_LINESEGMENT), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtRay* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_RAY), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtPlane* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_PLANE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtAABB* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_AABB), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // An event: a function to call, with no value.
    MtProperty(MtObject* owner, const char* name, Func func, u16 attr = 0)
        : mName(name), mType(TYPE_EVENT), mAttr(attr), mpOwner(owner), mGet(func), mCount(0), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    // An event that passes value to func.
    MtProperty(MtObject* owner, const char* name, Event32 func, u16 attr, u32 value)
        : mName(name), mType(TYPE_EVENT32), mAttr(attr | ATTR_GROUP | ATTR_BUTTON), mpOwner(owner),
          mGet(reinterpret_cast<Func>(func)), mCount(value), mSet(0), mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtOBB* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_OBB), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtSphere* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_SPHERE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtCapsule* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_CAPSULE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtCylinder* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_CYLINDER), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtTriangle* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_TRIANGLE), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtAABB4* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_AABB4), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, MtPlaneXZ* data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_PLANE_XZ), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // The start or end of a group.
    MtProperty(MtObject* owner, const char* name, Type type, u16 attr = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_GROUP), mpOwner(owner), mpData(0), mSet(0), mSetCount(0),
          mIndex(0), mpNext(0), mpPrev(0) {
    }
    MtProperty(MtObject* owner, const char* name, const char** data, u16 attr = 0, u32 count = 0)
        : mName(name), mType(TYPE_CSTRING), mAttr(attr), mpOwner(owner), mpData(data), mCount(count), mSet(0),
          mSetCount(0), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // A resource of the named class behind a getter and a setter. Not inline.
    MtProperty(MtObject* owner, const char* name, const char* typeName, Func get, Func set, u16 attr = 0,
               Func getCount = 0, Func setCount = 0);
    // A resource of the named class. Not inline.
    MtProperty(MtObject* owner, const char* name, const char* typeName, void* data, u16 attr, u32 count);
    // A resource of the named class behind accessors. Not inline.
    MtProperty(MtObject* owner, const char* name, const char* typeName, GetResource get, SetResource set, u16 attr = 0,
               Func getCount = 0, Func setCount = 0);
    // A value behind a getter alone. With attributes, a call names the missing setter so they are not taken for one.
    template <class R, class C>
    MtProperty(MtObject* owner, const char* name, Type type, R (C::*get)() const, u16 attr = 0, Func set = 0,
               Func getCount = 0, Func setCount = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR), mpOwner(owner), mGet(reinterpret_cast<Func>(get)),
          mGetCount(getCount), mSet(set), mSetCount(setCount), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // The same for a getter that is not const, which is given with its attributes.
    template <class R, class C>
    MtProperty(MtObject* owner, const char* name, Type type, R (C::*get)(), u16 attr, Func set = 0, Func getCount = 0,
               Func setCount = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR), mpOwner(owner), mGet(reinterpret_cast<Func>(get)),
          mGetCount(getCount), mSet(set), mSetCount(setCount), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // A value behind a getter, with its attributes written before the function in place of a setter.
    template <class R, class C, class Set>
    MtProperty(MtObject* owner, const char* name, Type type, R (C::*get)() const, u16 attr, Set set, Func getCount = 0,
               Func setCount = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR), mpOwner(owner), mGet(reinterpret_cast<Func>(get)),
          mGetCount(getCount), mSet(reinterpret_cast<Func>(set)), mSetCount(setCount), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // A value behind a getter and a setter.
    template <class Get, class Set>
    MtProperty(MtObject* owner, const char* name, Type type, Get get, Set set,
               typename MtPropertySetter<Set>::Attr attr = 0, Func getCount = 0, Func setCount = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR), mpOwner(owner), mGet(reinterpret_cast<Func>(get)),
          mGetCount(getCount), mSet(reinterpret_cast<Func>(set)), mSetCount(setCount), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // A setter that says whether it took the value.
    template <class Get, class C, class V>
    MtProperty(MtObject* owner, const char* name, Type type, Get get, bool (C::*set)(V), u16 attr = 0,
               Func getCount = 0, Func setCount = 0)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR), mpOwner(owner), mGet(reinterpret_cast<Func>(get)),
          mGetCount(getCount), mSet(reinterpret_cast<Func>(set)), mSetCount(setCount), mIndex(0), mpNext(0), mpPrev(0) {
    }
    // An array behind accessors that take an index, and two for its length.
    template <class Get, class Set, class GetCount, class SetCount>
    MtProperty(MtObject* owner, const char* name, Type type, Get get, Set set, u16 attr, GetCount getCount,
               SetCount setCount)
        : mName(name), mType(type), mAttr(attr | ATTR_ACCESSOR | ATTR_ARRAY), mpOwner(owner),
          mGet(reinterpret_cast<Func>(get)), mGetCount(reinterpret_cast<Func>(getCount)),
          mSet(reinterpret_cast<Func>(set)), mSetCount(reinterpret_cast<Func>(setCount)), mIndex(0), mpNext(0),
          mpPrev(0) {
    }
    // Such an array that is listed as a group. No attributes are given.
    template <class Get, class Set, class GetCount, class SetCount>
    MtProperty(MtObject* owner, const char* name, Type type, Get get, Set set, GetCount getCount, SetCount setCount)
        : mName(name), mType(type), mAttr(ATTR_ACCESSOR | ATTR_ARRAY | ATTR_GROUP), mpOwner(owner),
          mGet(reinterpret_cast<Func>(get)), mGetCount(reinterpret_cast<Func>(getCount)),
          mSet(reinterpret_cast<Func>(set)), mSetCount(reinterpret_cast<Func>(setCount)), mIndex(0), mpNext(0),
          mpPrev(0) {
    }

    MtObject* FUN_006b3da4() const;              // Probably the value of an object
    void FUN_00127f44(const MtProperty& source); // Probably takes source's value
    void FUN_0012c5b4(MtObject* value);          // Probably sets it
    u32 FUN_006b3f4c() const;                    // Probably the length of an array

    const char* mName;
    u16 mType;
    u16 mAttr;
    MtObject* mpOwner;
    union {
        void* mpData;
        Func mGet;
    };
    union {
        u32 mCount;
        Func mGetCount;
    };
    Func mSet;
    Func mSetCount;
    u32 mIndex;
    MtProperty* mpNext;
    MtProperty* mpPrev;
};

// An entry of the table of the engine's types past the basic ones.
class Unk0012c920 {
  public:
    virtual ~Unk0012c920();
    virtual const char* vf08() const; // its name
};
// The entry for a property type of 0x80 or more, else null.
Unk0012c920* FUN_0012c920(u32 type);

// The properties a class declares. The names of the members are ours.
class MtPropertyList : public MtObject {
    MT_CLASS(MtPropertyList)

    MtPropertyList();
    virtual ~MtPropertyList();

    MtProperty* FUN_00222d9c();                       // takes a property from the pool
    void FUN_00223058();                              // probably gives the entries back to the pool
    MtProperty* FUN_006c34a8(const char* name) const; // finds one by name
    // Finds the newest entry of that type and name.
    MtProperty* FUN_006c344c(u32 type, const char* name) const;
    // Puts copies of the entries of other, in their order, before the entry given; at the end without one.
    void FUN_002231ec(const MtPropertyList& other, MtProperty* before);
    // Puts a copy of prop before the entry given, and takes an entry out.
    void FUN_00223160(const MtProperty& prop, MtProperty* before);
    void FUN_002232e4(MtProperty* prop);
    MtProperty* FUN_006c353c() const; // Probably the oldest entry
    // Adds a copy of prop at the end of the list: mpElement is the newest entry, mpPrev leads to older ones and
    // mpNext back to newer ones.
    void FUN_002234b8(const MtProperty& prop) {
        MtProperty* p = FUN_00222d9c();
        *p = prop;
        p->mpNext = 0;
        p->mpPrev = 0;
        if (mpElement) {
            mpElement->mpNext = p;
            p->mpPrev = mpElement;
        }
        mpElement = p;
    }

    MtProperty* mpElement;
};

#endif
