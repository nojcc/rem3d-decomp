#ifndef ENGINE_C_PARTICLE_GENERATOR_H
#define ENGINE_C_PARTICLE_GENERATOR_H

#include "engine/MtColor.h"
#include "engine/MtNullptr.h"
#include "engine/MtVector.h"
#include "engine/cParticleManager.h"
#include "engine/cPrimTagList.h"
#include "engine/rEffectAnim.h"

// Where a particle is started on the shape of a model. The names are ours.
struct Unk0027d638 {
    MtVector3 unk00;  // what is added to the point where the model is not the parent's
    u32 unk10_0 : 16; // which part of the shape
    u32 unk10_16 : 8;
    u32 unk10_24 : 1;
    u32 unk10_25 : 1;
    u32 unk10_26 : 1; // the shape is on the parent's model
    u32 unk10_27 : 1; // it is closed
    u32 unk10_28 : 4;
    u32 unk14_0 : 16;  // which vertex
    u32 unk14_16 : 16; // how many there are
    f32 unk18;         // how far the point is towards the next ones
    f32 unk1C;

    Unk0027d638() {
    }
    explicit Unk0027d638(const MtVector3& point) : unk00(point) {
    }
};

// What a particle's start is told, and what it says back: the point it starts at comes first. The name is ours.
struct Unk002798bc : public Unk0027d638 {
    f32 unk20; // the particle's alpha as its animation starts it

    Unk002798bc() : Unk0027d638(DAT_008edab0) {
        unk10_0 = 0;
        unk10_16 = 0;
        unk14_0 = unk14_16 = 0;
        unk10_24 = unk10_25 = unk10_26 = unk10_27 = 0;
        unk10_28 = 0;
        unk18 = unk1C = 0.0f;
        unk20 = 1.0f;
    }
};

// What gives the points of the shapes of a model, with the way each faces. The name is ours.
struct Unk001f08b8 {
    // What it has of one part of the model.
    struct Part {
        u32 unk00; // how many points
        u32 unk04; // how many triangles
    };

    char unk00[0x60];
    const u32* unk60; // where each part lies, counted from this table's start
    u32 unk64;
    u32 unk68; // how many parts there are

    const Part* getPart(u32 no) const {
        return reinterpret_cast<const Part*>(reinterpret_cast<const u8*>(unk60) + unk60[no]);
    }

    // On the parent's model, for one, two, three and four vertices and for a triangle. The numbers passed on are
    // the point, the model and the generator's own.
    bool FUN_001f08b8(u32 part, u32 vertex, MtVector3* position, MtVector3* normal, const Unk0027d638* point,
                      uCoord* model, u32 number, const MtVector3* scale);
    bool FUN_001f2348(u32 part, u32 vertex, u32 next, f32 weight, MtVector3* position, MtVector3* normal,
                      const Unk0027d638* point, uCoord* model, u32 number, const MtVector3* scale);
    bool FUN_001f2c80(u32 part, u32 vertex, u32 next, u32 last, f32 weight, MtVector3* position, MtVector3* normal,
                      const Unk0027d638* point, uCoord* model, u32 number, const MtVector3* scale);
    bool FUN_001f25ac(u32 part, u32 p0, u32 p1, u32 p2, u32 p3, u32 segment, f32 weight, MtVector3* position,
                      MtVector3* normal, const Unk0027d638* point, uCoord* model, u32 number, const MtVector3* scale);
    bool FUN_001f1d80(u32 part, u32 vertex, f32 a, f32 b, f32 c, MtVector3* position, MtVector3* normal,
                      const Unk0027d638* point, uCoord* model, u32 number, const MtVector3* scale);
    // The same on the generator's own shape.
    void FUN_001f442c(u32 part, u32 vertex, MtVector3* position, MtVector3* normal, const MtVector3* scale);
    void FUN_001f1f8c(u32 part, u32 vertex, u32 next, f32 weight, MtVector3* position, MtVector3* normal,
                      const MtVector3* scale);
    void FUN_001f2750(u32 part, u32 vertex, u32 next, u32 last, f32 weight, MtVector3* position, MtVector3* normal,
                      const MtVector3* scale);
    void FUN_001f20fc(u32 part, u32 p0, u32 p1, u32 p2, u32 p3, u32 segment, f32 weight, MtVector3* position,
                      MtVector3* normal, const MtVector3* scale);
    void FUN_001f1b90(u32 part, u32 vertex, f32 a, f32 b, f32 c, MtVector3* position, MtVector3* normal,
                      const MtVector3* scale);
};

