#ifndef ENGINE_U_COLOR_CORRECT_FILTER_H
#define ENGINE_U_COLOR_CORRECT_FILTER_H

#include "engine/MtEaseCurve.h"
#include "engine/MtVector.h"
#include "engine/uFilter.h"

class uColorCorrectFilter : public uFilter {
    MT_CLASS(uColorCorrectFilter)

    class Corrector : public MtObject {
        MT_CLASS(Corrector)

        Corrector();
        virtual ~Corrector();
        virtual void vf10(MtPropertyList* list);

        MtVector3 getFactor2();
        void setFactor2(const MtVector3& factor);
        u32 getType();
        void setType(u32 type);
        MtVector3 getFactor();
        void setEnable(bool enable);
        void setFactor(const MtVector3& factor);
        bool isEnable() const;

        s8 mEnable;
        bool unk05; // probably set when a value has changed
        u32 mType;
        MtVector3 mFactor;
        MtVector3 mFactor2;
    };

    virtual void vf10(MtPropertyList* list);

    u32 FUN_002f71bc(); // the precision
    void FUN_002f71e0(u32 precision);
    MtVector3 FUN_006cee44() const; // the gamma
    void FUN_002f943c(const MtVector3& gamma);
    MtEaseCurve FUN_002f71d4(); // the tone curve of all channels
    void FUN_002f71e4(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced4c() const; // the red channel's
    void FUN_002f72fc(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced40() const; // the green channel's
    void FUN_002f72b8(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced34() const; // the blue channel's
    void FUN_002f7274(const MtEaseCurve& curve);

    Corrector mCorrector[16];
    char unk338[0x2d0];
};

#endif
