#ifndef ENGINE_U_EFFECT_H
#define ENGINE_U_EFFECT_H

#include "engine/uBaseEffect.h"

class cDraw;

// An effect. The members that are declared as properties have the engine's names; the others are named after their
// offsets.
class uEffect : public uBaseEffect {
    MT_CLASS(uEffect)

    // What the effect keeps in a chain at 0x1f0; probably a generator. The names are ours.
    class Unk1F0 {
      public:
        virtual ~Unk1F0();
        virtual void vf08();           // arguments not known
        virtual void vf0C();           // arguments not known
        virtual void vf10();           // arguments not known
        virtual void vf14();           // arguments not known
        virtual void vf18();           // arguments not known
        virtual void vf1C(u8* buffer); // probably takes the memory it starts with
        virtual void vf20();           // arguments not known
        virtual void vf24();           // arguments not known
        virtual void vf28();
        virtual void vf2C(u32 value);
        virtual void vf30();
        virtual void vf34();                                        // arguments not known
        virtual void vf38();                                        // arguments not known
        virtual bool vf3C();                                        // probably whether it could be started
        virtual void vf40();                                        // arguments not known
        virtual void vf44();                                        // arguments not known
        virtual void vf48();                                        // arguments not known
        virtual void vf4C();                                        // arguments not known
        virtual void vf50();                                        // arguments not known
        virtual void vf54(cDraw* context, s32 alpha, void* buffer); // probably draws

        u32 unk04;
        Unk1F0* mpNext;
        u32 unk0C;
        u32 unk10_0 : 16; // probably the number of the joint it is at
        u32 unk10_16 : 16;
        const MtMatrix* unk14; // probably that joint's matrix
        u32 unk18_0 : 16;      // probably where its joint is in unk1F4
        u32 unk18_16 : 16;     // probably the number of its joint in the effect list
        u32 unk1C;             // probably the bytes of buffer it starts with
        char unk20[0x1c];
        u32 unk3C;
        u32 unk40 : 8; // probably the views it is drawn in
        u32 unk40_8 : 24;
        char unk44[0x48];
        u32 unk8C; // probably the bytes of buffer it needs

        void FUN_0025d100();
        void setJointNo(u32 no) { // the name is ours
            unk18_0 = no;
        }
        void setJointMatrix(const MtMatrix& matrix) { // the name is ours
            unk14 = &matrix;
        }
    };

    // One for each joint, probably. The name is ours.
    struct Unk1F4 {
        ~Unk1F4();

        struct Unk104 {
            u32 unk00;
            u32 unk04;
        };

        void FUN_001eb608(uEffect* effect); // probably takes the only joint
        // Probably takes the joint listNo of the effect list, at no in unk1F4.
        void FUN_001eb660(uEffect* effect, u32 listNo, u32 no);
        bool FUN_001eb460();
        void FUN_001eb538();
        void FUN_001ec1f4();

        void setUnkD0(const MtVector3& value) {
            unkD0 = value;
        }

        MtMatrix unk00; // probably the matrix of the joint, the last row where it is
        char unk40[0x80];
        MtVector3 unkC0;
        MtVector3 unkD0; // probably where the joint was
        char unkE0[0x24];
        Unk104* unk104;
        u32 unk108;
        u32 unk10C_0 : 1;
        u32 unk10C_1 : 1;
        u32 unk10C_2 : 2;
        u32 unk10C_4 : 3;
        u32 unk10C_7 : 25;
        u32 unk110_0 : 4;
        u32 unk110_4 : 3;
        u32 unk110_7 : 1;
        u32 unk110_8 : 8;
        u32 unk110_16 : 16;
        u32 unk114;
        char unk118[8];
        u32 unk120; // probably the bytes of buffer it needs
        char unk124[0xc];
    };

    uEffect();
    virtual ~uEffect();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual bool vf30(MtSphere* sphere);
    virtual void vf40(uCoord* parent, s32 no);
    virtual void vf50(uCoord* parent);
    virtual const MtMatrix& vf4C(s32 no) const;
    virtual void vf6C();
    virtual void vf70(); // probably clears the effect
    virtual void vf74(); // probably stops the effect
    virtual void vf78(); // probably starts it again
    virtual void vf68(); // probably lets the effect finish
    virtual uEffect* vf84();
    virtual bool vf88(); // probably starts the effect
    virtual void vf8C(); // arguments not known
    virtual bool vf90();
    virtual bool vf94(u32 no);
    virtual void vf98();
    virtual void vf9C();              // arguments not known
    virtual void vfA0(Unk1F4* joint); // probably works out the joint
    // Both are getParentMatrix.
    virtual const MtMatrix& vfA4(s32 no, bool mirror) const;
    virtual const MtMatrix& vfA8(s32 no, bool mirror) const;
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual MtVector4 vfB8(u32 a, u32 b, const MtVector4& value); // hands back the value
    virtual MtVector3 vfBC(u32 a, u32 b, const MtVector3& value); // hands back the value
    virtual u32 vfC0() const;
    virtual u32 vfC4() const;
    virtual bool vfC8() const;
    virtual bool vfCC() const;
    virtual bool vfD0(u32 mode, const MtVector3& step, MtVector3& pos, f32 scale);
    virtual void vfD4();
    virtual bool vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual bool vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void setEffectList(rEffectList* list);

