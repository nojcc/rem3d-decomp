#ifndef ENGINE_R_GRASS_H
#define ENGINE_R_GRASS_H

#include "engine/MtArray.h"
#include "engine/MtColor.h"
#include "engine/MtHermiteCurve.h"
#include "engine/MtVector.h"
#include "engine/Unk007f535c.h"
#include "engine/cResource.h"
#include "engine/nDrawBuffer.h"

class MtStream;
class rTexture;

// The kinds of grass of a stage: their settings and their clusters of blades. The names of the members that are not
// properties are ours.
class rGrass : public cResource {
    MT_CLASS(rGrass)

    // What the file starts with.
    struct Header {
        u32 mMagic;
        u16 mVersion;
    };

    class cCluster : public MtObject {
        MT_CLASS(cCluster)

        cCluster();
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(MtStream& stream); // probably loads the cluster
        virtual void vf1C();                 // a slot the vtable has; nothing is known of this function

        u32 mIndexCount;
        u32 mVertexCount;
        s32 mVertexBase;
        u32 unk10; // nothing is known of it
        MtVector4 mDequantizationCoordScale;
        MtVector4 mDequantizationCoordOffset;
        bool unk38;
        MtVector4 unk40[2][8]; // nothing is known of these
    };

    class cChainGrass : public MtObject {
        MT_CLASS(cChainGrass)

        cChainGrass();
        virtual ~cChainGrass();
        virtual void vf10(MtPropertyList* list);

        MtVector3 mDirection;
        f32 mPower;
        f32 mTheta;
    };

    class cSetting : public MtObject {
        MT_CLASS(cSetting)

        cSetting();
        virtual ~cSetting();
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(MtStream& stream); // probably loads the setting
        virtual void vf1C();                 // a slot the vtable has; nothing is known of this function

        // The accessors of the properties. The names are ours.
        rTexture* getAlbedoMap() const {
            return mpAlbedoMap;
        }
        void setAlbedoMap(cResource* texture);
        rTexture* getMaskMap() const {
            return mpMaskMap;
        }
        void setMaskMap(cResource* texture);
        rTexture* getNormalMap() const {
            return mpNormalMap;
        }
        void setNormalMap(cResource* texture);
        f32 getScale();
        void setScale(f32 scale);
        f32 getAspect();
        void setAspect(f32 aspect);

        void FUN_00616d58(); // probably remakes the vertices of a blade

        f32 mRatio;
        MtVector4 unk8[16];   // probably the positions of a blade's vertices
        MtVector3 unk108[16]; // probably their normals
        MtVector3 unk208[16]; // probably their tangents
        MtVector4 unk308[16]; // probably their texture coordinates
        MtVector4* unk408;    // unk8
        MtVector3* unk40C;    // unk108
        MtVector3* unk410;    // unk208
        MtHermiteCurve mWeightCurve;
        f32 unk454;
        f32 unk458;
        cChainGrass mChainGrassParams[2];
        rTexture* mpAlbedoMap;
        rTexture* mpMaskMap;
        rTexture* mpNormalMap;
        f32 mSpecularPower;
        f32 mTranslucent;
        f32 mScale;
        f32 mAspect;
        f32 mBegin;
        f32 mWidth;
        MtColor mColorOne;
        MtColor mColorTwo;
        MtVector4 unk4D0; // x is mAmplification, y is mFrequency
        MtVector4 unk4E0;
        MtVector4 unk4F0;
    };

    rGrass();
    virtual ~rGrass();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "grs";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf3C();
    virtual void vf40(); // a slot the vtable has; nothing is known of this function

    Header mHeader;
    Unk007f535c unk68;
    MtArray unk88;
    MtArray mClusters;
    bool mUseComp;
    u32 unkB4;
    u32 unkB8;
    u32 unkBC;
    f32 mMaxLength;
    nDraw::VertexBuffer* mpVertexBuffer;
    cSetting mSettingList[8];
};

#endif
