
#include "safety.h"
#include "pwm_input.h"
#include "led_control.h"
#include "main.h"

#define SAFETY_STABLE_TIME_MS 500U

static Safety_State_t safety_state = SAFETY_WAIT_RECEIVER;

static uint32_t stable_start_ms = 0U;

/* Initialize safety system */
void Safety_Init(void)
{
    safety_state = SAFETY_WAIT_RECEIVER;
    stable_start_ms = 0U;

    LED_AllOff();
}

/* Update safety state machine */
void Safety_Update(void)
{
    uint32_t now = HAL_GetTick();

    /* Check both PWM channels */
    if (!PWM_Input_IsStable())
    {
        stable_start_ms = 0U;

        if (safety_state != SAFETY_WAIT_RECEIVER)
        {
            safety_state = SAFETY_WAIT_RECEIVER;
            LED_AllOff();
        }

        return;
    }

    /* Both PWM channels are valid */
    if (safety_state == SAFETY_WAIT_RECEIVER)
    {
        safety_state = SAFETY_VALIDATE_SIGNAL;
        stable_start_ms = now;

        LED_AllOff();
        return;
    }

    /* Validate continuous signal stability */
    if (safety_state == SAFETY_VALIDATE_SIGNAL)
    {
        if ((uint32_t)(now - stable_start_ms) >=
            SAFETY_STABLE_TIME_MS)
        {
            safety_state = SAFETY_ACTIVE;
        }
    }
}

/* Return whether application logic is enabled */
uint8_t Safety_IsActive(void)
{
    return (safety_state == SAFETY_ACTIVE);
}

/* Return current safety state */
Safety_State_t Safety_GetState(void)
{
    return safety_state;
}
