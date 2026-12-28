#include <cassert>
#include <cstdlib>
#include "night_sleep.h"

int main() {
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
  tzset();
  // Both Italian DST transitions, including the repeated autumn hour.
  for (int month = 3; month <= 10; month += 7) {
    struct tm start = {};
    start.tm_year = 126;
    start.tm_mon = month - 1;
    start.tm_mday = month == 3 ? 29 : 25;
    start.tm_isdst = -1;
    time_t midnight = mktime(&start);
    int shift = month == 3 ? -3600 : 3600;
    time_t sleep = midnight + 19200 + shift;
    time_t wake = midnight + 84600 + shift;
    assert(daytimeSleepSeconds(midnight) == 0);
    assert(daytimeSleepSeconds(sleep - 1) == 0);
    assert(daytimeSleepSeconds(sleep) == 65400);
    assert(daytimeSleepSeconds(wake - 1) == 1);
    assert(daytimeSleepSeconds(wake) == 0);
  }
}
