//
// Created by FilmFanatical on 25-8-24.
//
#include "main_task.h"

#define CURSOR_FLASH_INTERVAL 500

char weeks[7][10]={"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};

typedef enum {
    CalendarState_Normal, //普通模式
    CalendarState_Setting //设置模式
} CalendarState;

typedef enum {Year=0,Month,Day,Hour,Minute,Second} SettingState;

typedef struct {uint8_t x1;uint8_t y1;uint8_t x2;uint8_t y2;} CursorPosition;


CursorPosition cursor_Positions[6]={
{24+0*8,17,24+4*8,17},
{24+5*8,17,24+7*8,17},
{24+8*8,17,24+10*8,17},
{16+0*12,45,16+2*12,45},
{16+3*12,45,16+5*12,45},
{16+6*12,45,16+8*12,45},
};
CalendarState calendarState=CalendarState_Normal;
SettingState settingState=Year;

struct tm settingTime;

void OnKnobForward() {
    if (calendarState == CalendarState_Setting) {
        switch (settingState) {
            case Year:
                settingTime.tm_year++;
                break;
            case Month:
                settingTime.tm_mon=(settingTime.tm_mon+1)%12;
                break;
            case Day:
                settingTime.tm_mday=(settingTime.tm_mday)%31 +1;
                break;
            case Hour:
                settingTime.tm_hour=(settingTime.tm_hour+1)%24;
                break;
            case Minute:
                settingTime.tm_min=(settingTime.tm_min+1)%60;
                break;
            case Second:
                settingTime.tm_sec=(settingTime.tm_sec+1)%60;
                break;
        }
    }
}

void OnKnobBackward() {
    if (calendarState == CalendarState_Setting) {
        switch (settingState) {
            case Year:
                settingTime.tm_year--;
                if (settingTime.tm_year<70) {settingTime.tm_year=70;}
                break;
            case Month:
                settingTime.tm_mon=(12+settingTime.tm_mon-1)%12;
                break;
            case Day:
                settingTime.tm_mday=(29+settingTime.tm_mday)%31+1;
                break;
            case Hour:
                settingTime.tm_hour=(24+settingTime.tm_hour-1)%24;
                break;
            case Minute:
                settingTime.tm_min=(60+settingTime.tm_min-1)%60;
                break;
            case Second:
                settingTime.tm_sec=(60+settingTime.tm_sec-1)%60;
                break;
        }
    }
}

void OnKnobPressed() {
    if (calendarState== CalendarState_Normal) {
        settingTime= *KK_RTC_GetTime();
        settingState=Year;
        calendarState=CalendarState_Setting;
    }else {
        if (settingState == Second) {
            KK_RTC_SetTime(&settingTime);
            calendarState=CalendarState_Normal;
        } else {
            settingState++;
        }
    }
}

void showTime(struct tm* time) {
    char str[30];

    sprintf(str,"%d-%02d-%02d",time->tm_year+1900,time->tm_mon+1,time->tm_mday);
    OLED_PrintASCIIString(24,0,str,&afont16x8,OLED_COLOR_NORMAL);

    sprintf(str,"%02d-%02d-%02d",time->tm_hour,time->tm_min,time->tm_sec);
    OLED_PrintASCIIString(16,20,str,&afont24x12,OLED_COLOR_NORMAL);

    char* week=weeks[time->tm_wday];
    uint8_t x_weeks=(128-strlen(week)*8)/2;
    OLED_PrintASCIIString(x_weeks,48,week,&afont16x8,OLED_COLOR_NORMAL);
}

void showCursor() {
    static uint32_t start_time =0;
    uint32_t difftime=HAL_GetTick()-start_time;
    if (difftime>2*CURSOR_FLASH_INTERVAL) {start_time=HAL_GetTick();}
    else if (difftime>CURSOR_FLASH_INTERVAL) {
        CursorPosition position=cursor_Positions[settingState];
        OLED_DrawLine(position.x1,position.y1,position.x2,position.y2,OLED_COLOR_NORMAL);
    }
}

void MainTaskInit() {
    HAL_Delay(20);
    OLED_Init();
    KK_RTC_Init();
    Knob_Init();
    Knob_SetForwardCallback(OnKnobForward);
    Knob_SetBackwardCallback(OnKnobBackward);
    Knob_SetPressedCallback(OnKnobPressed);
}

void MainTask() {
    Knob_Loop();
    OLED_NewFrame();
    if (calendarState==CalendarState_Normal) {
        struct tm* now= KK_RTC_GetTime();
        showTime(now);
    }else {
        showTime(&settingTime);
        showCursor();
    }
    OLED_ShowFrame();
}