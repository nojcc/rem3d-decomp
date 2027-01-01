#include "game/uMercePopokarimu.h"
#include "game/FrameTime.h"
#include "engine/MtPropertyList.h"
#include "game/cMercePopokarimuState.h"
#include "game/isLineBlocked.h"
#include "game/uMercePopokarimuThink.h"
#include "game/uMerceThink.h"

namespace mercs {

// The resources that a uMercePopokarimu loads.
extern const Unk004e8b24Entry DAT_008ac7b8[17];

#ifdef NON_MATCHING
// The original reaches the tuned values that the functions below read from one address, which takes their
// definitions in this file. They are declared elsewhere here, so each value is reached by its own address.

// The offsets of the constants the list reads differ too: functions not written yet precede them.
void uMercePopokarimu::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Popokarimu Alter", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this,
                                  "\x91\xd2\x8b@\x83^\x83"
                                  "C\x83}\x81[",
                                  &unk1388));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83^\x81[\x83\x93\x91\xd2\x8b@\x83^\x83"
                                  "C\x83}\x81[",
                                  &unk138C));
    list->FUN_002234b8(MtProperty(this, "\x95\xe0\x82\xab\x82\xc9\x82\xc8\x82\xe9\x94\xcd\x88\xcd", &DAT_008ac680));
    list->FUN_002234b8(MtProperty(this, "\x95\xe0\x82\xab\x82\xcc\x90\xf9\x89\xf1\x8ap\x93x", &DAT_008ac684));
    list->FUN_002234b8(MtProperty(this, "\x91\x96\x82\xe8\x82\xcc\x90\xf9\x89\xf1\x8ap\x93x", &DAT_008ac688));
    list->FUN_002234b8(MtProperty(this, "\x91\xab\x93\xa5\x82\xdd\x82\xcc\x90\xf9\x89\xf1\x8ap\x93x", &DAT_008ac68c));
    list->FUN_002234b8(MtProperty(this,
                                  "\x8dU\x8c\x82\x83`\x83"
                                  "F\x83"
                                  "b\x83N\x94\xcd\x88\xcd",
                                  &DAT_008ac690));
    list->FUN_002234b8(MtProperty(this, "\x89\xa3\x82\xe8\x82\xcc\x94\xbb\x92\xe8\x94\xcd\x88\xcd", &DAT_008ac694));
    list->FUN_002234b8(
        MtProperty(this, "\x83W\x83\x83\x83\x93\x83v\x82\xcc\x94\xbb\x92\xe8\x94\xcd\x88\xcd", &DAT_008ac698));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "b\x83V\x83\x85\x82\xcc\x94\xbb\x92\xe8\x94\xcd\x88\xcd",
                                  &DAT_008ac69c));
    list->FUN_002234b8(MtProperty(this, "\x83n\x83T\x83~\x82\xcc\x94\xbb\x92\xe8\x94\xcd\x88\xcd", &DAT_008ac6a0));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "C\x83u\x82\xcc\x94\xbb\x92\xe8\x94\xcd\x88\xcd",
                                  &DAT_008ac6a4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x88\xd0\x8a"
                                  "d\x8am\x97\xa6",
                                  &DAT_008ac6a8));
    list->FUN_002234b8(MtProperty(this,
                                  "\x94w\x8c\xe3\x8dU\x8c\x82\x83J\x83"
                                  "E\x83\x93\x83g",
                                  &DAT_008ac6ac));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83^\x81[\x83Q\x83"
                                  "b\x83g\x8dX\x90V",
                                  &DAT_008ac6b0));
    list->FUN_002234b8(MtProperty(this, "\x97\xa3\x97\xa4\x8e\x9e\x8a\xd4", &DAT_008ac6c0));
    list->FUN_002234b8(MtProperty(this, "\x92\x85\x97\xa4\x8e\x9e\x8a\xd4", &DAT_008ac6cc));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "b\x83V\x83\x85\x82\xcc\x89\xf1\x94\xf0\x8b\x97\x97\xa3",
                                  &DAT_008ac6d0));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "b\x83V\x83\x85\x82\xcc\x89\xf1\x94\xf0\x89\xa1\x92\xb7",
                                  &DAT_008ac6d4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "b\x83V\x83\x85\x82\xcc\x89\xf1\x94\xf0\x8d\x82\x82\xb3\x8f\xe3\x8c\xc0",
                                  &DAT_008ac6d8));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "b\x83V\x83\x85\x82\xcc\x89\xf1\x94\xf0\x8d\x82\x82\xb3\x89\xba\x8c\xc0",
                                  &DAT_008ac6dc));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "C\x83u\x82\xcc\x89\xf1\x94\xf0\x8b\x97\x97\xa3",
                                  &DAT_008ac6e0));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "C\x83u\x82\xcc\x89\xf1\x94\xf0\x89\xa1\x92\xb7",
                                  &DAT_008ac6e4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "C\x83u\x82\xcc\x89\xf1\x94\xf0\x8d\x82\x82\xb3\x8f\xe3\x8c\xc0",
                                  &DAT_008ac6e8));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83_\x83"
                                  "C\x83u\x82\xcc\x89\xf1\x94\xf0\x8d\x82\x82\xb3\x89\xba\x8c\xc0",
                                  &DAT_008ac6ec));
    list->FUN_002234b8(MtProperty(this, "\x97\xa3\x97\xa4\x82\xcc\x8am\x97\xa6", &DAT_008ac6b4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x8f\xe3\x8b\xf3\x83`\x83"
                                  "F\x83"
                                  "b\x83N\x83I\x83t\x83Z\x83"
                                  "b\x83g",
                                  &DAT_008ac6b8));
    list->FUN_002234b8(MtProperty(this,
                                  "\x8f\xe3\x8b\xf3\x83`\x83"
                                  "F\x83"
                                  "b\x83N\x8d\x82\x82\xb3",
                                  &DAT_008ac6bc));
    list->FUN_002234b8(MtProperty(this,
                                  "\x93V\x88\xe4\x83`\x83"
                                  "F\x83"
                                  "b\x83N\x83I\x83t\x83Z\x83"
                                  "b\x83g",
                                  &DAT_008ac6c4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x93V\x88\xe4\x83`\x83"
                                  "F\x83"
                                  "b\x83N\x8d\x82\x82\xb3",
                                  &DAT_008ac6c8));
    list->FUN_002234b8(MtProperty(this, "\x83\x8f\x81[\x83v\x90\xa7\x8c\xc0\x8e\x9e\x8a\xd4", &DAT_008ac6f0));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83\x8f\x81[\x83v\x90\xa7\x8c\xc0\x83^\x83"
                                  "C\x83}\x81[",
                                  &unk1390));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83\x8f\x81[\x83v\x83|\x83"
                                  "C\x83\x93\x83g\x94\xd4\x8d\x86",
                                  &unk1394));
    list->FUN_002234b8(MtProperty(this, "\x83\x8f\x81[\x83v\x82\xcc\x97L\x8c\xf8\x94\xcd\x88\xcd", &DAT_008ac6f4));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83\x8f\x81[\x83v\x83"
                                  "C\x83\x93\x91\xd2\x82\xbf\x8e\x9e\x8a\xd4",
                                  &DAT_008ac6f8));
    list->FUN_002234b8(MtProperty(this, "\x83\x8f\x81[\x83v\x8fk\x8f\xac\x8f\x8a\x97v\x8e\x9e\x8a\xd4", &DAT_008ac6fc));
    list->FUN_002234b8(MtProperty(this,
                                  "\x83\x8f\x81[\x83v\x83"
                                  "A\x83"
                                  "E\x83g\x91\xd2\x82\xbf\x8e\x9e\x8a\xd4",
                                  &DAT_008ac700));
    list->FUN_002234b8(MtProperty(this, "\x83\x8f\x81[\x83v\x8ag\x91\xe5\x8aJ\x8en\x8e\x9e\x8a\xd4", &DAT_008ac704));
    list->FUN_002234b8(MtProperty(this, "\x83\x8f\x81[\x83v\x8ag\x91\xe5\x8f\x8a\x97v\x8e\x9e\x8a\xd4", &DAT_008ac708));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

f32 uMercePopokarimu::vfD8(const Unk00498bf0& hit, f32 value) {
    if (hit.unk58 & 0x2000) {
        if (hit.unk58 & 0x100) {
            value *= 0.3f;
        } else if (!(hit.unk58 & 0x80)) {
            value *= 0.5f;
        }
    }
    if (hit.unk58 & 2) {
        value *= 0.4f;
    }
    return value;
}

#ifdef NON_MATCHING
// The order of the loads and sums that make the line differs too.
bool uMercePopokarimu::FUN_005130a0() {
    MtLineEnds line;
    line.unk00 = mPos + MtVector3(0.0f, DAT_008ac6b8, 0.0f);
    line.unk10 = line.unk00 + MtVector3(0.0f, DAT_008ac6b8 + DAT_008ac6bc, 0.0f);
    return isLineBlocked(line, 12);
}
#endif

void uMercePopokarimu::FUN_00513190() {
    unk1394 = 7;
}

#ifdef NON_MATCHING
// The original also loads the frame rate later and lays the cases out in another order.
void uMercePopokarimu::FUN_005131a0() {
    u32 state = mStateManager->unk3C;
    f32 value = sMain::getInstance()->mFps;
    switch (state) {
        case 5:
        case 6:
        case 7:
            value *= DAT_008ac688;
            break;
        case 8:
            value *= DAT_008ac68c;
            break;
        default:
            value *= DAT_008ac684;
            break;
    }
    if (getMotion(0)->mSequence[1] & 1) {
        FUN_004faed8(value, 0);
    }
}
#endif

void uMercePopokarimu::FUN_005133b4(u32 no) {
    if (no < 7) {
        mPos = DAT_008daa98[no];
    }
}

#ifdef NON_MATCHING
// The original also forms the address of the other's position first and loads the parts in another order.
bool uMercePopokarimu::FUN_00514100(const MtVector3& pos) {
    bool result = true;
    uCharaBase* other = FUN_004f9f58();
    if (other && (other->mPos - mPos).lengthSq() <= DAT_008ac6a4 * DAT_008ac6a4) {
        for (u32 i = 0; i < 2; ++i) {
            if (DAT_008148ac[i] > (pos - DAT_008dab08[i]).lengthSq()) {
                result = false;
                break;
            }
        }
        return result;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original loads the 1.0 between the two loads that reach the frame rate.
void uMercePopokarimu::FUN_005142d4() {
    if (unk1390 > 0.0f) {
        unk1390 -= toSeconds(mDeltaTime);
    }
}
#endif

#ifdef NON_MATCHING
// The order of the loads and sums that make the line differs too.
bool uMercePopokarimu::FUN_00514320() {
    MtLineEnds line;
    line.unk00 = mPos + MtVector3(0.0f, DAT_008ac6c4, 0.0f);
    line.unk10 = line.unk00 + MtVector3(0.0f, DAT_008ac6c4 + DAT_008ac6c8, 0.0f);
    return isLineBlocked(line, 12);
}
#endif

bool uMercePopokarimu::FUN_00514410(const Unk00514410* info) {
    if (*info->unk08 & 2) {
        return false;
    }
    return true;
}

#ifdef NON_MATCHING
// Which registers hold addresses and constants differs too.
bool uMercePopokarimu::FUN_00514428(MtVector3& pos) {
    bool found = false;
    f32 nearestSq = DAT_008ac6f4 * DAT_008ac6f4;
    for (u32 i = 0; i < 7; ++i) {
        MtVector3 place = DAT_008daa98[i];
        place.y += 10.0f;
        pos.y += 10.0f;
        f32 distanceSq = (place - pos).lengthSq();
        if (distanceSq < nearestSq) {
            if (!isWayBlocked(place, pos, 3)) {
                nearestSq = distanceSq;
                found = true;
                unk1394 = i;
            }
        }
    }
    return found;
}
#endif

void uMercePopokarimu::vf2C(cDraw* context) {
    uMerceEnemy::vf2C(context);
}

Unk004e8b24List uMercePopokarimu::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ac7b8;
    list.end = DAT_008ac7b8 + 17;
    return list;
}

void uMercePopokarimu::vf3C() {
    uMerceEnemy::vf3C();
    if (unk1220) {
        unk1220->vf3C();
        unk1220 = 0;
    }
}

uMercePopokarimu::~uMercePopokarimu() {
}

} // namespace mercs
