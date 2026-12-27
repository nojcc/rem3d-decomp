#ifndef ENGINE_U_MOVIE_H
#define ENGINE_U_MOVIE_H

#include "engine/MtStream.h"
#include "engine/cUnit.h"
#include "sdk/svc.h"

// Probably runs and removes tasks: a member function of an object that a thread calls.
class Unk0068d00c {
  public:
    void FUN_0068d00c(MtObject* object, void (MtObject::*task)()); // not written; probably removes it
};

extern Unk0068d00c* DAT_008be7e0;

// Probably destroys a thread. It hands the handle to the object whose pointer is at 0x91bd2c, so it is taken to be a
// static member of that object's class: the link order does not allow a free function here.
class Unk0091bd2c {
  public:
    static void FUN_003a502c(u32 thread);
};

// Probably the player's thread or one of its queues: built in place at 4 of the player and ended with it.
class Unk00611944 {
  public:
    Unk00611944(u32 unk0, u32 unk1);
    ~Unk00611944();

    char unk00[0x134];
};

// A kernel handle that is closed with its owner. The type and its member's name are ours.
struct OwnedHandle {
    OwnedHandle() : value(0) {
    }
    ~OwnedHandle() {
        if (value) {
            svcCloseHandle(value);
            value = 0;
        }
    }

    u32 value;
};

// A number that is set to -1 with its owner. The type's name is ours.
struct InvalidatedId {
    ~InvalidatedId() {
        value = -1;
    }

    s32 value;
};

// A unit that plays a movie.
class uMovie : public cUnit {
    MT_CLASS(uMovie)

    class Player : public MtObject {
        MT_CLASS(Player)

        class AsyncReader : public MtStream {
            MT_CLASS(AsyncReader)

            char unk04[0x30];
        };

        class Decoder : public MtObject {
            MT_CLASS(Decoder)

            Decoder(); // not written
            virtual ~Decoder();
            virtual void vf10(MtPropertyList* list);

            void FUN_0064a91c(); // not written
            void FUN_00648c68(); // not written; the thread's task
            void FUN_00649200(); // stops the task and its thread

            char unk04[0x6c];
            InvalidatedId unk70;
            char unk74[8];
            InvalidatedId unk7C;
            char unk80[8];
            s32 unk88;
            char unk8C[0x2c];
            u32 unkB8; // the thread's state
            char unkBC[0xc];
            u32 unkC8; // the thread
            char unkCC[0x44];
            InvalidatedId unk110;
            bool unk114; // set while the thread runs
            char unk115[0x23];
        };

        Player();
        virtual ~Player() {
            FUN_00647ecc();
        }
        virtual void vf10(MtPropertyList* list);

        void FUN_00647ecc(); // not written; probably stops the movie
        void FUN_0064819c(); // not written

        // The names of the members are not known.
        Unk00611944 unk04;
        u32 unk138;
        u32 unk13C;
        u32 unk140;
        u32 unk144;
        u32 unk148;
        u32 unk14C;
        bool unk150;
        u32 unk154;
        u32 unk158;
        u32 unk15C;
        u32 unk160;
        u32 unk164;
        u32 unk168;
        u32 unk16C;
        u32 unk170;
        u32 unk174;
        u32 unk178;
        u32 unk17C;
        f32 unk180;
        u32 unk184;
        u32 unk188;
        bool unk18C;
        bool unk18D;
        bool unk18E;
        bool unk18F;
        bool unk190;
        OwnedHandle unk194;
        u32 unk198;
        u32 unk19C;
        u32 unk1A0[6];
        s32 unk1B8;
        u32 unk1BC;
    };

    uMovie();
    virtual ~uMovie();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf2C(void* context); // not written
    virtual void vf3C();

    // The accessors of the property "Pass".
    u32 FUN_0064b05c();
    void FUN_0064b064(u32 pass);

    Player mPlayer; // the name is ours
    u32 mPass;      // so is this one
    u32 mPriority;
    u32 mSamplerState;
    u32 unk1FC;
};

#endif
