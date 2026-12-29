#ifndef GAME_R_ENEMY_PARAM_H
#define GAME_R_ENEMY_PARAM_H

#include "engine/cResource.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"

#include <string.h>

namespace mercs {

class rEnemyParam : public cResource {
    MT_CLASS(rEnemyParam)

    // The names of the members are ours.
    class cParam : public MtObject {
        MT_CLASS(cParam)

        // The values, which the constructor clears as one block. The names of the type and of mValues are ours; the
        // unk members keep their offsets in cParam.
        struct Values {
            f32 mHP;
            f32 unk8; // special HP
            f32 mPartsHp[7];
            u32 mRank;
            f32 mParasResist[7];
            // Resistance to each kind of attack.
            f32 unk48; // handgun
            f32 unk4C; // shotgun
            f32 unk50; // sniper rifle
            f32 unk54; // machine gun
            f32 unk58; // magnum
            f32 unk5C; // assault rifle
            f32 unk60; // individual guns
            f32 unk64; // grenade
            f32 unk68; // "Milly", probably a weapon
            f32 unk6C; // explosion
            f32 unk70; // fire
            f32 unk74; // flash
            f32 unk78; // electricity
            f32 unk7C; // acid
            f32 unk80; // ice
            f32 unk84; // CQC
            f32 unk88; // traps
            f32 mEmAtk[2];
        };

        cParam() {
            memset(&mValues, 0, sizeof(mValues));
        }
        virtual void vf10(MtPropertyList* list);

        Values mValues;
    };

    rEnemyParam();
    virtual ~rEnemyParam();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const;
    virtual bool vf2C(MtStream& stream);

    s32 magic;
    u32 num;
    MtArray data;
    char unk7C[4];
};

} // namespace mercs

#endif
