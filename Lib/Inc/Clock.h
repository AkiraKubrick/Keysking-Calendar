//
// Created by FilmFanatical on 25-8-24.
//
#ifndef CLOCK_H
#define CLOCK_H

#include "rtc.h"
#include "stm32f1xx_hal.h"
#include "time.h"

HAL_StatusTypeDef KK_RTC_SetTime(struct tm* time);
struct tm* KK_RTC_GetTime();
void KK_RTC_Init();

#endif //CLOCK_H
