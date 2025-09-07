//
// Created by FilmFanatical on 25-8-24.
//
#include "Knob.h"

#define COUNTER_INIT_VALUE 65535>>1
#define BTN_DEBOUNCE_TICKS 10

typedef enum{Pressed,UnPressed} ButtonState;

void setCounter(int value) {
    __HAL_TIM_SET_COUNTER(&htim1, value);
}

uint32_t getCounter() {
    return __HAL_TIM_GET_COUNTER(&htim1);
}

ButtonState GetButtonState() {
    return HAL_GPIO_ReadPin(KnobBtn_GPIO_Port, KnobBtn_Pin) == GPIO_PIN_RESET ? Pressed : UnPressed;
}

uint32_t get_Tick() {
    return HAL_GetTick();
}

KnobCallback onForwardCallback =NULL;
KnobCallback onBackwardCallback =NULL;
KnobCallback onPressedCallback =NULL;

void Knob_SetForwardCallback(KnobCallback callback) {
    onForwardCallback = callback;
}

void Knob_SetBackwardCallback(KnobCallback callback) {
    onBackwardCallback = callback;
}

void Knob_SetPressedCallback(KnobCallback callback) {
    onPressedCallback = callback;
}

void Knob_Init() {
    HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_1);
    setCounter(COUNTER_INIT_VALUE);
}

void Knob_Loop() {
    uint32_t counter = getCounter();
    if (counter > COUNTER_INIT_VALUE) {
        //应用层代码，不要直接在这里写，要使用回调函数增强其可移植性
        if (onForwardCallback) {
            onForwardCallback();
        }
    }
    else if (counter < COUNTER_INIT_VALUE) {
        if (onBackwardCallback) {
            onBackwardCallback();
        }
    }
    setCounter(COUNTER_INIT_VALUE);

    ButtonState btnstate = GetButtonState();
    static uint8_t callbackState=0;
    static uint32_t pressedTime=0;

    if (btnstate == Pressed) {
        if (pressedTime==0) {
            pressedTime=get_Tick();
        }else if (callbackState == 0 && get_Tick()-pressedTime > BTN_DEBOUNCE_TICKS) {
            if (onPressedCallback) {
                onPressedCallback();
            }
            callbackState=1;
        }
    }else {
        pressedTime=0;
        callbackState=0;
    }

}
