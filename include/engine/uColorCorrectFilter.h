#ifndef ENGINE_U_COLOR_CORRECT_FILTER_H
#define ENGINE_U_COLOR_CORRECT_FILTER_H

#include "engine/MtEaseCurve.h"
#include "engine/MtVector.h"
#include "engine/uFilter.h"

class cDraw;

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

    uColorCorrectFilter();
    virtual ~uColorCorrectFilter();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* draw);

    u32 FUN_002f71bc(); // the precision
    void FUN_002f71e0(u32 precision);
    MtVector3 FUN_006cee44() const { // the gamma
        return mGamma;
    }
    void FUN_002f943c(const MtVector3& gamma);
    MtEaseCurve FUN_002f71d4(); // the tone curve of all channels
    void FUN_002f71e4(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced4c() const { // the red channel's
        return mToneCurveR;
    }
    void FUN_002f72fc(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced40() const { // the green channel's
        return mToneCurveG;
    }
    void FUN_002f72b8(const MtEaseCurve& curve);
    MtEaseCurve FUN_006ced34() const { // the blue channel's
        return mToneCurveB;
    }
    void FUN_002f7274(const MtEaseCurve& curve);

    // Probably rebuild what the drawing reads from the curves and from the gamma.
    void FUN_002f7ad8(const MtEaseCurve& r, const MtEaseCurve& g, const MtEaseCurve& b);
    void FUN_002f8110();

    Corrector mCorrector[16];
    MtEaseCurve mToneCurveR;
    MtEaseCurve mToneCurveG;
    MtEaseCurve mToneCurveB;
    MtVector3 mGamma;
    u32 unk360; // the precision is the larger of these two
    u32 unk364;
    bool unk368;
    bool unk369;
    u32 unk36c;
    u8 unk370[0x298];
};

#endif
