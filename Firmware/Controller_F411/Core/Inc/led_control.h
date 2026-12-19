/*
 * led_control.h
 *
 *  Created on: Dec 6, 2026
 *      Author: zamee
 */


#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include "main.h"
#include <stdint.h>

void LED_Init(void);
void LED_AllOff(void);
void LED_LightNext(uint8_t count);
void LED_Update(void);

void LED_StatusOff(void);
void LED_StatusOn(void);

#endif