// The record that moves one particle, unkD0_16 bytes each. The name is ours.
struct Unk0028b260 {
    MtVector3 unk00; // probably which way it is going
    u32 unk10_0 : 2; // probably how it follows its parent
    u32 unk10_2 : 2;
    u32 unk10_4 : 1; // it still grows
    u32 unk10_5 : 11;
    u32 unk10_16 : 8; // the steps it stays where it is
    u32 unk10_24 : 8;
    char unk14[4];
    f32 unk18; // probably how far its growth has got
    f32 unk1C; // probably what the speed it turns at is multiplied by in every step
    char unk20[0xC];
    f32 unk2C; // probably how fast it is falling
    char unk30[0x14];
    u32 unk44_0 : 16; // flags
    u32 unk44_16 : 16;
    char unk48[8];
    MtVector3 unk50; // probably its speed
    MtFloat3 unk60;  // probably where it is
};

// An animation as far as it has got. The names are ours.
struct Unk001c8fb8 {
    u32 unk00_0 : 16; // 1: it goes on, 2: it starts again, 4: it goes backwards, 8: it ends with its last frame
    u32 unk00_16 : 16;
    u32 unk04_0 : 16;  // how many frames there are
    u32 unk04_16 : 16; // the last one
    f32 unk08;         // the frame it is at
    f32 unk0C;         // how far a step goes

    // Goes a step on; false once it has ended.
    bool FUN_001c8fb8();
    // Probably the number of the frame to show between two steps.
    u32 FUN_006bd5ec(f32 frame, f32 previous, f32 rate) const;

    // Goes to a frame, which may be past either end; false once it has ended. The name is ours.
    bool setFrame(f32 frame) {
        unk08 = frame;
        if (unk00_0 & 2) {
            if (frame < 0.0f) {
                unk08 = frame + unk04_0;
            } else if (frame >= unk04_0) {
                unk08 = frame - unk04_0;
            }
        } else if (unk00_0 & 8) {
            if (frame < 0.0f) {
                unk08 = 0.0f;
                return false;
            }
            if (frame >= unk04_0) {
                unk08 = unk04_16 + 0.999999f;
                return false;
            }
        } else {
            if (frame < 0.0f) {
                unk08 = 0.0f;
                return true;
            }
            if (frame >= unk04_0) {
                unk08 = unk04_16 + 0.999999f;
            }
        }
        return true;
    }
};

// What every particle of a generator has after the start that all have. The name is ours.
struct Unk002779c4 : public Unk0029262c {
    f32 unk40[2]; // probably its size, in this step and the one before
    f32 unk48;    // probably how much the size changes
    u32 unk4C;

    // As it is taken from the free ones. The name is ours.
    void setUp(u32 number, u32 step) {
        unk08_16 = number;
        unk0C_24 = 0;
        unk0C_25 = 1;
        unk0C_26 = 1;
        unk10 = step;
        unk14 = 0;
        unk4C = 0;
        unk0C_16 = 0;
        unk0C_27 = 0;
    }
};

// A particle that has an animated picture. The name is ours.
struct Unk002c0260 : public Unk002779c4 {
    char unk50[0x30];
    Unk001c8fb8 unk80; // its animation: the number of the sequence is in unk00_16
    f32 unk90[2];      // the frame it is at, in this step and the one before
};

// A particle that has a line. The name is ours.
struct Unk002c9ff8 : public Unk002779c4 {
    char unk50[0x2c];
    u32 unk7C_0 : 8; // how the line is drawn
    u32 unk7C_8 : 8; // how many points it has
    u32 unk7C_16 : 16;
};

// A particle whose line starts with all its points at its two ends. The name is ours.
struct Unk0028aa28 : public Unk002c9ff8 {
    char unk80[0x20];
    MtVector3 unkA0[2][2]; // the two sides of its end, for this step and the one before
    char unkE0[0x2c];
    u16 unk10C; // probably the frames it has waited
    u16 unk10E; // probably the frames it waits
};

// A point of a line as it is made for drawing. The name is ours.
struct Unk00277b58 {
    MtFloat3 unk00; // where it is
    MtColor unk0C;  // the colour of its vertex
    char unk10[8];
    MtVector2 unk18; // probably where it is in the picture
    char unk20[0x20];
};

// A particle of the movement numbered 11. The name is ours.
struct Unk00276200 : public Unk002779c4 {
    char unk50[0x10];
    f32 unk60[2]; // probably the size it has, in this step and the one before
    f32 unk68;    // probably the size it starts with
    f32 unk6C;    // probably how much that changes
    f32 unk70;    // probably the largest

    void setSize(f32 low, f32 width, f32 step) { // the name is ours
        unk68 = low;
        unk6C = step;
        unk70 = low + width;
        if (step != 0.0f) {
            unk10 |= 1;
        }
    }

    // Changes the size by a step, up to the largest; false once there is none left. The name is ours.
    bool grow(f32& size) {
        size = unk68;
        if (unk10 & 1) {
            size += unk6C;
            if (size < 0.0f) {
                return false;
            }
            if (unk70 < size) {
                size = unk70;
                unk10 &= ~1;
            }
            unk68 = size;
        }
        return true;
    }
};

