/*
 * led_control.c
 *
 *  Created on: Dec 6, 2026
 *      Author: zamee
 */


#include "led_control.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} LED_Pin_t;

static const LED_Pin_t leds[10] = {
    {GPIOB, GPIO_PIN_3},
    {GPIOB, GPIO_PIN_8},
    {GPIOB, GPIO_PIN_5},
    {GPIOB, GPIO_PIN_6},
    {GPIOB, GPIO_PIN_7},
    {GPIOA, GPIO_PIN_7},
    {GPIOB, GPIO_PIN_1},
    {GPIOA, GPIO_PIN_6},
    {GPIOB, GPIO_PIN_10},
    {GPIOB, GPIO_PIN_12}
};

static uint8_t nextLed = 0U;

void LED_AllOff(void)
{
    for (uint8_t i = 0; i < 10U; i++)
    {
        HAL_GPIO_WritePin(leds[i].port,
                          leds[i].pin,
                          GPIO_PIN_RESET);
    }

    nextLed = 0U;
}

void LED_Init(void)
{
    LED_AllOff();

    // PC13 onboard LED is active LOW.
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}

void LED_StatusOff(void)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}

void LED_StatusOn(void)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
}

void LED_LightNext(uint8_t count)
{
    while ((count > 0U) && (nextLed < 10U))
    {
        HAL_GPIO_WritePin(leds[nextLed].port,
                          leds[nextLed].pin,
                          GPIO_PIN_SET);

        nextLed++;
        count--;
    }
}
