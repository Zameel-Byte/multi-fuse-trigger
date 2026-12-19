/*
 * led_control.c
 *
 *  Created on: Dec 6, 2026
 *      Author: zamee
 */


#include "led_control.h"

#define LED_COUNT       10U
#define LED_ON_TIME_MS  500U

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} LED_Pin_t;

static const LED_Pin_t leds[LED_COUNT] =
{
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

/* Sequence position */
static uint8_t nextLed = 0U;

/* Independent timing for every LED */
static uint32_t ledOnTime[LED_COUNT] = {0U};
static uint8_t ledActive[LED_COUNT] = {0U};


void LED_AllOff(void)
{
    for (uint8_t i = 0U; i < LED_COUNT; i++)
    {
        HAL_GPIO_WritePin(
            leds[i].port,
            leds[i].pin,
            GPIO_PIN_RESET
        );

        ledActive[i] = 0U;
        ledOnTime[i] = 0U;
    }

    nextLed = 0U;
}


void LED_Init(void)
{
    LED_AllOff();

    /* PC13 onboard LED is active LOW */
    HAL_GPIO_WritePin(
        GPIOC,
        GPIO_PIN_13,
        GPIO_PIN_SET
    );
}


void LED_StatusOff(void)
{
    HAL_GPIO_WritePin(
        GPIOC,
        GPIO_PIN_13,
        GPIO_PIN_SET
    );
}


void LED_StatusOn(void)
{
    HAL_GPIO_WritePin(
        GPIOC,
        GPIO_PIN_13,
        GPIO_PIN_RESET
    );
}


/* Activate next LED(s) in the existing sequence */
void LED_LightNext(uint8_t count)
{
    uint32_t now = HAL_GetTick();

    while ((count > 0U) && (nextLed < LED_COUNT))
    {
        HAL_GPIO_WritePin(
            leds[nextLed].port,
            leds[nextLed].pin,
            GPIO_PIN_SET
        );

        ledOnTime[nextLed] = now;
        ledActive[nextLed] = 1U;

        nextLed++;
        count--;
    }
}


/* Turn each LED OFF after 500 ms */
void LED_Update(void)
{
    uint32_t now = HAL_GetTick();

    for (uint8_t i = 0U; i < LED_COUNT; i++)
    {
        if (ledActive[i])
        {
            if ((uint32_t)(now - ledOnTime[i]) >= LED_ON_TIME_MS)
            {
                HAL_GPIO_WritePin(
                    leds[i].port,
                    leds[i].pin,
                    GPIO_PIN_RESET
                );

                ledActive[i] = 0U;
            }
        }
    }
}
