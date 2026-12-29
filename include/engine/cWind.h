#ifndef ENGINE_C_WIND_H
#define ENGINE_C_WIND_H

#include "engine/MtPropertyList.h"
#include "engine/Unk00271648.h"

// The names of the members that no property gives are ours.
class cWind : public MtObject {
    MT_CLASS(cWind)

    // A range held as its middle and half its width.
    struct Spread {
        f32 middle;
        f32 half;
    };

    cWind();
    virtual ~cWind();
    virtual void vf10(MtPropertyList* list);

    MtVector3 getWindDir() const;   // the direction of the wind
    MtVector3 FUN_00493ff0(f32 dt); // probably advances the wind and returns it
    void setWindDir(const MtVector3& dir);
    f32 getDirPitchCycle() const;
    void setDirPitchCycle(f32 value);
    f32 getDirPitchCycleAdd() const;
    void setDirPitchCycleAdd(f32 value);
    f32 getDirPitchAmpValue() const;
    void setDirPitchAmpValue(f32 value);
    f32 getDirPitchAmpRate() const;
    void setDirPitchAmpRate(f32 value);
    MtRange getDirPitchParam() const; // the least value and the range
    void setDirPitchParam(const MtRange& param);
    f32 getDirYawCycle() const;
    void setDirYawCycle(f32 value);
    f32 getDirYawCycleAdd() const;
    void setDirYawCycleAdd(f32 value);
    f32 getDirYawAmpValue() const;
    void setDirYawAmpValue(f32 value);
    f32 getDirYawAmpRate() const;
    void setDirYawAmpRate(f32 value);
    MtRange getDirYawParam() const; // the least value and the range
    void setDirYawParam(const MtRange& param);
    f32 getSpeedCycle() const;
    void setSpeedCycle(f32 value);
    f32 getSpeedCycleAdd() const;
    void setSpeedCycleAdd(f32 value);
    f32 getSpeedAmpValue() const;
    void setSpeedAmpValue(f32 value);
    f32 getSpeedAmpRate() const;
    void setSpeedAmpRate(f32 value);
    MtRange getSpeedParam() const; // the least value and the range
    void setSpeedParam(const MtRange& param);

    MtVector3 unk8; // the wind now
    MtVector3 mBaseDir;
    Unk00271648 mDirPitch;
    Unk00271648 mDirYaw;
    Unk00271648 mSpeed;
    // What each wave ranges over.
    Spread unk58; // pitch
    Spread unk60; // yaw
    Spread unk68; // speed
    char unk70[8];
};

#endif
