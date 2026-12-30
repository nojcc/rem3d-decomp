#include "game/sEnemy.h"
#include "engine/MtNew.h"
#include "engine/sMain.h"
#include "engine/sUnit.h"
#include "game/FrameTime.h"
#include "game/Unk005e47e8.h"
#include "game/classId.h"
#include "game/sCharaBase.h"
#include "game/sNetworkManage.h"
#include "game/uEnemyBase.h"
#include "game/uMerceEnemy.h"
#include "game/uPlayer.h"

namespace mercs {

// Declared only: the file's static initialiser, which sets them, is not written.
extern template class Unk00899720<sCharaBase>;
extern template class Unk00899720<sEnemy>;
extern template Unk00899464<uEnemyBase>::Iterator Unk00899464<uEnemyBase>::sNone;
extern template Unk00899464<sEnemy::Unk008919e0>::Iterator Unk00899464<sEnemy::Unk008919e0>::sNone;

// NON_MATCHING: the original also stores Unk00899554's vtable into the link. It would with a body in that class's
// destructor that does nothing, but an empty one leaves the store out. 19 words against 23.
#ifdef NON_MATCHING
sEnemy::Unk008919e0::~Unk008919e0() {
}
#endif

// Whether nothing about the character's flags keeps enemies from noticing it. The name is ours.
static inline bool isNoticeable(const uCharaBase* chara) {
    return !chara->unkCB0.test(1) && !chara->unkCB0.test(0) && !chara->unkCB0.test(5) && !chara->unkCB0.test(6) &&
           !chara->unkCB0.test(8) && !chara->unkCB0.test(9);
}

// Whether a time that is counted down has yet to run out. The name is ours.
static inline bool isRunning(f32 time) {
    return time > 0.0f;
}

MT_NEW_INSTANCE(sEnemy)

sEnemy::sEnemy() : unk70(0), unk74(0) {
    unk1C.clear();
    mLodHigMaxNum = 4;
    unk34 = 0;
    mLodMidMaxNum = 3;
    unk3C = 0;
    unk40.clear();
    unk54 = 0;
    mThinkCharaMax = 3;
    unk78 = 0;
    mThinkNetHostMax = 1;
    unk80 = 0;
    mThinkNetGestMax = 1;
    unk70 = new ((Unk00722300())) uEnemyBase*[mThinkNetHostMax];
    unk74 = new ((Unk00722300())) uEnemyBase*[mThinkNetGestMax];
    clearThink();
    unk88 = 0.0f;
    unk8C = 0.0f;
    unk90 = 0;
    unk94 = 0;
    mPlagaCount = 0;
    unk9C[0] = -1;
    unk9C[1] = -1;
    unkA4[0] = -1;
    unkA4[1] = -1;
    unkAC = 0;
    unkB0.clear();
    unk104.reset(new (16) cNetEnemySync);
    unk108 = 0.0f;
    unk10C = 0.0f;
    unk110 = 0;
}

sEnemy::~sEnemy() {
    if (unk70) {
        delete[] unk70;
        unk70 = 0;
    }
    if (unk74) {
        delete[] unk74;
        unk74 = 0;
    }
}

void sEnemy::vf18() {
    unk34 = 0;
    unk3C = 0;
    unk40.clear();
    clearThink();
    unk9C[0] = -1;
    unk9C[1] = -1;
    unkA4[0] = -1;
    unkA4[1] = -1;
}

void sEnemy::FUN_005702b0(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unk9C[i] == serial) {
            unk9C[i] = -1;
        }
    }
}

void sEnemy::FUN_005702d0(Unk00899590<uEnemyBase>* link) {
    if (unk40.find(link) == Unk00899464<uEnemyBase>::sNone) {
        unk40.pushBack(link);
    }
}

bool sEnemy::FUN_00570328(Unk00899590<uEnemyBase>* link) {
    return unk5C.contains(link);
}

void sEnemy::FUN_00570360(u32 player, u32 enemy) {
    if (player < 2) {
        unk9C[player] = enemy;
    }
}

void sEnemy::FUN_00570370(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unkA4[i] == serial) {
            unkA4[i] = -1;
        }
    }
}

