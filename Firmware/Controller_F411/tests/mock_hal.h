#ifndef PWM_INPUT_TEST_MOCK_HAL_H
#define PWM_INPUT_TEST_MOCK_HAL_H

#include <stdint.h>

#define __MAIN_H

typedef struct
{
    volatile uint32_t CNT;
} TIM_TypeDef;

typedef struct
{
    uint16_t levels;
} GPIO_TypeDef;

typedef enum
{
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET = 1
} GPIO_PinState;

extern TIM_TypeDef mock_tim2;
extern GPIO_TypeDef mock_gpiob;
extern uint32_t mock_tick;

#define TIM2 (&mock_tim2)
#define GPIOB (&mock_gpiob)
#define GPIO_PIN_14 ((uint16_t)0x4000U)
#define GPIO_PIN_15 ((uint16_t)0x8000U)

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin);
uint32_t HAL_GetTick(void);
uint32_t __get_PRIMASK(void);
void __disable_irq(void);
void __set_PRIMASK(uint32_t primask);

#endif
