#ifndef GAME_S_ACHIEVEMENT_H
#define GAME_S_ACHIEVEMENT_H

#include "engine/MtSingleton.h"
#include "game/Unk005f22e0.h"

namespace mercs {

// What of the achievements is saved, laid out like the members of sAchievement from unk26 on. The names are ours.
struct Unk00495ad4 {
    // Probably a date and time.
    struct Date {
        u32 year;
        u32 month;
        u32 day;
        u32 hour;
        u32 minute;
        u32 second;
    };

    char unlocked[50];
    Date unk34;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u32 unk60;
    u32 unk64;
    u32 unk68;
    char unk6C[12];
    char unk78[16];
    char unk88[3];
    char unk8B[8][10];
    char unkDB;
};

// The achievements. The counting functions take the total of what they count, or 0 to go by their own count.
class sAchievement : public MtSingleton<sAchievement> {
    MT_CLASS(sAchievement)

    static const u32 NUM = 50; // the name is ours

    sAchievement();
    virtual ~sAchievement();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // forgets everything
    virtual void vf1C();

    void FUN_00495ad4(const Unk00495ad4* save); // takes over what was saved
    s8 FUN_00495c18(u32 no);                    // whether achievement no is unlocked
    void FUN_00495c2c();                        // unlocks 44
    void FUN_00495c34(u32 no);                  // unlocks achievement no
    void FUN_00496d28();                        // unlocks what the mission that ended has earned
    void FUN_00496cfc();                        // probably starts a stage's record
    void FUN_00497398(Unk00495ad4* save);       // fills what is to be saved
    void FUN_004974dc(u32 num);
    void FUN_00497520(); // unlocks 22 once all the others are
    void FUN_00497584(u32 num);
    u32 FUN_004975a0(u32 no); // probably the message of achievement no
    u32 FUN_004975b8();       // how many are unlocked
    void FUN_004975e0(u32 num);
    void FUN_00497630(u32 num);
    void FUN_0049764c();
    void FUN_00497654(u32 num);
    void FUN_00497668(); // unlocks 18 once every skill but the last is at its second level or higher
    void FUN_004976e0(u32 num);
    void FUN_00497708(u32 num);
    void FUN_00497730(u32 no, u32 type); // probably records a kind of kill in a stage
    void FUN_00497894(u32 flags);
    void FUN_00497900(u32 num);
    void FUN_00497928(); // unlocks 17 once 15 skills are had
    void FUN_00497980(); // saves into the program's save data
    void FUN_00497998(u32 id);
    void FUN_004979fc(u32 num);
    void FUN_00497a24();
    void FUN_00497a2c(); // loads from the program's save data
    void FUN_00497a44();
    void FUN_00497a7c();
    void FUN_00497a84(u32 num);
    void FUN_00497aac();
    void FUN_00497ab4();
    void FUN_00497ac4();        // probably counts the days played in a row
    void FUN_00497f24(u32 num); // unlocks 15 from 10 on and 16 from 15 on
    void FUN_00497f5c();
    void FUN_00497f94(u32 id);
    s8 FUN_00498278(u32 no);

    // Whether num kinds of kill in stage no are recorded, from first on; the ninth is not asked for. The name is ours.
    bool isDone(u32 no, u32 first, u32 num) const {
        for (u32 i = first; i < num; i++) {
            if (i != 8 && !unkAF[no][i]) {
                return false;
            }
        }
        return true;
    }

    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u32 unk20;
    u8 unk24;
    u8 unk25;
    char unk26[NUM]; // for each achievement, whether it is unlocked
    Unk00495ad4::Date unk58;
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7C;
    u32 unk80;
    u32 unk84;
    u32 unk88;
    u32 unk8C;
    char unk90[12];
    char unk9C[16];
    char unkAC[3];
    char unkAF[8][10];
    char unkFF;
    Unk005e535c unk100;
};

// The pointer of sAchievement's instance, read as a plain pointer: getInstance's volatile read keeps the load before
// the argument in EmotionProvokeState::vf30, where the image has it after.
extern sAchievement* DAT_008d5830;

} // namespace mercs

#endif