// The particles whose colours the effect object is told of, each kind with them in its own place. The names of the
// records and of their colours are ours.
struct Unk00276444 : public Unk002779c4 {
    f32 unk50[2]; // probably how bright the colours are, for this step and the one before
};

struct Unk002968e0 : public Unk00276444 {
    // What it has for this step and the one before.
    struct State {
        f32 size;
        f32 angle;
        f32 level; // probably a level of 16, as it is held below that
        f32 frame;
    };

    char unk58[8];
    Unk001c8fb8 unk60; // its animation
    State unk70[2];
    MtColor colors[2][1];
    MtColor unk98;    // colour before fading
    u32 unk9C_0 : 16; // what its colour is read with
    u32 unk9C_16 : 16;
    f32 unkA0; // animation speed
    f32 unkA4; // how fast it turns
    f32 unkA8; // what the level goes up by
};

// The particles that are drawn as lines and have two colours.
struct Unk0028bbf0 : public Unk00276444 {
    char unk58[8];
    MtColor colors[2][2];
    MtColor unk70; // the two colours before fading
    MtColor unk74;
    u32 unk78_0 : 16; // what each of them is read with
    u32 unk78_16 : 16;
    u32 unk7C_0 : 8; // the kind of line it has
    u32 unk7C_8 : 16;
    u32 unk7C_24 : 4; // nonzero where the second colour is its own
    u32 unk7C_28 : 4;
    Unk001c8fb8 unk80; // its animation
    f32 unk90[2];      // the frame it is at
    f32 unk98;         // animation speed
};

// Those with a width at each end.
struct Unk002926a8 : public Unk0028bbf0 {
    u32 unk9C_0 : 8;
    u32 unk9C_8 : 4; // nonzero where the second width is its own
    u32 unk9C_12 : 20;
    u32 unkA0_0 : 16; // nonzero where FUN_00297368 is to be run, which it is given
    u32 unkA0_16 : 16;
    f32 unkA4[2]; // the two widths, as they are drawn
    f32 unkAC[2];
    f32 unkB4; // the first width, and what it goes up by
    f32 unkB8;
    f32 unkBC; // the second one
    f32 unkC0;
};

struct Unk0028b7e8 : public Unk00276444 {
    char unk58[0x78];
    MtColor colors[2][1];
};

struct Unk00283180 : public Unk00276444 {
    char unk58[0x98];
    MtColor colors[2][1];
};

struct Unk00296bc8 : public Unk00276444 {
    char unk58[0xa8];
    MtColor colors[2][2];
};

struct Unk00664cc8 : public Unk00276444 {
    char unk58[0x20];
    MtColor colors[2][1];
};

struct Unk002b0868 : public Unk00276444 {
    char unk58[0x40];
    MtColor colors[2][1];
};

// The particles that face the way they go.
struct Unk002c5a44 : public Unk00276444 {
    char unk58[0x28];
    MtVector3 unk80[2]; // which way it faces, in this step and the one before
};

struct Unk0029c6e8 : public Unk002c5a44 {
    char unkA0[0x10];
    Unk001c8fb8 unkB0;
    f32 unkC0[2]; // the frame it is at, in this step and the one before
    MtColor colors[2][1];
    MtColor unkD0;    // the colour before it is faded
    u32 unkD4_0 : 16; // what its colour is read with
    u32 unkD4_16 : 16;
    f32 unkD8; // probably the speed of its animation
};

// A particle of the movement numbered 10. The name is ours.
struct Unk002dbcb0 : public Unk002779c4 {
    char unk50[0x44];
    u32 unk94_0 : 16;
    u32 unk94_16 : 8; // 1 where the ends of its line are along the way it goes
    u32 unk94_24 : 8;
};

// A particle of the movement numbered 9. The name is ours.
struct Unk0024b0f4 : public Unk002779c4 {
    char unk50[0x58];
    MtColor unkA8;
    u32 unkAC_0 : 16; // what its colour is read with
    u32 unkAC_16 : 16;
};

// Moves the two ends of a particle of the movement numbered 9 and takes its alpha.
void FUN_0024b0f4(Unk0029262c* particle, const rEffectList::ParticleParam* param, f32 alpha);

// A particle of the movement numbered 23. The name is ours.
struct Unk00276304 : public Unk002779c4 {
    char unk50[0xb0];
    MtVector3 unk100;
    MtVector3 unk110;
    MtVector3 unk120;
};

// What a particle of the movement numbered 11 takes its size from: the generator's own, or the one in the resource.
// The names are ours.
struct Unk0027620c {
    u32 unk00;
    f32 unk04;
    MtRange unk08;
};

struct Unk00276240 {
    char unk00[0x40];
    MtRange unk40;
    f32 unk48;
};

// The keys of a value or of a colour that changes over a particle's life. The name is ours.
struct Unk0065197c {
    u32 unk00; // how many keys there are and how they are read
    f32 FUN_0065197c(u32 frame, f32 value) const;
    MtColor FUN_0065202c(u32 frame, u16 seed) const;
};

