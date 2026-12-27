#ifndef GAME_C_ARRANGE_LIST_PARAM_H
#define GAME_C_ARRANGE_LIST_PARAM_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cResource.h"

namespace mercs {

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

    cResource* FUN_006f4ee8() const;             // the resource
    void FUN_004aaf1c(cResource* res);           // takes a resource and empties the list
    cArrangeList* FUN_006f4f88(s32 index) const; // an entry of the list
    u32 FUN_006f4f94() const;                    // the length of the list
    void FUN_004ab404(cArrangeList* entry, s32 index);
    void FUN_004ab420(u32 num);

    MtArray mArrangeList;
    cResource* mpResource;
    MtString mResourcePath;
};

} // namespace mercs

#endif
