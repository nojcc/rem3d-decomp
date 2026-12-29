#include "engine/Member.h"

#include "engine/MtPropertyList.h"

namespace nNetwork {

MT_NEW_INSTANCE(Member)

Member::Member() {
    FUN_00678a08();
    mName = mInfo.mName;
    mMemberIndex = -1;
}

Member::~Member() {
}

void Member::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "MemberIndex", &mMemberIndex, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Name", &mName, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "PID", &mPID, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "ATTRIBUTE", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Valid", &mInfo.mValid, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Private", &mInfo.mPrivate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Host", &mInfo.mHost, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Self", MtProperty::TYPE_BOOL, &Member::isSelf, &Member::setSelf, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Entry", MtProperty::TYPE_BOOL, &Member::isEntry, &Member::setEntry,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Match", MtProperty::TYPE_BOOL, &Member::isMatch, &Member::setMatch,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Terminate", MtProperty::TYPE_BOOL, &Member::isTerminate, &Member::setTerminate,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Voice", MtProperty::TYPE_BOOL, &Member::isVoice, &Member::setVoice,
                                  MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "Mute", MtProperty::TYPE_BOOL, &Member::isMute, &Member::setMute, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    // The setter goes through a local: written in the call, or cast there, its address comes before the zeros in the
    // constant table, and the original has it after them.
    {
        void (Member::*set)(u32) = &Member::setGroup;
        list->FUN_002234b8(MtProperty(this, "GROUP", MtProperty::TYPE_U32, &Member::getGroup, set));
    }
    list->FUN_002234b8(MtProperty(this, "RTT", &mRTT, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "LossRate", &mLossRate, MtProperty::ATTR_READ_ONLY));
}

void Member::FUN_00678a08() {
    mInfo.FUN_001e1910();
    mPID = -1;
    mRTT = 0;
    mLossRate = 0.0f;
    mFlags = Flags();
}

bool Member::isSelf() const {
    return (mFlags.mAttr & ATTR_SELF) != 0;
}

void Member::setSelf(bool self) {
    if (self) {
        mFlags.mAttr |= ATTR_SELF;
    } else {
        mFlags.mAttr &= ~ATTR_SELF;
    }
}

bool Member::isEntry() const {
    return (mFlags.mAttr & ATTR_ENTRY) != 0;
}

void Member::setEntry(bool entry) {
    if (entry) {
        mFlags.mAttr |= ATTR_ENTRY;
    } else {
        mFlags.mAttr &= ~ATTR_ENTRY;
    }
}

bool Member::isMatch() const {
    return (mFlags.mAttr & ATTR_MATCH) != 0;
}

void Member::setMatch(bool match) {
    if (match) {
        mFlags.mAttr |= ATTR_MATCH;
    } else {
        mFlags.mAttr &= ~ATTR_MATCH;
    }
}

bool Member::isTerminate() const {
    return (mFlags.mAttr & ATTR_TERMINATE) != 0;
}

void Member::setTerminate(bool terminate) {
    if (terminate) {
        mFlags.mAttr |= ATTR_TERMINATE;
    } else {
        mFlags.mAttr &= ~ATTR_TERMINATE;
    }
}

bool Member::isVoice() const {
    return (mFlags.mAttr & ATTR_VOICE) != 0;
}

void Member::setVoice(bool voice) {
    if (voice) {
        mFlags.mAttr |= ATTR_VOICE;
    } else {
        mFlags.mAttr &= ~ATTR_VOICE;
    }
}

bool Member::isMute() const {
    return (mFlags.mAttr & ATTR_MUTE) != 0;
}

void Member::setMute(bool mute) {
    if (mute) {
        mFlags.mAttr |= ATTR_MUTE;
    } else {
        mFlags.mAttr &= ~ATTR_MUTE;
    }
}

u32 Member::getGroup() const {
    return mFlags.mGroup;
}

void Member::setGroup(u32 group) {
    mFlags.mGroup = group;
}

} // namespace nNetwork
