#include <string.h>

#include "engine/uMovie.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

static inline s64 milliSeconds(s64 ms) {
    return ms * 1000000;
}

// 00649200. Not matched: the registers of this, of the two halves of the sleep's argument and of its factor come out
// in another order. Its constant is the first of the file's table, which the property list reads past.
#ifdef NON_MATCHING
void uMovie::Player::Decoder::FUN_00649200() {
    if (unk88 >= 0 && unkC8) {
        if (unk114) {
            unkB8 = 3;
            do {
                FUN_008085f4(milliSeconds(1));
            } while (unkB8);
        }
        DAT_008be7e0->FUN_0068d00c(this, reinterpret_cast<void (MtObject::*)()>(&Decoder::FUN_00648c68));
        Unk0091bd2c::FUN_003a502c(unkC8);
        unkC8 = 0;
    }
}
#endif

void uMovie::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "DisplayLevel", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Pass", MtProperty::TYPE_U32, &uMovie::FUN_0064b05c, &uMovie::FUN_0064b064));
    list->FUN_002234b8(MtProperty(this, "mPriority", &mPriority));
    list->FUN_002234b8(MtProperty(this, "mSamplerState", &mSamplerState));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    cUnit::vf10(list);
}

void uMovie::vf3C() {
    mPlayer.FUN_00647ecc();
    if (isFix() || !(mBeFlag == 2 || mBeFlag == 1)) {
        return;
    }
    mBeFlag = 3;
}

void uMovie::vf18() {
}

u64 uMovie::Player::FUN_00646d90(Player* player) {
    return player->getLength();
}

u64 uMovie::Player::FUN_00646dac(Player* player) {
    return player->unk14C;
}

// 00646db8, 00646e3c and 0064712c are not matched. In each the original moves the length it has read to another
// register before it loads the position.
#ifdef NON_MATCHING
bool uMovie::Player::FUN_00646db8(Player* player) {
    return player->unk14C >= player->getLength();
}
#endif

bool uMovie::Player::FUN_00646de8(Player* player, u64 position) {
    u32 offset = static_cast<u32>(position);
    if (player->getLength() < offset) {
        return false;
    }
    if (player->unk138->vf4C(offset, 0) != offset) {
        return false;
    }
    player->unk14C = offset;
    return true;
}

#ifdef NON_MATCHING
bool uMovie::Player::FUN_00646e3c(Player* player, u8** data) {
    if (player->unk14C >= player->getLength()) {
        return false;
    }
    *data = player->unk13C;
    if (!player->unk148) {
        u32 size = player->getLength() < player->unk14C + player->unk144 ? player->getLength() - player->unk14C
                                                                         : player->unk144;
        player->unk148 = player->unk138->vf34(player->unk13C, size);
    } else if (player->unk140) {
        u32 rest = player->unk148 - player->unk140;
        u8* work = static_cast<u8*>(getMovieAllocator()->memAlloc(rest, 32));
        memcpy(work, player->unk13C + player->unk140, rest);
        memcpy(player->unk13C, work, rest);
        if (work) {
            getMovieAllocator()->memFree(work);
        }
        u32 size = player->unk144 - rest;
        if (player->getLength() < rest + size + player->unk14C) {
            size = player->getLength() - (player->unk14C + rest);
        }
        player->unk148 = player->unk138->vf34(player->unk13C + rest, size) + rest;
        player->unk140 = 0;
    }
    return true;
}
#endif

u32 uMovie::Player::FUN_00646ff0(Player* player) {
    if (!player->unk13C) {
        player->unk13C = static_cast<u8*>(getMovieAllocator()->memAlloc(player->unk144, 32));
    }
    return player->unk144;
}

// 00647040, FUN_00647040, is not written here.
#ifdef NON_MATCHING
bool uMovie::Player::FUN_0064712c(Player* player, u32 size) {
    if (player->unk14C + size > player->getLength()) {
        return false;
    }
    if (size) {
        if (player->unk148 == size) {
            player->unk148 = 0;
        } else {
            player->unk140 = size;
        }
        player->unk14C += size;
    }
    return true;
}
#endif

void uMovie::Player::vf10(MtPropertyList* list) {
}

void uMovie::vf20() {
    mPlayer.FUN_0064819c();
}

uMovie::Player::Decoder::~Decoder() {
    FUN_0064a91c();
}

void uMovie::Player::Decoder::vf10(MtPropertyList* list) {
}

uMovie::Player::Player() : unk04(0, 0) {
    unk138 = 0;
    unk13C = 0;
    unk140 = 0;
    unk144 = 0x1000;
    unk148 = 0;
    unk14C = 0;
    unk150 = false;
    unk154 = 0;
    unk158 = 0;
    unk15C = 0;
    unk160 = 0;
    unk164 = 0;
    unk168 = 0;
    unk16C = 0;
    unk170 = 0;
    unk174 = 0;
    unk178 = 0;
    unk17C = 0;
    unk180 = 1.0f;
    unk184 = 0;
    unk188 = 0;
    unk18C = false;
    unk18D = false;
    unk18E = false;
    unk18F = false;
    unk190 = false;
    unk198 = 0;
    unk19C = 0;
    unk1B8 = -1;
    memset(unk1A0, 0, sizeof(unk1A0));
}

u32 uMovie::FUN_0064b05c() {
    return mPass;
}

void uMovie::FUN_0064b064(u32 pass) {
    if (pass < 8) {
        mPass = pass;
    }
}

