#ifndef GAME_R_START_POSITION_H
#define GAME_R_START_POSITION_H

#include "engine/MtArray.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"

namespace mercs {

class rStartPosition : public cResource {
    MT_CLASS(rStartPosition)

    // One start: a position and an angle for each of two players. The names are from the property labels.
    class PointData : public MtObject {
        MT_CLASS(PointData)

        PointData() : unk30(false) {
            for (u32 i = 0; i < 2; i++) {
                mPosition[i] = DAT_008edab0;
                mAngle[i] = 0.0f;
            }
        }
        virtual ~PointData();
        virtual void vf10(MtPropertyList* list);

        MtVector3 mPosition[2];
        f32 mAngle[2];
        bool unk30;
    };

    rStartPosition() {
        mAttr = 22;
    }
    virtual ~rStartPosition();
    virtual void vf10(MtPropertyList* list);

    PointData* FUN_005d9ce4(u32 no); // the start of that number, or 0

    MtArray mPointArray;
};

} // namespace mercs

#endif