// The values of a particle that takes everything from keys. The offsets are from the start of the generator's values,
// and are 0 where there are no keys. The names are ours.
struct Unk002eb3fc {
    u32 unk00; // flags
    u32 unk04_0 : 16;
    u32 unk04_16 : 8;
    u32 unk04_24 : 8;
    char unk08[0x7c];
    u32 unk84_0 : 16;
    u32 unk84_16 : 16;
    u32 unk88;
    u32 unk8C;
};

// The values of a movement that has one particle for the whole generator. The name is ours.
struct Unk002eb2f4 : public Unk00278244 {
    char unk00[0x50];
    MtRange unk50[4]; // probably a colour and how bright it is
    char unk70[8];
    u32 unk78_0 : 8; // the number of points
    u32 unk78_8 : 24;
    char unk7C[4];
    Unk002eb3fc unk80;

    const Unk0065197c* getKeys(u32 offset) const { // the name is ours
        return reinterpret_cast<const Unk0065197c*>(reinterpret_cast<const u8*>(this) + offset);
    }
};

// That particle, as far as it is set up here.
struct Unk00277dac {
    char unk00[0x1c];
    u32 unk1C_0 : 12; // which of the values have keys
    u32 unk1C_12 : 4;
    u32 unk1C_16 : 8; // the number of points
    u32 unk1C_24 : 8;
    u16 unk20; // the frame each set of keys is read at
    u16 unk22;
    u16 unk24;
    u16 unk26;
};

// What such a generator keeps in the memory after its parts.
struct Unk002eb2f4State {
    MtVector4 unk00; // the first three of the four values below, each times the last
    f32 unk10[4];
    Unk00277dac unk20;
};

// The record that moves a particle which keeps the point of the shape it started at. The name is ours.
struct Unk0029183c {
    MtVector3 unk00; // probably which way it is going
    char unk10[0x10];
    Unk0027d638 unk20;
};

// What the generator keeps for one joint that it follows. The name is ours.
struct Unk00296888 {
    MtVector3 unk00;    // probably a point beside the joint
    MtVector3 unk10[2]; // the same turned by the joint, for this step and the one before
};

class cPrim;

class cParticleGenerator : public cParticleManager {
    MT_CLASS(cParticleGenerator)

    // Probably the bytes of a drawing's parameters of a type. That it is of this class rests on its place in the code.
    static u32 FUN_00288fb8(u32 type);

    cParticleGenerator();
    virtual ~cParticleGenerator();
    virtual bool vf18(uEffect* effect, u32 no, u32 joint);
    virtual bool vf1C(u8* buffer);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(u32 value);
    virtual void vf30();
    virtual bool vf3C();
    virtual void vf40();
    // The original has zero in the slot of vf44: nothing is known of its body.
    virtual void vf44();
    virtual bool vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(cDraw* context, s32 alpha, void* buffer);

    u32 FUN_00278d0c(cDraw* context); // probably the level of detail it is drawn at

