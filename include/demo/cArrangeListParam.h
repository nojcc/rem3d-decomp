#ifndef DEMO_C_ARRANGE_LIST_PARAM_H
#define DEMO_C_ARRANGE_LIST_PARAM_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cResource.h"

namespace app {

// 32 bytes. The names of the members are ours, after the strings its property list uses, and so are the names of the
// functions.
class cArrangeListParam : public MtObject {
    MT_CLASS(cArrangeListParam)

    class cArrangeList : public MtObject {
        MT_CLASS(cArrangeList)

        cArrangeList() {
            mCharaName = "Empty";
            mCharaID = "Unknown";
            mListNo = -1;
            mDataNo = -1;
        }
        virtual ~cArrangeList();
        virtual void vf10(MtPropertyList* list);

        MtString mCharaName;
        MtString mCharaID;
        s32 mListNo;
        s32 mDataNo;
    };

    cArrangeListParam() : mArrangeList(false) {
        mpResource = 0;
        mResourcePath = "";
    }
    virtual ~cArrangeListParam() {
        if (mpResource) {
            mpResource->FUN_00697960();
            mpResource = 0;
        }
        mResourcePath = "";
        mArrangeList.deleteAll();
    }
    virtual void vf10(MtPropertyList* list);

    cResource* FUN_006debf4() const;             // the resource
    void FUN_003cd3a8(cResource* res);           // takes a resource and empties the list
    cArrangeList* FUN_006dec94(s32 index) const; // an entry of the list
    u32 FUN_006deca0() const;                    // the length of the list
    void FUN_003cd890(cArrangeList* entry, s32 index);
    void FUN_003cd8ac(u32 num);

    MtArray mArrangeList;
    cResource* mpResource;
    MtString mResourcePath;
};

} // namespace app

#endif
