#ifndef ENGINE_R_AIPATH_BASE_H
#define ENGINE_R_AIPATH_BASE_H

#include "engine/MtString.h"
#include "engine/cResource.h"

class rAIPathBase : public cResource {
    MT_CLASS(rAIPathBase)

    class HierarchyArea : public MtObject {
        MT_CLASS(HierarchyArea)

        HierarchyArea() {
            mID = 0;
            mFirstIndex = 0;
            mLastIndex = 0;
            mpGeometryList = 0;
            mAttribute = 0;
            mParentID = -1;
            mpChild = 0;
            mpLink = 0;
            mNumberOfChild = 0;
            mNumberOfLink = 0;
            mNumberOfGeometry = 0;
        }
        virtual ~HierarchyArea();
        virtual void vf10(MtPropertyList* list);

        MtObject* FUN_001cb120(u32 index);
        void FUN_001cb138(MtObject* geometry, u32 index);
        u32 FUN_001cb5fc();
        void FUN_001cb604(u32 num);
        u32 FUN_001cb670();
        void FUN_001cb678(u32 num);
        u32 FUN_001cb6e4();
        void FUN_001cb6ec(u32 num);
        u32 FUN_001cb7b0(u32 index);
        void FUN_001cb7c8(u32 link, u32 index);
        u32 FUN_001cb7dc(u32 index);
        void FUN_001cb7f4(u32 child, u32 index);

        MtString mName;
        u8 mNumberOfGeometry;
        MtObject** mpGeometryList;
        u16 mID;
        u16 mFirstIndex;
        u16 mLastIndex;
        u32 mAttribute;
        s16 mParentID;
        u8* mpChild;
        u8 mNumberOfChild;
        u8* mpLink;
        u8 mNumberOfLink;
    };

    virtual void vf10(MtPropertyList* list);

    void FUN_001cb0c4(); // probably releases the areas
    u32 FUN_001cba20();
    void FUN_001cba28(u32 num);
    MtObject* FUN_001cc2fc(u32 index);
    void FUN_001cc314(MtObject* area, u32 index);

    HierarchyArea** mpHierarchyArea;
    u16 mNumberOfArea;
    u32 unk68;
};

#endif
