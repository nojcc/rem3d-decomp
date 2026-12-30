#ifndef GAME_UNK00611AD0_H
#define GAME_UNK00611AD0_H

#include "types.h"
#include <time.h>

namespace mercs {

// A time of the C library, read by the calendar. The calendar of the time converted last is kept, and each read
// converts again when another time was converted since. The names are ours.
class Unk00611ad0 {
  public:
    Unk00611ad0(); // the time now

    s32 getYear() const {
        update();
        return sCalendar.tm_year + 1900;
    }
    s32 getMonth() const { // from 1
        update();
        return sCalendar.tm_mon + 1;
    }
    s32 getDay() const {
        update();
        return sCalendar.tm_mday;
    }
    s32 getHour() const {
        update();
        return sCalendar.tm_hour;
    }
    s32 getMinute() const {
        update();
        return sCalendar.tm_min;
    }
    s32 getSecond() const {
        update();
        return sCalendar.tm_sec;
    }

  private:
    void update() const {
        if (sConverted != mTime) {
            convert();
        }
    }
    void convert() const; // makes sCalendar and sConverted this time's

    s64 mTime;

    static s64 sConverted;
    static tm sCalendar;
};

} // namespace mercs

#endif
