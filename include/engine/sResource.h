#ifndef ENGINE_S_RESOURCE_H
#define ENGINE_S_RESOURCE_H

#include "engine/cResource.h"
#include "engine/MtString.h"
#include "engine/Unk0089b074.h"
#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

class MtStream;
class rVramLoadList;

// Loads and keeps the resources.
class sResource : public cSystem {
    MT_CLASS(sResource)

    // What is kept of each resource class. The names of mAttr and mExt are the property names; mpDTI's is ours.
    class TypeInfo : public MtObject {
        MT_CLASS(TypeInfo)

        TypeInfo() : mAttr(0), mExt(0), mpDTI(0) {
        }
        virtual void vf10(MtPropertyList* list);

        // What the property list shows of the registration; the setters do nothing. The names of these are ours.
        const char* getName() const;
        void setName(const char* name);
        const char* getSuper() const;
        void setSuper(const char* name);
        u32 getSize() const;
        void setSize(u32 size);

        u32 mAttr;
        const char* mExt; // the extension of the class's files
        const MtDTI* mpDTI;
    };

    // Probably starts the system; what the two numbers are is not known. The factory passes 0x100000 and 0x28000.
    sResource(u32 unk0, u32 unk1);
    virtual void vf10(MtPropertyList* list);
    virtual ~sResource();
    virtual void vf18(); // calls vf28 64 times
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    // Probably loads the resource of a class at a path.
    virtual cResource* vf30(const MtDTI& dti, const char* path, u32 mode);
    // Probably loads the resource of a class at a path from a stream.
    virtual cResource* vf34(MtStream& stream, const MtDTI& dti, const char* path, u32 quality);
    virtual cResource* vf38(u64 id);        // probably the resource that has the ID, with a reference added
    virtual void vf3C(cResource* resource); // probably releases it

    // Probably where resources are taken from on another computer. The names of mEnable, mPCName and mFolderName are
    // the property names.
    class RemoteInfo : public MtObject {
        MT_CLASS(RemoteInfo)

        RemoteInfo() : mEnable(false) {
            mPCName[0] = '\0';
            mFolderName[0] = '\0';
            unk88 = 0;
            unk8C = 0;
        }
        virtual ~RemoteInfo() {
        }
        virtual void vf10(MtPropertyList* list);

        // The getters and setters of the two names.
        const char* getPCName();
        void setPCName(const char* name);
        const char* getFolderName();
        void setFolderName(const char* name);

        bool mEnable;
        char mPCName[64];
        char mFolderName[64];
        u32 unk88; // the length of mPCName
        u32 unk8C; // the length of mFolderName
    };

    // A link in the list of the lists of resources to load into video memory. The names are ours.
    struct VramLoadNode {
        rVramLoadList* mpList;
        VramLoadNode* mpNext;
        VramLoadNode* mpPrev;
    };

    // The names of the members are ours.
    cResource* FUN_005e5374(const MtDTI& dti, u32 mode); // probably loads the resource a class is made with
    static MtAllocator* FUN_006a36f4();                  // the class's allocator
    void FUN_006a33e4();                                 // what the button "Build Archive" calls
    void FUN_006a39d0(cResource* resource, u32 probe);   // takes a resource out of the table by its ID
    void FUN_006a478c(rVramLoadList* list);              // adds to the lists
    void FUN_006a4aa0(rVramLoadList* list);              // takes out of them
    void FUN_006a4a18(); // probably, on the thread that loads, waits while another has asked it to stop
    void FUN_006a4b30(); // probably lets loading go on
    void FUN_006a4b44(u32 value);
    void FUN_006a4b58();                                // probably stops loading, waiting until it has stopped
    void FUN_006a4cac(cResource* resource);             // adds a reference
    void FUN_006a3144(char* path, cResource* resource); // probably writes the resource's file name
    void FUN_006a3348(cResource* resource, u32 probe);  // probably puts a resource into the table
    // Probably three ways to make the resource of a class that the table does not have.
    cResource* FUN_006a3700(const MtDTI& dti, const char* path, u64 id, u32 mode);
    cResource* FUN_006a5ad4(const MtDTI& dti, const char* path, u64 id, u32 mode);
    cResource* FUN_006a5c5c(const MtDTI& dti, const char* path, u32 size, u32 quality);
    bool FUN_006a4bdc(u64 id);                      // whether one of the lists has the ID
    cResource* FUN_006a5a00(u64 id, u32 probe);     // the resource in the table that has the ID
    void FUN_006a4504(const MtDTI& parent);         // probably notes what is kept of each class derived from one
    void FUN_006a47fc(const char* path);            // probably sets the directory that the resources are found in
    static void FUN_006a3a70(sResource* resources); // probably the thread that loads
    // Whether something is being loaded, probably. The name is ours.
    bool isLoading() {
        FUN_0064eee4();
        bool loading = unkD0BC || unkD074;
        FUN_0064ef7c();
        return loading;
    }

    // What is kept of a class of resources, or zero. The name is ours.
    TypeInfo* findTypeInfo(const MtDTI* dti) {
        for (u32 i = 0; i < mTypeNum; ++i) {
            const MtDTI* entry = mTypeInfo[i].mpDTI;
            if (entry == dti) {
                return &mTypeInfo[i];
            }
        }
        return 0;
    }

    MT_PLAIN_SINGLETON(sResource)

    // Where a member has a property, the name is the property's.
    TypeInfo mTypeInfo[1024];
    u32 mTypeNum;
    MtString mRootDirectory;
    MtString mResourcePath;
    MtString mNativePath;
    MtString mResourceFolder;
    MtString mNativeFolder;
    cResource* mpResources[2048][4]; // the resources by the low bits of their IDs
    char unkC02C[4];
    bool mOptimizeEnable;
    bool mBuildComplete;
    char unkC032;
    bool unkC033;
    bool unkC034; // asks the thread that loads to end, probably
    bool mAutoUpdate;
    char unkC036[0xa];
    u32 unkC040; // probably the id of the thread that loads
    char unkC044[0xc];
    Unk008083fc unkC050; // probably wakes the thread that loads
    u32 mLoaderWaitTime;
    u32 mLoaderActiveTime;
    bool unkC05C;
    bool unkC05D;
    u32 mVramLoadNum;
    VramLoadNode* mpVramLoadTop;
    VramLoadNode* mpVramLoadNodes;
    VramLoadNode** mppVramLoadFree; // the nodes, those in use first
    char unkC070[4];
    cResource* mpLoadQueue[0x400]; // the resources to load
    u32 unkD074;                   // how many are in mpLoadQueue
    char unkD078[0x40];            // the path of the resource that is being loaded
    u32 unkD0B8;                   // and its attributes
    bool unkD0BC;
    char unkD0BD[0x18053];
    s32 unk25110; // counts the resources that have been loaded, for mTag
    char unk25114[4];
};

// Probably the resource system's copy of a resource whose attributes have bit 3.
cResource* FUN_006a3634(sResource* resources, cResource* res, u32 mode);

#endif