    bool FUN_00275bdc(Unk0029262c* particle, f32 arg); // starts a new particle; false if there is to be none
    void FUN_00276444();                               // steps the live particles
    Unk0029262c* FUN_002779c4(u32 value);              // takes a free particle
    void FUN_00277dac();
    void FUN_00277f88();
    void FUN_002eb2f4(); // takes the values that stay as they are for the whole of its life
    void FUN_002eb3fc(Unk00277dac* record, const Unk002eb3fc* values, const MtVector4& position,
                      const MtVector3& offset, u32 flags); // sets the particle up
    void FUN_002ec798(Unk00277dac* record, const Unk002eb3fc* values, const MtVector4& position,
                      const MtVector3& offset, u32 flags); // steps it
    // Works out where a new particle starts and which way it goes. The rate is how far between the joint's two
    // places it lies, and the argument is passed on.
    bool FUN_002798bc(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, f32 rate, u32 arg);
    MtVector3 FUN_00278d94(const MtVector3& point);
    MtVector3 FUN_00278ed8(u32 no, u32 kind, u32 flags, const Unk0025d194::Unk60* values, u32 arg);
    MtVector3 FUN_0029ee20(u32 no);
    void FUN_002b8e50(Unk0027d638* point); // probably chooses a point of a shape made of lines
    // The points of a particle's line, between where they were and where they are by how far the frame has got.
    void FUN_00277a58(const Unk002c9ff8* particle, MtVector3* points);
    void FUN_00277b58(const Unk002c9ff8* particle, Unk00277b58* points);
    void FUN_0027aa78(const Unk002c9ff8* particle,
                      MtVector3* points); // and drops the ones at the start that are at one
    void FUN_0027ac4c(const Unk002c9ff8* particle, Unk00277b58* points); // place
    // The first run of points that lie apart, from the first of them to the first that does not; false where there is
    // none.
    bool FUN_00278b1c(const MtVector3* points, u32 count, u32* range);
    bool FUN_00278c10(const Unk00277b58* points, u32 count, u32* range);
    // Writes where the four vertices of one piece of a line are in the picture.
    void FUN_002c5968(Unk00277b58* vertices, const MtVector2* corners, s32 no, f32 step, bool turned);
    // Draws a strip through the four points at points, with n more between each pair of ends. The points that are
    // drawn are written after those four.
    void FUN_002b19f8(cPrim* prim, Unk00277b58* points, const cPrimTagList::Tag::Head& head, u32 flags, s32 depth,
                      u32 unused0, u32 unused1, u32 n);
    // Puts four points between the sides of four corners, at one step and the next.
    void FUN_002aa584(Unk00277b58* vertices, const MtVector3* corners, s32 no, f32 step);
    // The corners of the picture's frame, and whether it lies turned in the picture.
    bool FUN_002c0260(const Unk002c0260* particle, MtVector2* corners);
    // Puts the points of a line along the picture's frame.
    void FUN_002a41b0(const Unk002c0260* particle, Unk00277b58* vertices, u32 count);
    u32 FUN_002b9614(Unk0028b260* record, const MtVector3& position, const MtVector3& direction, f32 length, bool kept,
                     MtVector3* end);
    void FUN_00286490(bool first);
    bool FUN_00297a40(); // whether a particle is to be started in this step
    void FUN_00297b40(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_00297f28(Unk0029262c* particle);
    void FUN_0029815c(Unk0029262c* particle);
    void FUN_0029c018(Unk0029262c* particle, MtVector3* first, MtVector3* second, const MtRange* firstRange,
                      const MtRange* secondRange, u32 offset);
    void FUN_0029c298(Unk0028b260* record, u32 arg);
    void FUN_002a4340(Unk0029262c* particle); // steps one particle
    void FUN_002a44e0();
    void FUN_002a4dac();
    void FUN_002ab6b8(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_002abaa0(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_002c5a44();
    void FUN_002c9ff8(const rEffectList::Unk00297b40* line); // steps particles that have lines
    void FUN_002ca104();
    void FUN_002dbcb0();
    void FUN_00282b38(Unk002779c4* particle, f32 limit); // starts a particle's size, at the least the limit
    // Starts a line with all its points at where the particle is, and keeps the point of the shape after them.
    void FUN_002ad5b8(Unk002c9ff8* particle, const MtRange& speed, const Unk0027d638& point);
    // Puts a line's points on its two ends, and sets how long it waits.
    void FUN_0028aa28(Unk0028aa28* particle);
    // Adds where the particle is to the places it has been, and makes the line of them.
    void FUN_002af978(Unk002c9ff8* particle);
    void FUN_002dbdbc();

    // Steps every live particle of one of the movements; false takes the particle out.
    bool FUN_002968e0(Unk0029262c* particle);
    bool FUN_002926a8(Unk0029262c* particle);
    bool FUN_0028b7e8(Unk0029262c* particle);
    bool FUN_0028bbf0(Unk0029262c* particle);
    bool FUN_00283180(Unk0029262c* particle);
    bool FUN_00296bc8(Unk0029262c* particle);
    bool FUN_00282c9c(Unk0029262c* particle);
    bool FUN_002aafbc(Unk0029262c* particle);
    bool FUN_002b0868(Unk0029262c* particle);
    bool FUN_0029c6e8(Unk0029262c* particle);
    void FUN_00292058();
    void FUN_002af1fc();
    void FUN_002b90f8();
    void FUN_002b93ec(); // one of the ways of stepping takes all of them at once
    void FUN_002a3744();
    // Starts or goes on with what the generator does at its parent; the argument is true while it is held back.
    void FUN_00277f08(bool held);
    void FUN_002b44e8(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    // Keeps a record from moving while it grows or waits; true once its particle is done for.
    bool FUN_002ab388(Unk0028b260* record, MtVector3* start, MtVector3* move, MtVector3* position, MtVector3* unk);
    bool FUN_002bfeb8(Unk0028b260* record, MtVector3* start, MtVector3* move, MtVector3* position, MtVector3* unk);
    // Gives a particle its size for this step; false once it has none left.
    bool FUN_0028353c(Unk0029262c* particle, f32 limit);
    // Goes a step on in the animation of a particle; false once the particle has to go.
    bool FUN_0027d09c(Unk0029262c* particle, Unk001c8fb8* animation, f32 speed);
    void FUN_0027a5e8(Unk0029262c* particle, f32 arg1, u32 arg2);
    bool FUN_0028ab90(Unk0029262c* particle, const rEffectList::Unk00297b40* line); // goes on with its line
    void FUN_00297368(Unk0029262c* particle, const Unk0065197c* keys, u16 arg);
    // The point of its shape that a particle starts at, and the way it faces there; true where the shape has one.
    bool FUN_0027d638(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    bool FUN_0029f9bc(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    bool FUN_002b4e8c(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    bool FUN_002bacd0(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    bool FUN_002b4f74(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    bool FUN_00298390(const Unk0027d638* point, MtVector3* position, MtVector3* normal);
    // Choose a point of the shape, then ask for it. The last argument counts the particles that go in order.
    bool FUN_002a3628(Unk0027d638* point, MtVector3* position, MtVector3* normal, u32 no);
    bool FUN_0029c540(Unk0027d638* point, MtVector3* position, MtVector3* normal, u32 no);

    // The starts of a particle, one for each way of starting.
    void FUN_002891d4(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002899b0(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    // Keeps the point a particle starts at in its record and draws its speed, from the effect's numbers where one
    // is given.
    void FUN_0029183c(Unk0029262c* particle, Unk0029183c* record, Unk002798bc* info, uEffect* effect);
    void FUN_002a3060(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002a3360(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002a980c(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002aa04c(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002adacc(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002ae278(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002b4518(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002bf0ec(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_0029c510(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);

    // The starts of a particle's movement, one for each way of moving.
    void FUN_0027c8a0(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002822c4(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00282748(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00285edc(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0028a16c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0028a6bc(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00291990(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0029487c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00295588(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00295a00(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0029b9d0(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002aa07c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002aec10(Unk0029262c* particle, Unk002798bc* info);

    // The steps of a particle, one for each way of stepping.
    bool FUN_002922f0(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002aa984(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002afca8(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002b0294(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002bf858(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_0029cb04(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_0028ace4(Unk0029262c* particle, Unk0028b260* record);
    bool FUN_002a4000(Unk0029262c* particle, const Unk0028b260* record);

    // The frame that a particle's animation shows, if there are animations. The name is ours.
    static const rEffectAnim::Frame* currentFrame(const rEffectAnim* animation, const Unk002c0260* particle, f32 rate) {
        if (!animation) {
            return nullptr;
        }
        return animation->getFrame(particle->unk80.unk00_16,
                                   particle->unk80.FUN_006bd5ec(particle->unk90[particle->unk0C_25],
                                                                particle->unk90[particle->unk0C_24], rate));
    }

    // The points of a particle's line, which follow its record. The name is ours.
    MtVector3* linePoints(Unk0029262c* particle) const {
        return reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(particle) + unkCC_0);
    }
    const MtVector3* linePoints(const Unk0029262c* particle) const {
        return linePoints(const_cast<Unk0029262c*>(particle));
    }

    // Where a point of a line is, and putting one there. The names are ours.
    static const MtVector3& pointOf(const MtVector3& point) {
        return point;
    }
    static MtVector3 pointOf(const Unk00277b58& point) {
        MtVector3 position;
        position = point.unk00;
        return position;
    }
    static void setPoint(MtVector3& point, const MtVector3& position) {
        point = position;
    }
    static void setPoint(Unk00277b58& point, const MtVector3& position) {
        point.unk00 = MtFloat3(position);
    }

    // Writes the points of a particle's line between the step before and this one. The name is ours.
    template <class T> void blendLine(const Unk002c9ff8* particle, T* points) {
        const MtVector3* buffers = linePoints(particle);
        const f32 rate = unk90;
        const u32 count = particle->unk7C_8;
        const MtVector3* current;
        const MtVector3* previous;
        if (particle->unk0C_24) {
            current = buffers + count;
            previous = buffers;
        } else {
            current = buffers;
            previous = buffers + count;
        }
        const MtVector3 from = particle->unk20[particle->unk0C_25];
        const MtVector3 to = particle->unk20[particle->unk0C_24];
        for (u32 i = 0; i < count; i++) {
            const MtVector3 a = from + previous[i];
            const MtVector3 b = to + current[i];
            const f32 inv = 1.0f - rate;
            setPoint(points[i], MtVector3(a.x * inv + b.x * rate, a.y * inv + b.y * rate, a.z * inv + b.z * rate));
        }
    }

    // The same as FUN_00278b1c says, for either kind of point. The name is ours.
    template <class T> bool findApart(const T* points, u32 count, u32* range) const {
        const f32 limit = unk108[2] * unk108[2] * 0.1f;
        u32 begin = 0;
        u32 end = 0;
        for (; begin < count; begin++) {
            if ((pointOf(points[begin]) - pointOf(points[begin + 1])).lengthSq() > limit) {
                break;
            }
        }
        if (begin < count) {
            for (end = begin + 1; end < count; end++) {
                if ((pointOf(points[end]) - pointOf(points[end + 1])).lengthSq() <= limit) {
                    break;
                }
            }
            if (begin < end) {
                range[0] = begin;
                range[1] = end;
                return true;
            }
        }
        range[0] = begin;
        range[1] = end;
        return false;
    }

    // Leaves out the points before the first run that lies apart. The name is ours.
    template <class T> static void dropStart(T* points, const u32* range) {
        if (range[0]) {
            const u32 count = range[1] - range[0] + 1;
            for (u32 i = 0; i < count; i++) {
                setPoint(points[i], pointOf(points[range[0] + i]));
            }
        }
    }

    // The record that moves a particle, in the memory at unk20. The name is ours.
    Unk0028b260* moveRecord(const Unk0029262c* particle) const {
        return reinterpret_cast<Unk0028b260*>(unk20 + (unkC0 + unkD0_16 * particle->unk08_0));
    }

    Unk0029183c* pointRecord(const Unk0029262c* particle) const { // the name is ours
        return reinterpret_cast<Unk0029183c*>(moveRecord(particle));
    }

    // Where the animation of a particle has got to, in the same memory. The name is ours.
    Unk0025d224* animState(const Unk0029262c* particle) const {
        return reinterpret_cast<Unk0025d224*>(unk20 + (unkBC + unkD0_0 * particle->unk08_0));
    }

    // A particle's life, out of the number and the range above it. The name is ours.
    u32 randomLife() {
        if (unkE4_24) {
            const u32 value = DAT_008b6588[++unk48 & 0xfff];
            return unkE4_16 + value % unkE4_24;
        }
        return unkE4_16;
    }

    // Takes the particle out of the live ones, puts it with the free ones and hands back the one after it.
    Unk0029262c* FUN_00277d18(Unk0029262c* particle);

    // Squares the alpha of a particle. The name is ours.
    void squareAlpha(const Unk0029262c* particle) {
        Unk0025d224* state = animState(particle);
        state->unk00 *= state->unk00;
    }

    // The colour that the keys give a particle in this frame. The name is ours.
    MtColor keyColor(Unk0029262c* particle, const Unk0065197c* keys, u16 seed) {
        return keys->FUN_0065202c(mpEffect->FUN_0071ac28(keys, this, particle), seed);
    }

    // Writes the colour of a particle for this step, faded with the particle where it fades. The name is ours.
    template <class T> void fadeColor(T* particle, u32 flags, const MtColor& base) {
        if (flags & 0x40) {
            const MtColor color = FUN_00277c64(base, animState(particle)->unk00);
            particle->colors[particle->unk0C_24][0] = color;
        } else {
            particle->colors[particle->unk0C_24][0] = base;
        }
    }

    // The same for the two colours of a line. The name is ours.
    void fadeColors(Unk0028bbf0* particle, u32 flags) {
        if (flags & 0x40) {
            const f32 alpha = animState(particle)->unk00;
            const MtColor color = FUN_00277c64(particle->unk70, alpha);
            particle->colors[particle->unk0C_24][0] = color;
            if (particle->unk7C_24) {
                const MtColor second = FUN_00277c64(particle->unk74, alpha);
                particle->colors[particle->unk0C_24][1] = second;
            } else {
                particle->colors[particle->unk0C_24][1] = particle->colors[particle->unk0C_24][0];
            }
        } else {
            particle->colors[particle->unk0C_24][0] = particle->unk70;
            particle->colors[particle->unk0C_24][1] = particle->unk74;
        }
    }

    // Takes a width from the keys or lets it go up, and gives it back; false once the particle has none left. The name
    // is ours.
    bool stepWidth(Unk0029262c* particle, f32& kept, f32 speed, const Unk0065197c* keys, u32 byKeys, u32 bySpeed,
                   f32& width) {
        width = kept;
        if (particle->unk10 & byKeys) {
            width = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), speed);
            if (width < 0.0f) {
                width = 0.0f;
            }
            kept = width;
        } else if (particle->unk10 & bySpeed) {
            width += speed;
            if (width <= 0.0f) {
                return false;
            }
            kept = width;
        }
        return true;
    }

    // A point of the shape of the parameter record, as far as it has one. The name is ours.
    bool findShapePoint(Unk0027d638* point, MtVector3* position, MtVector3* normal, u32 no) {
        switch (static_cast<const Unk0025d194*>(unk2C)->unk7C_0) {
            case 0:
                return FUN_002a3628(point, position, normal, no);
            case 1:
                FUN_002b8e50(point);
                return FUN_002b4e8c(point, position, normal);
            case 2:
                FUN_002b8e50(point);
                return FUN_002bacd0(point, position, normal);
            case 3:
                FUN_002b8e50(point);
                return FUN_002b4f74(point, position, normal);
            case 4:
                return FUN_0029c540(point, position, normal, no);
            default:
                return false;
        }
    }

    // A point given in the joint's own axes and scale, in the world. The name is ours.
    MtVector3 fromJoint(const MtVector3& point) const {
        const MtVector3& scale = unk14->unkE0;
        return transform(unk14->unk00, MtVector3(point.x * scale.x, point.y * scale.y, point.z * scale.z));
    }

    // The colours of a particle for this step. The name is ours.
    template <class T> static MtColor* stepColors(T* particle) {
        return particle->colors[particle->unk0C_24];
    }

    // Tells the effect object of the colours that each live particle has for this step. The name is ours.
    template <class T> void tellColors() {
        if (unk3C_24) {
            for (T* particle = static_cast<T*>(unkA8); particle; particle = static_cast<T*>(particle->unk04)) {
                mpEffect->vfB0(this, stepColors(particle), sizeof(particle->colors[0]) / sizeof(MtColor),
                               &particle->unk50[particle->unk0C_24]);
            }
        }
    }

    // Gives back every live particle. The name is ours.
    void freeParticles() {
        Unk0029262c* particle = unkA8;
        while (particle) {
            particle = FUN_00277d18(particle);
        }
    }

    // Whether the parent constraint's own setting is in force. The name is ours.
    void updateUnk3C_28() {
        switch (unk3C_12) {
            case 1:
            case 2:
            case 5:
            case 6:
                unk3C_28 = unk34->unk0C_0;
                break;
            default:
                unk3C_28 = 0;
                break;
        }
    }

    // Whether the particle is held to its joint, taking it as far as the joint has gone. The name is ours.
    bool carry(Unk0029262c* particle, Unk0028b260* record) {
        if (record->unk44_0 & 0x100) {
            record->unk44_0 &= ~0x100;
            return true;
        }
        if (record->unk44_0 & 0x200) {
            const MtVector3& step = unk14->unkD0;
            particle->unk20[0].x += step.x;
            particle->unk20[0].y += step.y;
            particle->unk20[0].z += step.z;
            particle->unk20[1].x += step.x;
            particle->unk20[1].y += step.y;
            particle->unk20[1].z += step.z;
            return true;
        }
        return false;
    }

    // Turns the particle the way it goes, carries it and marks what has changed. The name is ours.
    void turnAndCarry(Unk0029262c* particle, Unk0028b260* record) {
        u32 flags = 0x180;
        MtVector3 speed = record->unk50;
        speed.y -= record->unk2C;
        if (speed.lengthSq() > FLT_EPSILON) {
            record->unk00 = speed;
        }
        if (carry(particle, record)) {
            flags = 0x980;
        }
        particle->unk0C_0 |= flags;
    }

    // Two functions of the same code.
    void FUN_00298474(Unk0029262c* particle, Unk0028b260* record);
    void FUN_0029855c(Unk0029262c* particle, Unk0028b260* record);

    MtColor FUN_00277c64(MtColor color, f32 rate); // the colour, faded by the rate
    bool FUN_0029262c(Unk0029262c* particle, const Unk0028b260* source);
    bool FUN_002aaf44(Unk0029262c* particle, const Unk0028b260* source);
    bool FUN_0028b260(Unk0029262c* particle, const Unk0028b260* source, u32 arg);
    bool FUN_002b4990(Unk0029262c* particle, const Unk0028b260* source, u32 arg);

    Unk0029262c* unkA8; // the first live particle
    Unk0029262c* unkAC; // the last live one
    Unk0029262c* unkB0; // the first free one
    Unk0029262c* unkB4; // the last free one
    u32 unkB8;
    u32 unkBC;
    u32 unkC0; // where in the memory the records that move the particles start
    u32 unkC4;
    u32 unkC8_0 : 16;  // how many particles there is room for
    u32 unkC8_16 : 16; // how many are live
    u32 unkCC_0 : 16;
    u32 unkCC_16 : 16; // the size of a particle
    u32 unkD0_0 : 16;
    u32 unkD0_16 : 16; // the size of a record that moves one
    u32 unkD4_0 : 16;
    u32 unkD4_16 : 16; // the flags a particle starts with
    u32 unkD8_0 : 16;
    u32 unkD8_16 : 16; // the steps still to wait
    u32 unkDC_0 : 16;
    u32 unkDC_16 : 8; // nonzero where the start is spread out, and how
    u32 unkDC_24 : 8; // nonzero where the particles are turned a way, and which
    u32 unkE0_0 : 8;  // nonzero where the start is between two places of the joint
    u32 unkE0_8 : 4;  // probably the kind of the level of detail
    u32 unkE0_12 : 16;
    u32 unkE0_28 : 4;
    u32 unkE4_0 : 8;
    u32 unkE4_8 : 1;
    u32 unkE4_9 : 1;
    u32 unkE4_10 : 1; // whether the live particles hold something to let go of
    u32 unkE4_11 : 3;
    u32 unkE4_14 : 1;
    u32 unkE4_15 : 1;
    u32 unkE4_16 : 8;   // a particle's life
    u32 unkE4_24 : 8;   // and the range above it
    u8* unkE8;          // memory of its own
    Unk00296888* unkEC; // probably parts of it, as is unkF0
    Unk002eb2f4State* unkF0;
    u32 unkF4;
    u32 unkF8;
    u32 unkFC;
    const Unk0027620c* unk100;
    u32 unk104;
    f32 unk108[20];
    MtVector3 unk158;
    MtVector3 unk168; // the effects' force
    MtVector3 unk178;
    char unk188[0x20];
};

#endif
