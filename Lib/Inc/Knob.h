//
// Created by FilmFanatical on 25-8-24.
//

#ifndef KNOB_H
#define KNOB_H

#include "tim.h"

typedef void(*KnobCallback)(void);

void Knob_Init();
void Knob_Loop();

void Knob_SetForwardCallback(KnobCallback callback);
void Knob_SetBackwardCallback(KnobCallback callback);
void Knob_SetPressedCallback(KnobCallback callback);

#endif //KNOB_H
