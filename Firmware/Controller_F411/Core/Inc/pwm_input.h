
#ifndef PWM_INPUT_H
#define PWM_INPUT_H

#include "main.h"
#include <stdint.h>
#include <stddef.h>

#define PWM_MIN_US              800U
#define PWM_MAX_US             2200U

#define PWM_TIMEOUT_MS          100U
#define PWM_REQUIRED_FRAMES      20U
#define SIGNAL_STABLE_TIME_MS   500U

typedef struct
{
    uint16_t trigger_us;
    uint16_t mode_us;

    uint8_t trigger_valid;
    uint8_t mode_valid;

    uint8_t trigger_frames;
    uint8_t mode_frames;

    uint32_t trigger_last_ms;
    uint32_t mode_last_ms;

} PWM_InputStatus_t;

typedef struct
{
    uint32_t trigger_rising;
    uint32_t trigger_falling;
    uint32_t mode_rising;
    uint32_t mode_falling;
} PWM_EdgeCounters_t;

void PWM_Input_GetEdgeCounters(PWM_EdgeCounters_t *counters);


void PWM_Input_Init(void);

void PWM_Input_EXTI_Callback(uint16_t GPIO_Pin);

void PWM_Input_GetStatus(PWM_InputStatus_t *status);

uint8_t PWM_Input_IsStable(void);

#endif
