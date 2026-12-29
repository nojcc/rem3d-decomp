#ifndef ENGINE_R_AIWAY_POINT_H
#define ENGINE_R_AIWAY_POINT_H

#include "engine/MtString.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"

// A set of way points and the links between them. The members that are declared as properties have the engine's
// names; the others are named after their offsets.
class rAIWayPoint : public cResource {
    MT_CLASS(rAIWayPoint)

    class Link : public MtObject {
        MT_CLASS(Link)

        MT_ARRAY_NEW
        MT_ARRAY_DELETE

        Link();
        virtual ~Link();
        virtual void vf10(MtPropertyList* list);

        u32 getAttribute(u32 i);
        void setAttribute(u32 attribute, u32 i);
        // The count getter and setter of the property mpAttribute.
        u32 FUN_001cc7a8();
        void FUN_001cc7b0(u32 num);

        u8 unk4; // set when mpAttribute is not the link's own
        u8 mNumberOfAttribute;
        u16 mID;
        f32 mCost;
        f32 mSize;
        f32 mHeight;
        u32* mpAttribute;
    };

    class Node : public MtObject {
        MT_CLASS(Node)

        Node() {
            mID = 0;
            mNumberOfAttribute = 0;
            mNumberOfLink = 0;
            mpAttribute = 0;
            mpLink = 0;
            mpGeometry = 0;
            mType = 0;
            mPos = DAT_008edab0;
            mNumberOfExpData = 0;
            mpExpData = 0;
            unk30 = 0;
        }
        virtual ~Node();
        virtual void vf10(MtPropertyList* list);

        u32 getExpData(u32 i);
        void setExpData(u32 data, u32 i);
        MtObject* getGeometry();
        void setGeometry(MtObject* geometry);
        u32 getAttribute(u32 i);
        void setAttribute(u32 attribute, u32 i);
        // The count getter and setter of each of the properties mpLink, mpExpData and mpAttribute.
        u32 FUN_001ccdbc();
        void FUN_001ccdc4(u32 num);
        u32 FUN_001cce7c();
        void FUN_001cce84(u32 num);
        u32 FUN_001ccefc();
        void FUN_001ccf04(u32 num);
        Link* getLink(u32 i);
        void setLink(Link* link, u32 i);

        u16 mID;
        u16 mNumberOfAttribute;
        u16 mNumberOfLink;
        u8 mType;
        u8 mNumberOfExpData;
        MtVector3 mPos;
        u32* mpAttribute;
        Link* mpLink;
        MtObject* mpGeometry;
        u32* mpExpData;
        u8 unk30; // set when mpAttribute and mpExpData are not the node's own
    };

    rAIWayPoint() {
        mAttr = 22;
        mCoreHeader.magic = 0x00594157; // "WAY"
        mCoreHeader.version = 32;
        mCoreHeader.expansion = 0;
        unk6C = 0;
        unk78 = 0;
        unk74 = 0;
        unk84 = 0;
        unk80 = 0;
        unk88 = 0;
        unk8C = 0;
        unk7C = 0;
    }
    virtual ~rAIWayPoint();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const;
    virtual bool vf2C(MtStream& stream);

    // mCoreHeader, in the engine's names.
    struct Header {
        u32 magic;
        u32 version;
        u32 expansion;
    };

    Header mCoreHeader;
    MtObject* unk6C;
    MtString unk70;
    u32 unk74; // the number of nodes
    Node** unk78;
    u32* unk7C; // the attributes and the additional data of all nodes and links, which point into it
    u32 unk80;
    u32 unk84;
    u32 unk88;
    u32 unk8C;
};

#endif
