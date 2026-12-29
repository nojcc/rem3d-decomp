#include "engine/sMain.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk008be7a0.h"
#include "sdk/svc.h"

#include <string.h>

const char* sMain::mBuildVersion = DAT_008a4bd2;
sMain* volatile sMain::mpInstance;

void sMain::FUN_00607f24() {
    unk40 = unk38;
    unk48 = 0;
    mDeltaTime = 1.0f;
    mDelayFrame = 0.0f;
}

void sMain::FUN_00607f54() {
    const u64 time = 0;
    unk20 = unkF0.restart();
    mTimer = time;
    mFrameTimer = time;
}

void sMain::setFrameWait(s8 wait) {
    mFrameWait = wait;
    FUN_00607f24();
}

void sMain::FUN_00608010() {
    MtPerformance& clock = unkF0.unk10;
    clock.init();
    clock.update();
}

static inline void restart(MtPerformance* clock, s64 count) {
    clock->init();
    clock->update(count);
}

void sMain::FUN_006080a8() {
    MtPerformanceCounter& counter = unkF0.unk10.unk20;
    f64 since = unkF0.unk10.unk08 - unkF0.unk4;
    s64 last = counter.unk08;
    s64 ticks = counter.unk18;
    s64 now;
    FUN_001254cc(&now);
    unk270 = now - last;
    unk278 += unk270;
    restart(&unkF0.unk10, now - ticks);
    unk48 = now - ticks;
    unkF0.unk4 = (f32)unkF0.unk10.unk08 - (f32)since;
}

bool sMain::FUN_006081d8() {
    u32 id = getCurrentThreadId();
    return unk70 == id;
}

void sMain::setJobThreadNum(u32 num) {
    if (num == 0) {
        num = 1;
    }
    mJobThreadNum = mCPULogicalProcessorNum < num ? mCPULogicalProcessorNum : num;
}

s32 sMain::FUN_00608c80() {
    u32 id = getCurrentThreadId();
    return unk70 == id ? 0 : -1;
}

s8 sMain::getFrameWait() const {
    return mFrameWait;
}

u32 sMain::FUN_00608cd0() {
    return mJobThreadNum;
}

void sMain::FUN_00608cd8() {
    unk54 = true;
}

#ifdef NON_MATCHING
sMain::sMain() {
    unk10 = true;
    mpInstance = this;
    unk59 = false;
    MtDTI::FUN_00478ca4();
    mCPUCoreNum = 1;
    mCPUCaps = 0;
    unk16C = false;
    unk16D = false;
    mCPULogicalProcessorNum = 1;
    unk38 = 0;
    unk48 = 0;
    unk40 = 0;
    mDelayFrame = 0.0f;
    mDelayJobThreadNum = 0;
    mDelayJobWritePt = 1;
    mDelayJobReadPt = 1;
    unk54 = false;
    unk55 = false;
    unk74 = 0;
    mFps = 60.0f;
    mMaxFps = 3000.0f;
    mFrameWait = false;
    unk70 = getCurrentThreadId();
    mTimer = 0;
    unk20 = 0;
    mFrameTimer = 0;
    unk50 = 0;
    mPause = false;
    mDeltaTime = 1.0f;
    unk58 = false;
    mGlobalSpeed = 1.0f;
    mDeltaTimeLimite = 16.0f;
    mDeltaTimeBorder = 100.0f;
    unk270 = 0;
    unk278 = 0;
    unk280 = 0;
    unk288 = 0;
    u32 threads = mCPULogicalProcessorNum;
    unk80 = threads;
    if (threads >= 4) {
        threads--;
        unk80 = threads;
    }
    mJobThreadNum = threads;
    memset(unkBC, 0, sizeof(unkBC));
    memset(unkD4, 0, sizeof(unkD4));
    unkF0.reset();
    if (Unk008be7a0* unk = DAT_008be7a0) {
        unk->FUN_00470ae8(
            0x40, MtProperty(this, "JobThread", MtProperty::TYPE_U32, &sMain::FUN_00608cd0, &sMain::setJobThreadNum), 1,
            mCPULogicalProcessorNum, 0, 0);
    }
    FUN_00607f54();
}
#endif

