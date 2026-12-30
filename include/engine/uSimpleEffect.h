#ifndef ENGINE_U_SIMPLE_EFFECT_H
#define ENGINE_U_SIMPLE_EFFECT_H

#include "engine/MtColor.h"
#include "engine/cPrimTagList.h"
#include "engine/rEffectList.h"
#include "engine/uBaseEffect.h"

class cDraw;
class cPrim;
class rVertices;

// An effect whose particles are kept in one list. The property labels give the names of mpVertices, mListNo,
// mParticleNum, mParticleCreateNum and mParticleBuffSize; the others are ours.
class uSimpleEffect : public uBaseEffect {
    MT_CLASS(uSimpleEffect)

    // One particle. The name of the class is ours, after the properties.
    class Particle {
      public:
        static void* operator new(size_t size) throw() {
            return uSimpleEffect::DTI.FUN_008048e0()->memAlloc(size, 16);
        }
        static void operator delete(void* p) {
            uSimpleEffect::DTI.FUN_008048e0()->memFree(p);
        }

        Particle() {
            unk28 = unk2A = unk2C = unk2E = 0;
            unk30 = unk34 = 0.0f;
            unk38.unk0 = 0;
            unk38.unk4 = 0;
            mPos = DAT_008edab0;
            mpPrev = mpNext = 0;
            mNo = 0;
            unk24_24 = 0;
        }
        virtual ~Particle() {
        }

        // The particle's color, with its alpha as it is that far from a camera.
        MtColor FUN_002213cc(const rEffectList::DistanceFade* fade, f32 distance);

        bool isAlive() const {
            return unk24_24;
        }

        u32 unk04;
        MtVector3 mPos;
        Particle* mpPrev;
        Particle* mpNext;
        u32 mNo;
        u32 unk24_0 : 16;
        u32 unk24_16 : 8;
        u32 unk24_24 : 1; // whether it is alive
        u32 unk24_25 : 1; // whether the alpha is to be worked out again
        u32 unk24_26 : 6;
        u32 unk28 : 16; // flags; bit 0: animated, bit 1: the animation repeats, bit 2: backwards
        u32 unk2A : 16; // the number of the animation
        u32 unk2C : 16; // its number of frames
        u32 unk2E : 16; // the number of the last one
        f32 unk30;      // the frame
        f32 unk34;      // how far it moves in one step
        cPrimTagList::Tag::Head unk38;
        f32 unk40; // the frame that is drawn
        MtColor unk44;
        f32 unk48; // the alpha the particle was given
        f32 unk4C; // what is left of it
        f32 unk50[4];
        f32 unk60;
        f32 unk64;
    };

    uSimpleEffect()
        : mpParticle(0), mParticleNum(0), mParticleCreateNum(0), mpVertices(0), mListNo(0), unk1C4_28(0),
          mOfsInvalidMode(0), unk1C8(1.0f), mParticleBuffSize(0) {
        reset();
    }
    virtual ~uSimpleEffect();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual void setEffectList(rEffectList* list);
    virtual void vf68();
    // The original has zero in the slot of vf70: nothing is known of its body.
    virtual void vf70();
    virtual void vf74();
    virtual void vf84(Particle* particle); // moves the particle's animation on

    rVertices* getVertices();
    void setVertices(rVertices* vertices);
    u32 getListNo() const;
    void setListNo(u32 no);
    bool getOfsInvalidMode() const;
    void setOfsInvalidMode(bool mode);

    // Reads the effect the list number names; false, and the unit is flagged, if it can't be used.
    bool FUN_00219548();
    void FUN_00219678(Particle* particle); // sets a particle up
    void FUN_00219ac0();                   // sets up what the particles share
    Particle* FUN_0021a97c();              // adds a particle to the list
    void FUN_0021bae4(Particle* particle); // the sizes of the particles of type 2
    void FUN_0021d400(Particle* particle); // the sizes of the particles of type 20

    // Draws the particles as turned pictures.
    void FUN_0021cfb4(cDraw* context, cPrim* prim);
    // Draws the particles as points.
    void FUN_0021bbd4(cDraw* context, cPrim* prim);
    // Draws the particles as tilted pictures.
    void FUN_0021fae4(cDraw* context, cPrim* prim);
    // Draws the particles as turned pictures that fade with the distance from the camera.
    void FUN_0021ff54(cDraw* context, cPrim* prim);

    // Whether a particle that would be drawn at pos is worth drawing.
    bool FUN_006c29c0(cDraw* context, const Particle* particle, const MtVector3& pos) const;
    MtVector3 FUN_006c2a68() const; // where the effect is

    // Gives back the particles. The name is ours.
    void deleteParticles() {
        Particle* particle = mpParticle;
        while (particle) {
            Particle* next = particle->mpNext;
            delete particle;
            particle = next;
        }
        mpParticle = 0;
        mParticleNum = 0;
        mParticleBuffSize = 0;
    }

    // Forgets what was read from the effect list. The name is ours.
    void reset() {
        unk118_24 = 0;
        unk1C4_0 = 26;
        unk1B0 = 0;
        unk1B4 = 0;
        unk1B8 = 0;
        unk1C2 = 0;
        unk1C4_8 = 6;
    }

    // The next random number from 0 to 1. The name is ours.
    f32 randomValue() {
        return DAT_008ba588[++unk1D8 & 0xfff];
    }

    // A value of a range, taken at random. The name is ours.
    f32 random(const MtRange& range) {
        f32 value = randomValue();
        return range.at(value);
    }

    // Sets the particle's values from number i to the third, each at random from its range. The name is ours.
    void random3(Particle* particle, const rEffectList::ParticleParam2* param, s32 i) {
        while (i < 3) {
            f32 value = randomValue();
            particle->unk50[i] = param->unk170[i].at(value);
            ++i;
        }
    }

    Particle* mpParticle;
    u32 mParticleNum;
    u32 mParticleCreateNum;
    rVertices* mpVertices;
    const rEffectList::Unk6C* unk1B0;
    const rEffectList::Unk00* unk1B4;
    const rEffectList::ParticleParam* unk1B8;
    const rEffectList::Unk74* unk1BC;
    u32 mListNo : 16;
    u32 unk1C2 : 16;   // the seed the particles' random numbers started from
    u32 unk1C4_0 : 8;  // the type of the effect
    u32 unk1C4_8 : 8;  // probably how it is blended
    u32 unk1C4_16 : 8; // which function draws it
    u32 unk1C4_24 : 4;
    u32 unk1C4_28 : 1; // whether the particles are to be set up again
    u32 mOfsInvalidMode : 1;
    u32 unk1C4_30 : 2;
    f32 unk1C8; // how far the animations move in one step
    u32 unk1CC; // how the primitives are drawn
    u32 mParticleBuffSize;
    u32 unk1D4;
    u32 unk1D8; // where the next random number is taken
};

#endif