    // The matrix of the parent's joint, or with mirror set, of the joint it mirrors if the effect is to use that one.
    // The name is ours.
    const MtMatrix& getParentMatrix(s32 no, bool mirror) const;

    // The direction of one of the axes, both ways, turned by angles.
    static MtVector3 FUN_006672cc(const MtVector3& angles, u32 order, u32 axis);
    // Probably works out the joints that are in use, keeping how far each was from unkD0.
    void FUN_0066483c();
    void FUN_00664980(const uEffect* source); // counts itself one level below source
    bool FUN_0071acf0() const;                // whether another level may be made below this one
    // These two store what the effect is set up with and then call setEffectList.
    void FUN_006647c4(rEffectList* list, u32 group, u32 material);
    void FUN_006647ec(rEffectList* list, u32 group, u32 material, uEffect* a, s32 b, f32 c);
    // These set up a new effect's place and then call FUN_006647c4.
    void FUN_006674cc(rEffectList* list, u32 group, u32 material, const MtQuaternion& quat, uCoord* parent,
                      s32 parentNo, const MtVector3& ofs, u32 order);
    void FUN_00667550(rEffectList* list, u32 group, u32 material, const MtQuaternion& quat, const MtVector3& pos,
                      u32 order);
    void FUN_006675b8(rEffectList* list, u32 group, u32 material, const MtMatrix& mat, const MtVector3& scale,
                      u32 order);
    void FUN_00667620(rEffectList* list, u32 group, u32 material, const MtVector3& dir, uCoord* parent, s32 parentNo,
                      const MtVector3& ofs, u32 order, u32 axisType);
    void FUN_006676a0(rEffectList* list, u32 group, u32 material, const MtVector3& dir, const MtVector3& pos, u32 order,
                      u32 axisType);
    void FUN_0066418c(bool on, u32 no); // the setter of "Group"
    void FUN_00664ce8(bool on, u32 no); // the setter of "Material"
    void FUN_00665b04(bool mode);       // the setter of "ConstUpdateMode"
    void FUN_00661d9c();                // reads the header of the effect list
    void FUN_00665b1c();                // updates the mode bit of each joint
    void FUN_006641c8(bool value);      // arguments not known
    bool FUN_00665858();                // probably makes the generators
    bool FUN_006649a0();                // probably makes the joints
    void setChainResetFlag(bool flag);
    void setChildLifeFrame(u32 frame);
    void setChildLoopFrame(u32 frame);
    void setChildWaitFrame(u32 frame);
    void setJointFixMode(bool mode);
    void setJointUpdateFlag(bool flag);
    void setLifeFrame(u32 frame);
    void setLightPriority(u32 priority);
    void setParticle3DScale(const MtVector3& scale);
    void setParticleScale(f32 scale);
    void setParentSymmetryMode(bool mode);
    void setSeStopMode(bool mode);
    void setUGInvalidMode(bool mode);
    void setWaitFrame(u32 frame);

    bool getChainResetFlag() const;
    u32 getChildLifeFrame() const;
    u32 getChildLoopFrame() const;
    u32 getChildWaitFrame() const;
    bool getConstUpdateMode() const;
    u32 getGeneratorBuffSize() const;
    u32 getGeneratorMoveNum() const;
    u32 getGeneratorNum() const;
    bool getJointFixMode() const;
    u32 getJointMoveNum() const;
    u32 getJointNum() const;
    bool getJointUpdateFlag() const;
    u32 getLifeFrame() const;
    u32 getLightPriority() const;
    MtVector3 getParticle3DScale() const;
    f32 getParticleScale() const;
    bool getParentSymmetryMode() const;
    bool getSeStopMode() const;
    bool getUGInvalidMode() const;
    u32 getWaitFrame() const;
    bool FUN_0071ab98(u32 no) const; // the getter of "Group"
    u32 FUN_0071ab28() const;        // the number of groups and of materials
    bool FUN_0071ad34(u32 no) const; // the getter of "Material"

    MtVector3 mParticle3DScale;
    f32 mParticleScale;
    u32 unk1B4 : 16; // probably the frames of life that are left
    u32 mLifeFrame : 16;
    u32 mWaitFrame : 16;
    u32 mLightPriority : 8;
    u32 unk1BB : 8;
    f32 mGravityCoef;
    u32 unk1C0;
    s32 unk1C4;
    u32 mGroupFlag;
    u32 mMaterialFlag;
    uEffect* unk1D0;
    u32 unk1D4;
    u32 unk1D8 : 16;
    u32 mChildLoopFrame : 16;
    u32 mChildLifeFrame : 16;
    u32 mChildWaitFrame : 16;
    u32 mGeneratorNum : 16;
    u32 mGeneratorMoveNum : 16;
    u32 mJointNum : 16;
    u32 mJointMoveNum : 16;
    u32 unk1E8;
    u32 mGeneratorBuffSize;
    Unk1F0* unk1F0;
    Unk1F4* unk1F4;
    u8* unk1F8; // probably a drawing's parameters
    f32 unk1FC;
    f32 unk200;
    u32 unk204_0 : 4;
    u32 unk204_4 : 12;
    u32 unk204_16 : 16;
    s32 mDrawDepthBias;
    u16 unk20C;
    u16 unk20E;
};

#endif
