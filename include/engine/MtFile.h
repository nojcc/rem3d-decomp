#ifndef ENGINE_MT_FILE_H
#define ENGINE_MT_FILE_H

#include "engine/MtObject.h"
#include "engine/MtString.h"
#include "sdk/svc.h"

class MtThread;

// Probably what the SDK gives for an open file: only what MtFile calls is declared. The name of the class and those
// of its members are ours, and what each function does is probably what its comment says.
class MtFileHandle {
  public:
    virtual ~MtFileHandle();
    virtual s32 vf08(s64 offset, s32 origin);  // moves and returns a result
    virtual void vf0C(s64 offset, s32 origin); // moves
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual s32 vf20(s64* size);                    // gives the length and returns a result
    virtual u32 vf24();                             // the length
    virtual s32 vf28(s32* done, u8* dst, u32 size); // reads and returns a result
    virtual u32 vf2C(u8* dst, u32 size);            // reads
    virtual void vf30();
    virtual s32 vf34(s32* done, const u8* src, u32 size, bool flush); // writes and returns a result
    virtual void vf38();
    virtual s32 vf3C(s64 size); // sets the length and returns a result

    void close();

    char unk04[4]; // probably the vtable of a second base
    u32 unk08;     // probably the system's handle, whose lowest bit says that it is not this object's to close
};

// Probably closes a handle of the system.
void FUN_00808008(u32 handle);

// A file in a directory, as the system gives it. The names are ours.
struct Unk00321a50 {
    wchar_t mName[262];
    char mShortName[10];
    char mShortExtension[4];
    u8 unk21A[2];
    bool mIsDirectory;
    bool mIsHidden;
    bool mIsArchive;
    bool mIsReadOnly;
    u64 mSize;
};

// Probably the SDK's file system: the session of its service, and what creates, looks for and removes a file.
u32 FUN_0080b4fc();
s32 FUN_00807f88(const wchar_t* path, s64 size);
namespace nn {
namespace fs {
s32 FUN_00321ae8(const wchar_t* path);
s32 FUN_00321b58(const wchar_t* path);
// Probably what opens a directory, reads its next files and closes it.
s32 FUN_003219c4(Handle* handle, const wchar_t* path);
s32 FUN_00321a50(s32* count, Handle handle, Unk00321a50* files, s32 num);
void FUN_00321960(Handle handle);
// Probably what mounts the save data, mounts an extra save data and deletes one. Each gives a result.
s32 FUN_00320a3c(const char* name);
s32 FUN_00320cc0(s64 id);
s32 FUN_00320c08(const char* name, s64 id);
} // namespace fs
} // namespace nn
s32 FUN_0080af58(const wchar_t* path);
// Probably reports a result of the system that was not expected, under the name of the call that gave it.
void FUN_008066c8(s32 result, const char* name);
// Probably says whether an event of the SDK is signalled, and takes the signal.
bool FUN_00808490(s32* event);

// Probably widens a path, and gives the number of characters.
u32 FUN_001015d0(wchar_t* dst, const char* src, u32 size);
// Probably narrows one.
u32 FUN_0010165c(char* dst, const wchar_t* src, u32 size);

// Probably a path in the SDK's forms. Only what MtFile calls is declared; the names are ours.
class Unk00611490 {
  public:
    Unk00611490(const char* path, u32 unk); // probably converts the path

    char unk00[0x106];
    wchar_t unk106[0x105];
};

// Probably the SDK's nn::fs::Directory: only what MtFile calls is declared. Named after its vtable; the names of its
// members are ours.
class Unk00863430 {
  public:
    Unk00863430() {
        unk04.value = 0;
    }
    virtual ~Unk00863430();

    s32 open(const wchar_t* path) {
        return nn::fs::FUN_003219c4(&unk04, path);
    }
    s32 read(s32* count, Unk00321a50* files, s32 num) {
        return nn::fs::FUN_00321a50(count, unk04, files, num);
    }
    void close() {
        nn::fs::FUN_00321960(unk04);
        unk04.value = 0;
    }

    Handle unk04; // probably the system's handle
};

// Probably a file.
class MtFile : public MtObject {
    MT_CLASS(MtFile)

    class ReaderThread;    // reads on another thread
    class SdmcEventThread; // watches the SD card; named after what the thread is called

    // What FUN_0060ec64 finds about a file. The members that have a name are those of its properties.
    class FileInfo : public MtObject {
        MT_CLASS(FileInfo)

        FileInfo();
        virtual ~FileInfo();
        virtual void vf10(MtPropertyList* list);

