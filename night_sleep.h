#pragma once
#include <time.h>

// Keep the whole Casio reception window awake, including the last attempt.
inline long daytimeSleepSeconds(time_t now) {
  struct tm local;
  if (!localtime_r(&now, &local)) return 0;
  int minute = local.tm_hour * 60 + local.tm_min;
  if (minute < 5 * 60 + 20 || minute >= 23 * 60 + 30) return 0;
  local.tm_hour = 23;
  local.tm_min = 30;
  local.tm_sec = 0;
  local.tm_isdst = -1;
  time_t wake = mktime(&local);
  return wake > now ? (long)(wake - now) : 0;
}
