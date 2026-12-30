#ifndef ENGINE_S_SAVE_DATA_H
#define ENGINE_S_SAVE_DATA_H

#include "engine/MtSingleton.h"
#include "engine/MtThread.h"
#include "engine/Unk00267658.h"
#include "engine/Unk0089b074.h"
#include "engine/cSystem.h"
#include "sdk/svc.h"

// The object that keeps a handle of the main thread. The names are ours.
struct Unk008bebf4 {
    Handle mThread;
    bool unk4;
    bool unk5;
};
extern Unk008bebf4 DAT_008bebf4;

// Probably copies the eight bytes of a short name: it is eight byte loads and stores.
void FUN_00807058(char* dst, const char* src);

// Loads and saves the save data, on a thread of its own. The names of the members are ours.
class sSaveData : public cSystem {
    MT_CLASS(sSaveData)

    MT_PLAIN_SINGLETON(sSaveData)

    // One file that a task reads or writes. The name is ours.
    struct File {
        File() {
        }

        char mName[256];
        u8* mpBuffer;
        u32 mSize;
        u8 mFlags;
    };

    // The thread that runs the tasks.
    class WorkerThread : public MtThread {
      public:
        WorkerThread();
        virtual ~WorkerThread();
        virtual void vf18(); // the thread's loop

        bool isBusy() const {
            return unk78 != 0;
        }
        // Probably waits for the function it is running to be done.
        void waitIdle() {
            while (isBusy()) {
                sleepFor(milliSeconds(1));
            }
        }

        void (*unk78)(sSaveData* saveData); // probably the function to run
        sSaveData* unk7C;                   // what it is given
        Unk008083fc mWake;                  // probably raised when there is a function to run
        bool unk84;                         // probably set while the thread is to go on
    };

    // The kind gives the size of the data; only kind 2 uses the size.
    sSaveData(u32 kind, u32 size);
    virtual ~sSaveData();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C();

    // Probably these start tasks: each waits for the last one, chooses the archive and hands over what to do.
    s32 FUN_006a6910(File file, u32 archive, bool unk163);
    s32 FUN_006a6954();
    s32 FUN_006a9314(File file, u32 archive);
    s32 FUN_006a9350(File file, u32 archive, bool unk162, bool unk163);
    s32 FUN_006a83ac(const char* name, u32 archive); // probably counts the directories that have to be made
    // Probably says how much more room the files take, or gives an error.
    s32 FUN_006a71ec(u32 archive);
    s32 FUN_006a74f4(bool* unk);
    static void FUN_006a7378(sSaveData* saveData); // probably a task that checks and ends
    bool FUN_006a8a74(); // probably lets a task go on, after a wait where it is not on the main thread
    static void FUN_006a8258(sSaveData* saveData); // probably the task that only ends
    static void FUN_006a87c0(sSaveData* saveData); // probably the task that deletes an extra save data
    static void FUN_006a8bf4(sSaveData* saveData); // probably the task that reads the files
    void releaseFiles() {
        if (mpFiles) {
            DTI.FUN_008048e0()->memFree(mpFiles);
            mpFiles = 0;
        }
        mNumFiles = 0;
    }
    // Probably mounts the archive of this file and says whether the file exists.
    s32 FUN_006a8984(File file, u32 archive, bool* exists);

    void FUN_006a9244(u8 state);                                       // probably sets the state
    s32 FUN_006a957c(u32 type, const File* files, u32 count, u32 unk); // probably starts a task
    s32 FUN_006a939c(u32 type);                                        // probably runs one
    void FUN_006a6984();                                               // probably waits for the task to end
    void FUN_006a832c();                                               // probably closes the archive
    void FUN_006a7fcc();                                               // probably unmounts the archive
    bool FUN_006a6ef4(const char* name, u32 archive);                  // probably says whether the name can be used
    // Probably writes the path of the file in its archive. The third argument is not used.
    void FUN_006a7400(const char* name, u32 archive, const char* magic, s64 id, char* path, u32 size);
    s32 FUN_006a7ea8();           // probably mounts the save data afresh
    s32 FUN_006a7ec8();           // probably mounts the save data
    s32 FUN_006a8070(s64 id);     // probably mounts an extra save data
    void FUN_006a711c(s32 error); // probably reports how a task ended

    char unk11[15]; // starts with "MTFL200"
    s64 unk20;
    File* mpFiles;
    u32 mNumFiles;
    u32 unk30;
    s64 unk38;
    char unk40[253]; // probably a path
    u32 unk140;
    WorkerThread* mpThread;
    u8 mState;
    u32 unk14C;
    u8 mArchive; // probably which archive, 2 while none is chosen
    u32 mSize;
    u32* unk158;
    u32 unk15C;
    u8 unk160;
    bool unk161;
    bool unk162;
    bool unk163;
    bool unk164;
    bool unk165;
    bool unk166;
    Unk00267658 mLock;
};

#endif