#ifdef NON_MATCHING
void sMain::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Main", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "FrameRate", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mFps", &mFps, MtProperty::ATTR_100 | MtProperty::ATTR_200));
    list->FUN_002234b8(MtProperty(this, "mActualFps", &mActualFps, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMaxFps", &mMaxFps, MtProperty::ATTR_100 | MtProperty::ATTR_200));
    list->FUN_002234b8(MtProperty(this, "mFrameWait", MtProperty::TYPE_BOOL, &sMain::getFrameWait, &sMain::setFrameWait,
                                  MtProperty::ATTR_100 | MtProperty::ATTR_200));
    list->FUN_002234b8(MtProperty(this, "Time", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mTimer", &mTimer, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mFrameTimer", &mFrameTimer, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mDeltaTime", &mDeltaTime, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeLimite", &mDeltaTimeLimite, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeBorder", &mDeltaTimeBorder, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mDelayFrame", &mDelayFrame, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mGlobalSpeed", &mGlobalSpeed, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mPause", &mPause, 0));
    list->FUN_002234b8(MtProperty(this, "ResetFrame", static_cast<MtProperty::Func>(&sMain::FUN_00607f24),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "ResetTimer", static_cast<MtProperty::Func>(&sMain::FUN_00607f54),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    // The constant table also holds these two functions, and nothing reads them: probably two more events that were
    // compiled and then dropped. These locals stand in for them.
    MtProperty unused0(this, "", static_cast<MtProperty::Func>(&sMain::FUN_00609310), 0xa);
    MtProperty unused1(this, "", static_cast<MtProperty::Func>(&sMain::FUN_00608cd8), 0xa);
    list->FUN_002234b8(MtProperty(this, "System", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mJobThreadNum", MtProperty::TYPE_U32, &sMain::FUN_00608cd0,
                                  &sMain::setJobThreadNum, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDelayJobThreadNum", &mDelayJobThreadNum,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mDelayJobWritePt", &mDelayJobWritePt, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mDelayJobReadPt", &mDelayJobReadPt, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mBuildVersion", &mBuildVersion, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCPUCaps", &mCPUCaps, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mCPUCoreNum", &mCPUCoreNum, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCPULogicalProcessorNum", &mCPULogicalProcessorNum,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

#ifdef NON_MATCHING
static inline s64 milliSeconds(s64 ms) {
    return 1000000 * ms;
}

void sMain::vf1C() {
    unk80 = mJobThreadNum;
    if (mPause && unk50) {
        unk50--;
    } else {
        unk50 = 0;
    }

    mActualFps = unkF0.update();
    FUN_00608010();

    s64 frequency = unkF0.unk10.unk50.unk8;
    s64 now = unkF0.unk10.unk20.unk08;
    if (unk48 == 0) {
        unk48 = now;
    }
    if (unk48 > now) {
        unk48 = now;
    }

    mTimer = (now - unk20) * 1000 / frequency;
    if (mTimer > 0x00ffffffffffffffULL) {
        mTimer -= 0x00ffffffffffffffULL;
    }
    mFrameTimer = (s64)mFps * mTimer / 1000;
    unk280 = (s64)(now - unk20 - unk278) * 1000 / frequency;
    if (unk280 > 0x00ffffffffffffffULL) {
        unk280 -= 0x00ffffffffffffffULL;
    }
    unk288 = (u32)((s64)mFps * (s64)unk280 / 1000);

    unk38 += (s64)((f64)(now - unk48) * mFps);
    unk48 = now;

    if (mFrameWait) {
        while (unk38 < unk40) {
            FUN_008085f4(milliSeconds(1));
            s64 count = unkF0.unk10.update();
            unk38 += (s64)((f64)(count - unk48) * mFps);
            unk48 = count;
        }
        mDeltaTime = 1.0f;
        unk40 += frequency;
        if (unk38 > unk40) {
            unk38 = unk40;
        }
    } else {
        mDeltaTime = (f32)(unk38 - unk40) / (f32)frequency;
        f32 limit = mFps / mMaxFps;
        f32 wait = 1000.0f / mFps * (limit - mDeltaTime);
        if (wait >= 2.0f) {
            FUN_008085f4(milliSeconds((u32)wait - 1));
        }
        while (mDeltaTime < limit) {
            s64 count = unkF0.unk10.update();
            unk38 += (s64)((f64)(count - unk48) * mFps);
            unk48 = count;
            mDeltaTime = (f32)(unk38 - unk40) / (f32)frequency;
        }
        mDeltaTime = mDeltaTime > 0.0f ? mDeltaTime : 0.0f;
        if (mDeltaTime > mDeltaTimeBorder) {
            mDelayFrame += mDeltaTime - 1.0f;
            mDeltaTime = 1.0f;
            unk40 = unk38;
        }
        mDeltaTime = mDeltaTime > mDeltaTimeLimite ? mDeltaTimeLimite : mDeltaTime;
        unk40 += (s64)((f64)frequency * mDeltaTime);
    }
    mDeltaTime *= mGlobalSpeed;
}
#endif

void sMain::FUN_00609310() {
    unk50 = 2;
}

void sMain::vf2C() {
    if (!unk59) {
        unk59 = true;
    }
}

void sMain::FUN_00609334() {
    unk55 = true;
    unk54 = true;
}

MT_NEW_INSTANCE(sMain)

sMain::MyDTI sMain::DTI("sMain", dtiOf<cSystem>(), sizeof(sMain));

sMain::~sMain() {
    vf2C();
    mpInstance = 0;
}