uMovie::uMovie() {
    mDrawMode = 1;
    mDrawView = 1;
    mPriority = 1;
    mPass = 6;
    mSamplerState = 1;
}

uMovie::~uMovie() {
}

// 006460d8. Not matched: the registers of the buffer and of the size of the first of the two reads come out swapped.
#ifdef NON_MATCHING
u32 uMovie::Player::AsyncReader::FUN_006460d8() {
    u32 size = 0;
    if (!mpFile) {
        return size;
    }
    mLock.FUN_0080a9f0();
    bool full = true;
    if (unk20 < unk10 && mpFile->vf38() > unk18) {
        size = unk10 - unk20;
        size = unk14 < size ? unk14 : size;
        if (mpFile->vf38() < unk18 + size) {
            size = mpFile->vf38() - unk18;
        }
        u8* buffer = mpBuffer;
        u32 end = unk1C + unk20;
        if (unk10 <= end) {
            end -= unk10;
        }
        u32 head = end + size > unk10 ? unk10 - end : size;
        mLock.FUN_0080aa64();
        mpFile->vf20(buffer + end, head);
        mpFile->vf20(buffer, size - head);
        mLock.FUN_0080a9f0();
        unk20 += size;
        unk18 += size;
        full = false;
        if (unk24 == 1) {
            full = isFull();
        }
    }
    if (full) {
        mpThread->suspend();
    }
    mLock.FUN_0080aa64();
    return size;
}
#endif

// 0064634c, vf54, is not written here: it makes the thread, whose constructor is not written.
// 006464c4. Not matched: the original calls FUN_0064627c here, and with only this call of it in the file the compiler
// puts it in place. The others are in functions that are not written.
#ifdef NON_MATCHING
u32 uMovie::Player::AsyncReader::vf34(void* dst, u32 size) {
    if (!mpFile || !size) {
        return 0;
    }
    mLock.FUN_0080a9f0();
    u32 total = 0;
    while (true) {
        u32 num = unk20 < size - total ? unk20 : size - total;
        if (num) {
            if (unk1C + num > unk10) {
                u32 head = unk10 - unk1C;
                memcpy(static_cast<u8*>(dst) + total, mpBuffer + unk1C, head);
                u32 tail = num - head;
                memcpy(static_cast<u8*>(dst) + total + head, mpBuffer, tail);
                unk1C = tail;
            } else {
                memcpy(static_cast<u8*>(dst) + total, mpBuffer + unk1C, num);
                unk1C += num;
            }
            total += num;
            unk20 -= num;
        }
        if (total >= size || mpFile->vf38() <= unk18) {
            break;
        }
        u32 want = unk10 < size - total ? unk10 : size - total;
        mLock.FUN_0080aa64();
        FUN_0064627c(want);
        mLock.FUN_0080a9f0();
    }
    bool more = !(unk24 == 1 && isFull());
    if (total && mpFile->vf38() > unk18 && more) {
        mpThread->resume();
    }
    mLock.FUN_0080aa64();
    return total;
}
#endif

u32 uMovie::Player::AsyncReader::vf4C(s32 offset, u32 origin) {
    u32 position = 0;
    if (!mpFile) {
        return position;
    }
    mLock.FUN_0080a9f0();
    switch (origin) {
        case 2:
            position = mpFile->vf30(offset, 3);
            break;
        case 0:
            position = mpFile->vf30(offset, 1);
            break;
        case 1:
            position = mpFile->vf30(offset, 2);
            break;
    }
    unk1C = 0;
    unk18 = position;
    unk20 = 0;
    mLock.FUN_0080aa64();
    return position;
}

void uMovie::Player::AsyncReader::FUN_0064627c(u32 size) {
    if (!mpFile || !size) {
        return;
    }
    size = clamp(size);
    while (true) {
        mLock.FUN_0080a9f0();
        bool buffered = isBuffered(size);
        mLock.FUN_0080aa64();
        if (buffered) {
            break;
        }
        FUN_008085f4(milliSeconds(1));
    }
}

void uMovie::Player::AsyncReader::vf2C() {
    if (mpThread) {
        delete mpThread;
        mpThread = 0;
    }
    if (mpFile) {
        mpFile->vf1C();
        mpFile = 0;
    }
    if (mpBuffer) {
        getMovieAllocator()->memFree(mpBuffer);
        mpBuffer = 0;
    }
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

// 0064682c. Not matched: the registers come out in another order.
#ifdef NON_MATCHING
void uMovie::Player::AsyncReader::FUN_0064682c() {
    if (!mpFile) {
        return;
    }
    mpThread->suspend();
    while (!mpThread->isResting()) {
        FUN_008085f4(milliSeconds(1));
    }
}
#endif

uMovie::Player::AsyncReader::~AsyncReader() {
    vf2C();
}

bool uMovie::Player::AsyncReader::vf18() {
    if (mpFile) {
        return mpFile->vf40();
    }
    return false;
}

bool uMovie::Player::AsyncReader::vf1C() {
    if (mpFile) {
        return mpFile->vf44();
    }
    return false;
}

u32 uMovie::Player::AsyncReader::vf48() {
    if (mpFile) {
        return mpFile->vf38();
    }
    return 0;
}

u32 uMovie::Player::AsyncReader::vf28() {
    mLock.FUN_0080a9f0();
    u32 position = unk18;
    mLock.FUN_0080aa64();
    return position;
}

MT_NEW_INSTANCE(uMovie)
MT_NEW_INSTANCE(uMovie::Player)
MT_NEW_INSTANCE(uMovie::Player::Decoder)
