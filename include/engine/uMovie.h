#ifndef ENGINE_U_MOVIE_H
#define ENGINE_U_MOVIE_H

#include "engine/MtFile.h"
#include "engine/MtStream.h"
#include "engine/Unk00267658.h"
#include "engine/Unk0068d00c.h"
#include "engine/Unk0089b074.h"
#include "engine/cUnit.h"
#include "sdk/svc.h"

class cDraw;

// Probably destroys a thread. It hands the handle to the object whose pointer is at 0x91bd2c, so it is taken to be a
// static member of that object's class: the link order does not allow a free function here.
class Unk0091bd2c {
  public:
    static void FUN_003a502c(u32 thread);
};

extern MtAllocator* DAT_008be728;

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

    // The allocator of the player's arrays and threads: another one if it is set. Its name is ours.
    static MtAllocator* getMovieAllocator() {
        MtAllocator* allocator = DAT_008be728;
        if (!allocator) {
            allocator = DTI.getAllocator();
        }
        return allocator;
    }

    class Player : public MtObject {
        MT_CLASS(Player)

        // A file read ahead of its use, into a ring, by a thread.
        class AsyncReader : public MtStream {
            MT_CLASS(AsyncReader)

            // The reader's thread.
            class ReaderThread : public Unk0089b074 {
              public:
                ReaderThread(AsyncReader* reader); // not written
                static void* operator new(size_t size) throw() {
                    return getMovieAllocator()->memAlloc(size, 32);
                }
                static void operator delete(void* p) {
                    getMovieAllocator()->memFree(p);
                }
                virtual void vf1C(void* arg);
            };

            AsyncReader(); // not written
            virtual ~AsyncReader();
            virtual bool vf18();
            virtual bool vf1C();
            virtual void vf2C();
            virtual u32 vf28();
            virtual u32 vf34(void* dst, u32 size);
            virtual u32 vf48();
            virtual u32 vf4C(s32 offset, u32 origin);
            virtual void vf50(); // removed from the vtable
            // Starts reading a file through a ring of at most that size, and unless told not to waits until it is full.
            virtual void vf54(MtFile* file, u32 size, bool noWait);

            u32 FUN_006460d8();          // fills the ring from the file
            void FUN_0064627c(u32 size); // waits until that much is in the ring
            void FUN_0064682c();         // waits for the thread to rest

            // The names of these three are ours; they have no address.
            bool isFull() {
                if (mpFile->vf38() == unk10) {
                    return false;
                }
                return unk10 - unk20 < unk14;
            }
            u32 clamp(u32 size) {
                return unk10 < size ? unk10 : size;
            }
            bool isBuffered(u32 size) {
                if (!mpFile) {
                    return false;
                }
                size = clamp(size);
                mLock.FUN_0080a9f0();
                bool buffered = unk20 >= size || mpFile->vf38() == unk18;
                mLock.FUN_0080aa64();
                return buffered;
            }

            MtFile* mpFile; // the names of this and of the three below are ours
            ReaderThread* mpThread;
            u8* mpBuffer;
            u32 unk10; // the ring's size
            u32 unk14; // the most the thread reads at once
            u32 unk18; // the position in the file
            u32 unk1C; // where in the ring the next byte to hand out is
            u32 unk20; // the number of bytes in the ring
            u32 unk24; // with 1 the thread rests once the ring is full
            Unk00267658 mLock;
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

        // What the video library is given to read the movie with: a table of these at 0x838728.
        static u64 FUN_00646d90(Player* player);                // the stream's length
        static u64 FUN_00646dac(Player* player);                // the position
        static bool FUN_00646db8(Player* player);               // whether all of it has been read
        static bool FUN_00646de8(Player* player, u64 position); // moves the position
        static bool FUN_00646e3c(Player* player, u8** data);    // reads the next packet
        static u32 FUN_00646ff0(Player* player);                // makes the packet's buffer
        static bool FUN_00647040(Player* player, u32 size);     // sets the packet's size
        static bool FUN_0064712c(Player* player, u32 size);     // passes over that many bytes

        // The length of the movie's file. The name is ours; it is inlined wherever it is used.
        u32 getLength() {
            return unk138->vf48();
        }

        // The names of the members are not known.
        Unk00611944 unk04;
        MtStream* unk138; // the movie's file
        u8* unk13C;       // the packet's buffer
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
    virtual void vf2C(cDraw* context); // not written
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