void sEnemy::FUN_0057086c(Unk00899590<uEnemyBase>* link) {
    if (unk5C.size() < mThinkCharaMax && sNetworkManage::getInstance()->FUN_005e35cc()) {
        for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
            if (*it == link->get()) {
                return;
            }
        }
        unk5C.pushBack(link);
        if (sNetworkManage::getInstance()->FUN_005e37fc()) {
            if (link->get()->mpTarget == sNetworkManage::getInstance()->FUN_005e3894(0)) {
                for (s32 i = 0; i < mThinkNetHostMax; i++) {
                    if (!unk70[i]) {
                        unk70[i] = link->get();
                        break;
                    }
                }
            } else if (link->get()->mpTarget == sNetworkManage::getInstance()->FUN_005e3894(1)) {
                for (s32 i = 0; i < mThinkNetGestMax; i++) {
                    if (!unk74[i]) {
                        unk74[i] = link->get();
                        break;
                    }
                }
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: the original puts the 0 that unlinking stores in a register before it looks at what was found, and
// uses lr in the loops, where this saves two more registers. 20 words of 78 differ.
void sEnemy::FUN_005709c8(Unk00899590<uEnemyBase>* link) {
    Unk00899464<uEnemyBase>::Iterator it = unk5C.find(link);
    if (it != Unk00899464<uEnemyBase>::sNone) {
        unk5C.erase(it);
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        // Frees the first place that holds the link's enemy, or one with the first flag set.
        for (s32 i = 0; i < mThinkNetHostMax; i++) {
            if (unk70[i] && (unk70[i]->getSerialID() == link->get()->getSerialID() || unk70[i]->isFlag(1))) {
                unk70[i] = nullptr;
                break;
            }
        }
        for (s32 i = 0; i < mThinkNetGestMax; i++) {
            if (unk74[i] && (unk74[i]->getSerialID() == link->get()->getSerialID() || unk74[i]->isFlag(1))) {
                unk74[i] = nullptr;
                break;
            }
        }
    }
}
#endif

void sEnemy::FUN_00570b00(u32 player, u32 enemy) {
    if (player < 2) {
        unkA4[player] = enemy;
    }
}

void sEnemy::FUN_00570b10() {
    if (mThinkNetGestMax && unk74) {
        delete[] unk74;
        unk74 = 0;
        unk74 = new ((Unk00722300())) uEnemyBase*[mThinkNetGestMax];
    }
}

void sEnemy::FUN_00570b50() {
    if (mThinkNetHostMax && unk70) {
        delete[] unk70;
        unk70 = 0;
        unk70 = new ((Unk00722300())) uEnemyBase*[mThinkNetHostMax];
    }
}

bool sEnemy::FUN_00570b90(u32 player, u32 enemy, bool flag) {
    bool result = false;
    if (unk9C[player] == -1 || unk9C[player] == enemy) {
        uCharaBase* chara = sCharaBase::getInstance()->FUN_004ecb48(player);
        if (chara && isPlayerId(chara->FUN_006fc83c())) {
            bool inStatus2 = static_cast<uPlayer*>(chara)->mActiveStatus == 2;
            if (!(inStatus2 && !flag) && isNoticeable(chara)) {
                result = true;
            }
        }
    }
    return result;
}

#ifdef NON_MATCHING
// NON_MATCHING: the original trades two registers in the loop over the host's places and in the tests for no distance
// yet, and moves the distance into s0 after its last term, not before. 10 words of 170 differ.
void sEnemy::FUN_00570c30() {
    if (unk1C.begin() == unk1C.end()) {
        return;
    }
    uPlayer* player;
    if (!sNetworkManage::getInstance()->FUN_005e37fc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
    } else if (!FUN_005712f8()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(0);
    } else if (!FUN_005712bc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(1);
    } else {
        player = sNetworkManage::getInstance()->FUN_005e3894(FUN_005e47e8(0, 1));
    }
    if (!player) {
        return;
    }
    bool found = false;
    f32 nearest = -1.0f;
    Unk00899464<uEnemyBase>::Iterator best = Unk00899464<uEnemyBase>::sNone;
    u32 bestKind = 0;
    u32 bestNo = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk1C.begin(); it != unk1C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        uEnemyBase* enemy = *it;
        if (!enemy->unkCB0.test(0) && !(enemy->unkD34 & 0x80) && (enemy->unkD34 & 0x40) && !(enemy->unkD34 & 0x400) &&
            getIdGroup(enemy->FUN_006fc83c()) != ID_PLAGA) {
            const uCoord* other = *it;
            f32 distance = (player->getPos() - other->getPos()).lengthSq();
            u32 kind = (*it)->unk10FC & 0xff00;
            if (bestKind < kind) {
                bestKind = kind;
                best = it;
                found = true;
                nearest = distance;
            } else if (kind >= 0x100) {
                if (kind == bestKind) {
                    u32 no = (*it)->unk10FC & 0xff;
                    if (bestNo < no) {
                        bestNo = no;
                        nearest = distance;
                        best = it;
                        found = true;
                    } else if (bestNo == no && (nearest == -1.0f || nearest > distance)) {
                        nearest = distance;
                        best = it;
                        found = true;
                    }
                }
            } else if (bestKind == 0 && (nearest == -1.0f || nearest > distance)) {
                nearest = distance;
                best = it;
                found = true;
            }
        }
    }
    if (found) {
        (*best)->FUN_004f2e04(player, 5.0f);
    }
}
#endif

bool sEnemy::FUN_00570ed8(u32 player, u32 enemy) {
    bool result = false;
    if (unkA4[player] == -1 || unkA4[player] == enemy) {
        uCharaBase* chara = sCharaBase::getInstance()->FUN_004ecb48(player);
        if (chara && isPlayerId(chara->FUN_006fc83c()) && isNoticeable(chara)) {
            result = true;
        }
    }
    return result;
}

bool sEnemy::FUN_00570f5c(uCharaBase* target, uEnemyBase* enemy, f32 time, f32 time2) {
    bool result = true;
    if (sNetworkManage::getInstance()->FUN_005e37fc() && (!FUN_005712f8() || !FUN_005712bc())) {
        return false;
    }
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        if (*it != enemy && isRunning((*it)->unk1100)) {
            result = false;
            break;
        }
    }
    if (result) {
        if (!FUN_0057154c(target)) {
            result = false;
        } else {
            enemy->FUN_004f2e04(target, time);
            enemy->unk1100 = time2;
        }
    }
    return result;
}

#ifdef NON_MATCHING
// NON_MATCHING: the original tests the enemy's first flag without making a bool of it, adds the frame's time the other
// way round and keeps the squared distance in another register. 46 words of 98 differ.
void sEnemy::FUN_0057109c() {
    unk8C += sMain::getInstance()->mDeltaTime;
    if (unk8C > 10.0f) {
        unk8C = 0.0f;
        uEnemyBase* enemy = 0;
        f32 nearest = 10000.0f;
        uCharaBase* player = 0;
        for (u32 i = 0; i < 2; i++) {
            uCharaBase* chara = sCharaBase::getInstance()->FUN_004ecb48(i);
            if (chara) {
                s32 num = sUnit::mpInstance->FUN_00609790(10);
                cUnit* unit = sUnit::mpInstance->mMoveLine[10].mpTop;
                for (s32 j = 0; j < num; j++) {
                    if (unit) {
                        uEnemyBase* other = static_cast<uEnemyBase*>(unit);
                        if (!other->unkCB0.test(0) && (other->unkD34 & 0x40) && !(other->unkD34 & 0x400)) {
                            f32 distance = (chara->mPos - other->mPos).lengthSq();
                            if (distance < nearest) {
                                nearest = distance;
                                enemy = other;
                                player = chara;
                            }
                        }
                        unit = unit->mpNext;
                    }
                }
            }
        }
        if (nearest < 10000.0f && player && FUN_00571794(player) && enemy) {
            enemy->FUN_004f2e04(player, 3.0f);
        }
    }
}
#endif

void sEnemy::FUN_00571224(Unk00899590<Unk008919e0>* link) {
    Unk00899464<Unk008919e0>::Iterator it = unkB0.find(link);
    if (it != Unk00899464<Unk008919e0>::sNone) {
        unkB0.erase(it);
    }
}

bool sEnemy::FUN_005712bc() {
    s32 i = 0;
    while (i < mThinkNetGestMax) {
        if (!unk74[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_005712f8() {
    s32 i = 0;
    while (i < mThinkNetHostMax) {
        if (!unk70[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_00571334() {
    s32 count = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        count++;
        if (count >= mThinkCharaMax) {
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// NON_MATCHING: the original keeps the place of the target in r2 where this has it in r1, and the enemy's kind and the
// other's trade registers. 14 words of 75 differ.
void sEnemy::FUN_00571370(uEnemyBase* enemy) {
    bool found = false;
    if ((enemy->unk10FC & 0xff00) && enemy->mpTarget) {
        Unk00899464<uEnemyBase>::Iterator best = Unk00899464<uEnemyBase>::sNone;
        f32 nearest = (static_cast<uCoord*>(enemy->mpTarget)->mPos - enemy->mPos).lengthSq();
        for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
            if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
                break;
            }
            if (*it != enemy && (*it)->mpTarget && enemy->unk10FC == (*it)->unk10FC &&
                (static_cast<uCoord*>((*it)->mpTarget)->mPos - (*it)->mPos).lengthSq() < nearest) {
                best = it;
                found = true;
            }
        }
        if (found) {
            enemy->FUN_004f20c8(0x100);
            static_cast<uMerceEnemy*>(*best)->FUN_004f1e90(0x100);
        }
    }
}
#endif

bool sEnemy::FUN_0057149c() {
    bool found = false;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.mpLink == Unk00899464<uEnemyBase>::sNone.mpLink) {
            break;
        }
        if (it.getLink()->get()->unkD34 & 0x100) {
            return true;
        }
    }
    return found;
}

void sEnemy::FUN_005714f0() {
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        (*it)->FUN_004f20c8(0x100);
    }
}

void sEnemy::FUN_0057153c() {
    unk88 = 30.0f;
}

#ifdef NON_MATCHING
// Whether one of the places holds the enemy, or one with its serial ID. The name is ours.
static inline bool isAmong(uEnemyBase** places, s32 num, const uEnemyBase* enemy) {
    for (s32 i = 0; i < num; i++) {
        if (places[i] && places[i]->getSerialID() == enemy->getSerialID()) {
            return true;
        }
    }
    return false;
}

// NON_MATCHING: the original puts the 0 that each search starts from in r0 before the branch between them, reads each
// array only once it knows there is a place, and adds the position's offset to the other enemy's pointer.
// 29 words of 146 differ.
bool sEnemy::FUN_0057154c(uCharaBase* target) {
    bool found = false;
    if (!sNetworkManage::getInstance()->FUN_005e37fc()) {
        if (!FUN_00571334()) {
            return true;
        }
    } else if (!FUN_00571334() && FUN_005712f8() && FUN_005712bc()) {
        return true;
    }
    f32 farthest = -1.0f;
    Unk00899464<uEnemyBase>::Iterator best = Unk00899464<uEnemyBase>::sNone;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        if (sNetworkManage::getInstance()->FUN_005e37fc()) {
            if (target == sNetworkManage::getInstance()->FUN_005e3894(0)) {
                if (isAmong(unk74, mThinkNetGestMax, *it)) {
                    continue;
                }
            } else if (isAmong(unk70, mThinkNetHostMax, *it)) {
                continue;
            }
        }
        if ((*it)->unk10F8 <= 0.0f && (*it)->unk1100 <= 0.0f) {
            const uCoord* other = *it;
            f32 distance = (target->getPos() - other->mPos).lengthSq();
            if (farthest < distance || farthest == -1.0f) {
                farthest = distance;
                best = it;
                found = true;
            }
        }
    }
    if (found) {
        (*best)->FUN_004f2f14();
    }
    return found;
}

// NON_MATCHING: differs as FUN_0057154c does. 53 words of 136 differ.
bool sEnemy::FUN_00571794(uCharaBase* target) {
    bool found = false;
    if (!sNetworkManage::getInstance()->FUN_005e37fc()) {
        if (!FUN_00571334()) {
            return true;
        }
    } else if (!FUN_00571334() && FUN_005712f8() && FUN_005712bc()) {
        return true;
    }
    f32 farthest = -1.0f;
    Unk00899464<uEnemyBase>::Iterator best = Unk00899464<uEnemyBase>::sNone;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        if (sNetworkManage::getInstance()->FUN_005e37fc()) {
            if (target == sNetworkManage::getInstance()->FUN_005e3894(0)) {
                if (isAmong(unk74, mThinkNetGestMax, *it)) {
                    continue;
                }
            } else if (isAmong(unk70, mThinkNetHostMax, *it)) {
                continue;
            }
        }
        const uCoord* other = *it;
        f32 distance = (target->getPos() - other->mPos).lengthSq();
        if (farthest < distance || farthest == -1.0f) {
            farthest = distance;
            best = it;
            found = true;
        }
    }
    if (found) {
        (*best)->FUN_004f2f14();
    }
    return found;
}
#endif

#ifdef NON_MATCHING
// Counts a time in frames down, and returns whether it had run out before. The name is ours.
static inline bool countDown(f32* time) {
    if (*time > 0.0f) {
        *time -= sMain::getInstance()->mDeltaTime;
        if (*time <= 0.0f) {
            *time = 0.0f;
        }
        return false;
    }
    return true;
}

// NON_MATCHING: the original stores cRemoteCall's vtable as the call goes out of scope. It would with a body in that
// class's destructor that does nothing, but an empty one leaves the store out.
void sEnemy::vf1C() {
    u32 count = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk1C.begin(); it != unk1C.end(); ++it) {
        if (getIdKind((*it)->getDTI()->mID) != ID_PLAGA) {
            if (mLodHigMaxNum < ++count) {
                break;
            }
        }
    }
    unk34 = 0;
    unk3C = 0;
    FUN_00571fd4();
    if (sMain::getInstance()->isPaused()) {
        return;
    }

    if (unk40.begin() != unk40.end()) {
        uEnemyBase* enemy = *unk40.begin();
        if (enemy->unkD34 & 0x10) {
            enemy->FUN_004f20c8(4);
            enemy->FUN_004f20c8(8);
            enemy->FUN_004f20c8(0x10);
            Unk00899464<uEnemyBase>::Iterator found = unk40.find(&enemy->unkE3C);
            if (found != Unk00899464<uEnemyBase>::sNone) {
                unk40.erase(found);
            }
        } else if (enemy->unkD34 & 4) {
            enemy->FUN_004f1fb8();
            static_cast<uMerceEnemy*>(enemy)->FUN_004f1e90(8);
        }
    }

    if (unk108 > 0.0f) {
        unk108 -= sMain::getInstance()->mDeltaTime;
    } else {
        if (unk104.get() && sNetworkManage::getInstance()->FUN_005e37fc() &&
            sNetworkManage::getInstance()->FUN_005e35cc()) {
            cNetEnemySync::cEnemySyncData data;
            u32 num = unk5C.size();
            data.mDataSize = unk5C.size();
            Unk00899464<uEnemyBase>::Iterator it = unk5C.begin();
            for (u32 i = 0; i < num; i++, ++it) {
                data.mSerialID[i] = (*it)->unkCBC;
            }
            unk104->FUN_0025e3c0(unk104->unk2C, data, 4);
        }
        unk108 = 5.0f;
    }

    if (sNetworkManage::getInstance()->FUN_005e35cc()) {
        FUN_0057109c();
        for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
            if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
                break;
            }
            (*it)->FUN_004f2f6c();
        }
        if (unk5C.size() < mThinkCharaMax && countDown(&unk88)) {
            FUN_00570c30();
        }
    }

    for (Unk00899464<Unk008919e0>::Iterator it = unkB0.begin(); it != unkB0.end(); ++it) {
        if (it.mpLink == Unk00899464<uEnemyBase>::sNone.mpLink) {
            break;
        }
        Unk008919e0* wait = *it;
        if (wait->unk1C > 0.0f) {
            wait->unk1C -= toSeconds(sMain::getInstance()->mDeltaTime);
        } else {
            wait->unk18 = -1;
            wait->unk1C = 0.0f;
            sEnemy::getInstance()->FUN_00571224(&wait->unk04);
        }
    }

    if (unk10C > 0.0f) {
        unk10C -= toSeconds(sMain::getInstance()->mDeltaTime);
    } else {
        if (sNetworkManage::getInstance()->FUN_005e37fc() && sNetworkManage::getInstance()->FUN_005e35cc()) {
            Unk00899464<uEnemyBase>::Iterator it = unk5C.begin();
            u32 num = unk5C.size();
            if (unk110 >= num) {
                unk110 = 0;
            }
            for (u32 i = 0; i < num; i++, ++it) {
                if (unk110 == i) {
                    (*it)->FUN_004ef72c();
                }
            }
            unk110++;
        }
        unk10C = 1.0f;
    }
}
#endif

void sEnemy::FUN_00571e50(Unk00899590<uEnemyBase>* link) {
    unk1C.pushBack(link);
}

void sEnemy::FUN_00571e74(Unk00899590<uEnemyBase>* link) {
    Unk00899464<uEnemyBase>::Iterator it = unk1C.find(link);
    if (it != Unk00899464<uEnemyBase>::sNone) {
        unk1C.erase(it);
    }
}

} // namespace mercs
