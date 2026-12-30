#ifndef ENGINE_R_LT_SOUND_SOURCE_H
#define ENGINE_R_LT_SOUND_SOURCE_H

#include "engine/MtFile.h"
#include "engine/MtFileStream.h"
#include "engine/MtMemoryStream.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk00267658.h"
#include "engine/cResource.h"

#include <string.h>

// A sound's samples. They are read from the file as they are asked for, or held in memory. The names of the members are
// ours.
class rLtSoundSource : public cResource {
    MT_CLASS(rLtSoundSource)

    // The stream over the resource's own file. The name is ours.
    class Unk00861720 : public MtFileStream {
      public:
        static void* operator new(size_t size) throw() {
            return rLtSoundSource::DTI.FUN_008048e0()->memAlloc(size, 16);
        }
        static void operator delete(void* p) {
            rLtSoundSource::DTI.FUN_008048e0()->memFree(p);
        }

        virtual ~Unk00861720() {
        }

        MtFile mFile;
    };

    // What describes the samples. The names of the structure and of the members without a property are ours.
    struct Info {
        u32 mChannels;
        u32 mBitPerSample;
        u32 mBitRate;
        u32 mSampleRate;
        f32 mDuration;
        u32 mFormat;
        u32 unk18; // the size of the file
        u32 mSamples;
        u32 unk20; // probably where the loop starts, in samples
        u32 unk24; // probably where the loop ends
        u32 unk28;
    };

    // A decoder's state at a point of a channel. The names of these three structures and of their members are ours.
    struct AdpcmContext {
        u16 mPredScale;
        u16 mHistory1;
        u16 mHistory2;
    };
    // What a decoder starts from.
    struct AdpcmState {
        AdpcmContext mStart[2];
        AdpcmContext mLoop[2];
        AdpcmContext* mpContext; // the one of these for the buffer being filled, or 0
    };
    // A buffer to fill from the samples. The names of the members are ours.
    struct Request {
        u8* mpDst;
        u32 mDstSize;
        u32* mpPos; // where in the file the reading stands
        AdpcmState* mpState;
        u32 mSample; // the first sample to read
        u32 mSampleNum;
        u32 mByteNum;
        u8* mpWork; // for data that has to be rearranged
        u32 mWorkSize;
    };

    rLtSoundSource();
    virtual ~rLtSoundSource();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf2C(MtStream& stream);
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf40();
    virtual bool vf44();                          // reads all of it into memory
    virtual void vf48(u32* pos);                  // goes back to the first sample
    virtual void vf4C(u32* pos);                  // goes back to where the loop starts
    virtual u32 vf50() const;                     // where the loop starts in the file
    virtual void vf54();                          // empty in the vtable
    virtual u32 vf58() const;                     // where the samples start in the file
    virtual bool vf5C(void* dst, u32 size) const; // copies what a decoder starts from
    virtual void vf60(AdpcmState* state) const;   // probably gives back what vf5C set up
    virtual bool vf64(Request* request);          // probably fills a buffer that is played from
    virtual u32 vf68() const;                     // probably the size of that buffer
    virtual bool vf6C();                          // reads the file's header

    void FUN_00231e38(); // enters the lock that opening and closing take
    void FUN_00231eac(); // opens the file unless it is open, and counts the users
    // Reads size bytes at *pos, or at the resource's own position, and returns how many it read.
    u32 FUN_00231fe0(void* dst, u32 size, u32* pos);
    void FUN_002320bc();      // gives the file up, and closes it after its last user
    void FUN_002321ac();      // leaves the lock that opening and closing take
    u32 FUN_006c55e4() const; // the size of the samples

    // Probably whether it loops. The name is ours.
    bool isLoop() const {
        return mInfo.unk20 != mInfo.unk24;
    }

    // Moves a position. The name is ours.
    void seek(u32 position, u32* pos) {
        if (!pos) {
            pos = &mPos;
        }
        if (mInfo.unk18 <= position) {
            position = mInfo.unk18 - 1;
        }
        *pos = position;
    }

    Info mInfo;
    u32 mStreamPos; // where the open file stands
    u8* mpData;
    u32 mLoadedSize;
    u32 mPos;
    Unk00267658 mCriticalSection;
    Unk00861720* mpStream;
    u32 mOpenNum;
    bool mOwnsData;
};

// Samples in the DSP's ADPCM format: eight bytes hold 14 samples. A file holds the channels in turns of 256 bytes. The
// names of the members are ours.
class rLtSoundSourceADPCM : public rLtSoundSource {
    MT_CLASS(rLtSoundSourceADPCM)

    // The names of the structures and of their members are ours.
    struct Channel {
        u16 mCoef[16];
        u16 mGain;
        AdpcmContext mStart;
        AdpcmContext mLoop;
        u16 unk2E;
    };
    // The names of the members are ours.
    struct Header {
        u32 mMagic; // "MADP"
        u32 mVersion;
        u16 mChannels;
        u16 unk0A;
        u32 mSamples;
        u32 mSampleRate;
        u32 mLoopStart; // probably, like the next
        u32 mLoopEnd;
        u32 unk1C;
        u32 unk20;
        f32 mDuration;
    };

    rLtSoundSourceADPCM() {
        mAttr = 0x10;
        memset(mChannel, 0, sizeof(mChannel));
        mDataOffset = 0;
        mIsArranged = false;
    }
    virtual ~rLtSoundSourceADPCM();
    virtual const char* vf1C() const {
        return "mca";
    }
    virtual bool vf44();
    virtual u32 vf50() const;
    virtual u32 vf58() const;
    virtual bool vf5C(void* dst, u32 size) const;
    virtual bool vf64(Request* request);
    virtual u32 vf68() const;
    virtual bool vf6C();

    bool FUN_002f6b34(); // puts each channel of the loaded samples in one piece
    // Reads size bytes of samples of all channels to the request, past its position by offset.
    bool FUN_002f6dc4(Request* request, u32 offset, u32 size);
    u16* FUN_006cebb4(u32 channel) const; // a channel's coefficients, and what follows them

    Channel mChannel[2];
    u32 mDataOffset;
    bool mIsArranged; // whether each channel's samples are in one piece
};

#endif