        bool FUN_0060e7fc(const char* path); // probably finds it on device 0, and says whether it did
        s32 FUN_0060ec64(const char* path);  // probably finds it on any other device, and returns an error
        bool FUN_006116e4(const char* path); // probably looks with whichever of the two fits
        void FUN_0061131c();                 // probably closes what unk40 holds

        u64 mSize;
        MtString mName;
        MtString unk14;
        u32 mAttr;
        u64 mCreation;   // a time
        u64 mLastAccess; // a time
        u64 mLastWrite;  // a time
        MtString unk38;
        u32 unk3C;
        Unk00863430* unk40; // the directory that a search goes through
    };

    // With a path it also opens the file. In the mode, bit 0 asks to read, bit 1 to write and bit 2 to read on
    // another thread.
    MtFile(const char* path = 0, u32 mode = 0);
    virtual ~MtFile();
    virtual bool vf18(const char* path, u32 mode); // probably opens the file, and says whether it did
    virtual void vf1C();                           // closes it
    virtual u32 vf20(void* dst, u32 size);         // reads
    virtual u32 vf24(void* dst, u32 size);         // reads on another thread, where the mode asks for it
    virtual void vf28();                           // ends the thread that reads
    virtual u32 vf2C(const void* src, u32 size);   // writes
    virtual u32 vf30(s32 offset, u32 origin);      // moves the position, from origin 1 start, 2 current, 3 end
    virtual u32 vf34();                            // the position
    virtual u32 vf38();                            // the length
    virtual void vf3C();
    virtual bool vf40(); // whether it can be read
    virtual bool vf44(); // whether it can be written
    virtual bool vf48(); // whether it reads on another thread

    // What the path begins with: 1 for "sdmc:", 2 for "data:", 3 for "extdata:", else 0.
    static u32 FUN_0060f124(const char* path);
    // Probably renames a file on a device other than 0, by copying it, and says whether it did.
    static bool FUN_0061019c(const char* from, const char* to);
    // Probably copies a file and returns an error.
    static s32 FUN_00610848(const char* from, const char* to);
    // Probably turns a result of the SDK into an error of its own, by the device.
    static s32 translateNativeError(s32 result, u32 device);

    // Probably says whether a file is there, and returns an error.
    static s32 FUN_0060f5e4(const char* path, bool* exists);
    static s32 FUN_0060f64c(const char* path, u32 size); // probably creates a file, and returns an error
    static char* FUN_0060f6c0();                         // probably the path that others start from
    static void FUN_0060f6cc(const char* path);          // probably sets it
    static bool FUN_0060f6dc(const char* path);          // probably makes a directory, and says whether it did
    static s32 FUN_006118ec(const char* path);           // probably removes a file
    static s32 FUN_0060fc58(const char* path);           // probably makes the directories that a path goes through
    static s32 FUN_0060fe7c(const char* path);           // probably removes a directory and all that is in it
    // Probably removes a file on a device other than 0, and says whether it tried.
    static bool FUN_00610424(const char* path);
    static bool FUN_00610488(const char* path); // probably says whether a file or a directory is there

    s32 FUN_0060f2f8();         // probably reads the length again, and returns it or an error
    s32 FUN_0060f4b0(u32 size); // probably sets the length, and returns an error
    void FUN_0060f4f8();        // what the thread that reads does

    // The names of the members are ours.
    MtFileHandle* mpHandle;
    u32 mMode;
    u32 mSize;
    u32 mPosition;
    char mPath[264];
    u32 mDevice; // as FUN_0060f124 gives it, 4 while nothing is open
    MtThread* mpReadThread;
    u8* mpReadBuffer;
    u32 mReadSize;
    u32 mReadPosition;
    bool mSeekDue;   // probably that the handle's position has to be set before the next use
    bool mReading;   // probably that the thread has been started
    bool mReadWhole; // probably that the thread reads with the calls of device 0

    // What each function does is probably what its comment says.
    s32 FUN_00610ad8(const char* path, u32 mode); // opens, any other device; returns an error
    s32 FUN_00610cdc(u8* dst, u32 size);          // reads, any other device

  private:
    // What each function does is probably what its comment says.
    bool FUN_00610520(const char* path, u32 mode); // opens, device 0
    u32 FUN_006106ac(u8* dst, u32 size);           // reads, device 0
    u32 FUN_0061077c(s32 offset, u32 origin);      // moves, device 0
    s32 FUN_00610e04(s32 offset, u32 origin);      // moves, any other device
    u32 FUN_0060f1dc(u8* dst, u32 size);           // starts a read, device 0
    s32 FUN_0060f368(u8* dst, u32 size);           // starts a read, any other device
    s32 FUN_0061177c(const u8* src, u32 size);     // writes, any device but 0

    void waitForRead() {
        if (mMode & 4) {
            vf28();
        }
    }
};

#endif
