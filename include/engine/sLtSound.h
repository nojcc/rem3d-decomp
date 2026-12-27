#ifndef ENGINE_S_LT_SOUND_H
#define ENGINE_S_LT_SOUND_H

#include "engine/cSystem.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk006911c4.h"

#include <math.h>

class sLtSound : public cSystem {
    MT_CLASS(sLtSound)

    class CategoryFilter : public MtObject {
        MT_CLASS(CategoryFilter)

        virtual ~CategoryFilter();

        char unk04[0x14];
    };

    class Reverb : public MtObject {
        MT_CLASS(Reverb)

        Reverb();
        virtual ~Reverb();
        virtual void vf10(MtPropertyList* list);

        void setDensity(f32 density);
        void setERLevel(f32 level);
        void setFRLevel(f32 level);
        void setRoomSize(f32 size);
        void FUN_0068f20c(f32 level); // sets the output level
        void setReverbTime(u32 time);
        void setHighDamping(f32 damping);
        void setReverbDelay(u32 delay);
        void setInitialDelay(u32 delay);
        void setEnable(bool enable);

        f32 getDensity() const;
        f32 getERLevel() const;
        f32 getFRLevel() const;
        f32 getRoomSize() const;
        u32 getReverbTime() const;
        f32 getHighDamping() const;
        f32 getOutputLevel() const;
        u32 getReverbDelay() const;
        u32 getInitialDelay() const;
        s8 isEnable() const;

        // The levels are kept as gains and read and written in decibels. The names of the three helpers are ours.
        static f32 toGain(f32 db) {
            return db <= -60.0f ? 0.0f : powf(10.0f, db * 0.05f);
        }
        static f32 toDecibels(f32 gain) {
            return gain <= 0.001f ? -60.0f : log10f(gain) * 20.0f;
        }
        // Hands changed parameters to the effect.
        void applyParam() {
            mDirty = true;
            if (mEnable) {
                mEffect.sendParam(mParam);
                mDirty = false;
            }
        }

        Unk006911c4::Param mParam;
        f32 mOutputLevel;
        bool mDirty;
        s8 mEnable;
        Unk006911c4 mEffect;
        s32 mAuxBus;
    };

    void FUN_0068f400(u32 no, bool enable);

    char unk14[0x938c];
    Reverb mReverb[2];
    char unk9560[0xc98];
};

#endif
