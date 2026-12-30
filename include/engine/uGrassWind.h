#ifndef ENGINE_U_GRASS_WIND_H
#define ENGINE_U_GRASS_WIND_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"
#include "engine/cUnit.h"
#include "engine/rGrassWind.h"
#include "engine/sScene.h"
#include "engine/uCoord.h"

// The names of the members of these classes that are not properties are ours.

class uGrassEffect : public cUnit {
    MT_CLASS(uGrassEffect)

    uGrassEffect(u32 priority);
    virtual ~uGrassEffect();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();

    void FUN_001f9820(); // probably a step of the effect

    // The functions of the properties.
    cResource* FUN_001f954c();
    void FUN_001f955c(cResource* resource);
    u32 FUN_006c0e60() const {
        return mPriority;
    }
    void FUN_001f9554(u32 priority);

    u32 mPriority;
    Unk0014b490 unk34;
    rGrassWind* mpResource;
    f32 unk7C8;
};

class uGrassWind : public uGrassEffect {
    MT_CLASS(uGrassWind)

    // Probably how the wind swings what it blows on.
    class cSwingParameters : public MtObject {
        MT_CLASS(cSwingParameters)

        cSwingParameters();
        virtual void vf10(MtPropertyList* list);

        virtual void vf18(f32 frequency, f32 phase); // probably a step of the swinging
        virtual void vf1C();                         // a slot the vtable has; nothing is known of this function
        virtual void vf20();

        MtMatrix unk08;
        bool mUseLogistic;
        bool mUseInterpolateSpeed;
        f32 mInterpolateSpeed;
        f32 unk50;
        f32 unk54;
        f32 unk58;
        f32 unk5C;
        f32 mUpdateInterval;
        f32 mModelAmp;
        f32 mModelPhaseCoeff;
        f32 unk6C;
        f32 unk70;
        f32 unk74;
        f32 unk78;
        f32 mCurrentPhaseSpeed;
        f32 mCurrentPhaseSpeed2;
        f32 mBasePhaseSpeed;
        f32 mBasePhaseSpeed2;
        f32 mPhaseSpeed;
        f32 mPhaseSpeed2;
        f32 mNoiseRate;
        f32 mNoiseRate2;
        f32 mBias;
    };

    uGrassWind(u32 unk, f32 x, f32 y, f32 z);
    virtual ~uGrassWind() {
        sScene::getInstance()->FUN_0062133c(this);
        releaseResource(mpResource);
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf40(); // a slot the vtable has; nothing is known of this function
    virtual MtVector4 vf44();
    virtual MtVector4 vf48();
    // Three more slots the vtable has; nothing is known of these functions.
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();

    u32 unk7CC;
    f32 mAmplification;
    f32 mFrequency;
    f32 mPhase;
    f32 mElapsedPhase;
    f32 unk7E0;
    u32 mWindGroup;
};

class uGrassWindDirection : public uGrassWind {
    MT_CLASS(uGrassWindDirection)

    uGrassWindDirection(MtFloat3 direction) : uGrassWind(100, 100.0f, 1.0f, 1.0f), mDirection(direction) {
        unk7CC = 1;
    }

    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual MtVector4 vf44();

    MtFloat3 mDirection;
    u32 unk7F4;
    cSwingParameters mParam;
};

class uGrassWindLine : public uGrassWind {
    MT_CLASS(uGrassWindLine)

    uGrassWindLine(MtFloat3 head, MtFloat3 tail, f32 attenuation)
        : uGrassWind(100, 100.0f, 1.0f, 1.0f), mHeadPoint(head), mTailPoint(tail), mHeadAttenuation(attenuation),
          mTailAttenuation(attenuation), mpParent(0), mHeadParentNo(-1), mTailParentNo(-1) {
        unk7CC = 4;
    }

    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual bool vf30(MtSphere* sphere);
    virtual MtVector4 vf44();
    virtual MtVector4 vf48();

    MtAABB mBounds;
    MtVector3 unk808; // probably the head and the tail in the world
    MtVector3 unk818;
    MtVector3 mHeadPoint;
    MtVector3 mTailPoint;
    f32 mHeadAttenuation;
    f32 mTailAttenuation;
    uCoord* mpParent;
    s32 mHeadParentNo;
    s32 mTailParentNo;
};

class uGrassWindPoint : public uGrassWind {
    MT_CLASS(uGrassWindPoint)

    uGrassWindPoint(MtFloat3 point, f32 attenuation)
        : uGrassWind(100, 100.0f, 1.0f, 1.0f), mPoint(point), mAttenuation(attenuation), mpParent(0), mParentNo(-1) {
        unk7CC = 2;
    }

    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual bool vf30(MtSphere* sphere);
    virtual MtVector4 vf44();

    MtAABB mBounds;
    MtVector3 unk808; // probably the point in the world
    MtVector3 mPoint;
    f32 mAttenuation;
    uCoord* mpParent;
    s32 mParentNo;
    cSwingParameters mParam;
};

#endif
