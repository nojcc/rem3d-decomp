#ifndef GAME_C_ARRANGE_LIST_PARAM_H
#define GAME_C_ARRANGE_LIST_PARAM_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cResource.h"

namespace mercs {

// 32 bytes. The names of the members are ours, after the strings its property list uses.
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

    virtual ~cArrangeListParam();
    virtual void vf10(MtPropertyList* list);

    MtArray mArrangeList;
    cResource* mpResource;
    MtString mResourcePath;
};

} // namespace mercs

#endif
