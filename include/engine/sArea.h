#ifndef ENGINE_S_AREA_H
#define ENGINE_S_AREA_H

#include "engine/MtSingleton.h"
#include "engine/cArea.h"
#include "engine/cSystem.h"

// Loads the areas, which nest: it keeps the chain from the outermost to the current one. mpArea and mAreaPt are named
// by vf10; the other names are ours.
class sArea : public cSystem {
    MT_CLASS(sArea)

  public:
    // Unlike most singletons, the pointer is not volatile.
    static sArea* mpInstance;
    static sArea* getInstance() {
        return mpInstance;
    }

    // What is known of one area class, and its place in the tree of them.
    class AreaInfo : public MtObject {
        MT_CLASS(AreaInfo)

      public:
        AreaInfo();

        const char* mName;
        const MtDTI* mpDTI;
        AreaInfo* mpParent;
        AreaInfo* mpChild;
        AreaInfo* mpNext;
        AreaInfo* mpPrev;
    };

    sArea();
    virtual ~sArea();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();                 // unloads every area
    virtual void vf1C();                 // updates the areas and follows a request
    virtual void vf20();                 // arguments not known
    virtual void vf24();                 // arguments not known
    virtual void vf28();                 // probably reloads the areas
    virtual void vf2C(const MtDTI* dti); // probably requests an area

    void FUN_00607634(u32 num); // the setter vf10 gives for the length of mpArea
    u32 getAreaNum() const {
        return 8;
    }
    cArea* getArea(u32 no) const {
        return mpArea[no];
    }
    void setArea(cArea* pArea, u32 no);

    AreaInfo* FUN_00607638(const MtDTI* dti); // the entry for dti, added if there is none
    void FUN_006076f4(const MtDTI* dti);      // adds entries for every class deriving from dti
    void FUN_00607b7c(const MtDTI* dti);      // loads the area of dti and those around it

    AreaInfo mAreaInfo[512];
    u32 mAreaInfoNum;
    u32 mAreaPt; // how many areas are loaded
    const MtDTI* mpRequest;
    cArea* mpArea[8];
};

#endif
