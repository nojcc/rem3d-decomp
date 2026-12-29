#ifndef ENGINE_MEMBER_H
#define ENGINE_MEMBER_H

#include "engine/MtPropertyList.h"
#include "engine/Unk001e1910.h"

namespace nNetwork {

// Probably one of the players of a network session. mMemberIndex, mName, mPID, mRTT and mLossRate are property labels
// with m in front; the names of mInfo and mFlags are ours.
class Member : public MtObject {
    MT_CLASS(Member)

    // The last word, which FUN_00678a08 clears as a whole. Its names are ours; the property GROUP reads mGroup.
    struct Flags {
        u32 mAttr : 16; // the ATTR bits
        u32 mGroup : 16;
    };

    // The bits of mAttr, named after the properties that read them.
    enum Attr {
        ATTR_SELF = 0x01,
        ATTR_ENTRY = 0x02,
        ATTR_MATCH = 0x04,
        ATTR_TERMINATE = 0x08,
        ATTR_MUTE = 0x10,
        ATTR_VOICE = 0x20
    };

    Member();
    virtual ~Member();
    virtual void vf10(MtPropertyList* list);

    void FUN_00678a08(); // empties the member

    bool isSelf() const;
    void setSelf(bool self);
    bool isEntry() const;
    void setEntry(bool entry);
    bool isMatch() const;
    void setMatch(bool match);
    bool isTerminate() const;
    void setTerminate(bool terminate);
    bool isVoice() const;
    void setVoice(bool voice);
    bool isMute() const;
    void setMute(bool mute);
    u32 getGroup() const;
    void setGroup(u32 group);

    s32 mMemberIndex;
    const char* mName; // the name in mInfo
    Unk001e1910 mInfo;
    s32 mPID;
    u32 mRTT;
    f32 mLossRate;
    Flags mFlags;
};

} // namespace nNetwork

#endif
