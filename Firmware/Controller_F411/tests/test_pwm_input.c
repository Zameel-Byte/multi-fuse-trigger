#include "mock_hal.h"

#include <assert.h>
#include <stdio.h>

#include "../Core/Src/pwm_input.c"

TIM_TypeDef mock_tim2 = {0};
GPIO_TypeDef mock_gpiob = {0};
uint32_t mock_tick = 0U;
static uint8_t inject_frame_on_primask_read = 0U;

static void send_frame(void);

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin)
{
    return (port->levels & pin) != 0U ? GPIO_PIN_SET : GPIO_PIN_RESET;
}

uint32_t HAL_GetTick(void)
{
    return mock_tick;
}

uint32_t __get_PRIMASK(void)
{
    if (inject_frame_on_primask_read)
    {
        inject_frame_on_primask_read = 0U;
        mock_tick++;
        send_frame();
    }

    return 0U;
}

void __disable_irq(void)
{
}

void __set_PRIMASK(uint32_t primask)
{
    (void)primask;
}

static void send_pulse(uint16_t pin, uint16_t width_us)
{
    mock_gpiob.levels |= pin;
    PWM_Input_EXTI_Callback(pin);

    mock_tim2.CNT += width_us;
    mock_gpiob.levels &= (uint16_t)~pin;
    PWM_Input_EXTI_Callback(pin);
}

static void send_frame(void)
{
    send_pulse(GPIO_PIN_15, 989U);
    send_pulse(GPIO_PIN_14, 1500U);
    mock_tick += 20U;
}

static void send_frames(uint8_t count)
{
    for (uint8_t frame = 0U; frame < count; frame++)
    {
        send_frame();
    }
}

static void assert_inputs_cleared(void)
{
    PWM_InputStatus_t status = {0};
    PWM_Input_GetStatus(&status);

    assert(status.trigger_us == 0U);
    assert(status.mode_us == 0U);
    assert(status.trigger_valid == 0U);
    assert(status.mode_valid == 0U);
    assert(status.trigger_frames == 0U);
    assert(status.mode_frames == 0U);
}

static void assert_edge_counts(uint32_t trigger_edges,
                               uint32_t mode_edges)
{
    PWM_EdgeCounters_t edges = {0};
    PWM_Input_GetEdgeCounters(&edges);

    assert(edges.trigger_rising == trigger_edges);
    assert(edges.trigger_falling == trigger_edges);
    assert(edges.mode_rising == mode_edges);
    assert(edges.mode_falling == mode_edges);
}

int main(void)
{
    PWM_InputStatus_t status = {0};

    mock_tick = PWM_TIMEOUT_MS;
    PWM_Input_Init();
    assert(PWM_Input_IsStable() == 0U);
    assert_inputs_cleared();
    assert_edge_counts(0U, 0U);

    send_frames(PWM_REQUIRED_FRAMES - 1U);
    assert(PWM_Input_IsStable() == 0U);
    send_frame();
    assert(PWM_Input_IsStable() != 0U);

    PWM_Input_GetStatus(&status);
    assert(status.trigger_us == 989U);
    assert(status.mode_us == 1500U);
    assert(status.trigger_frames == PWM_REQUIRED_FRAMES);
    assert(status.mode_frames == PWM_REQUIRED_FRAMES);
    assert_edge_counts(PWM_REQUIRED_FRAMES, PWM_REQUIRED_FRAMES);

    send_pulse(GPIO_PIN_15, 500U);
    assert_edge_counts(PWM_REQUIRED_FRAMES + 1U, PWM_REQUIRED_FRAMES);
    PWM_Input_GetStatus(&status);
    assert(status.trigger_us == 0U);
    assert(status.trigger_valid == 0U);
    assert(status.trigger_frames == 0U);
    assert(PWM_Input_IsStable() == 0U);

    send_frames(PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() != 0U);

    PWM_Input_GetStatus(&status);
    mock_tick = status.trigger_last_ms + PWM_TIMEOUT_MS - 1U;
    inject_frame_on_primask_read = 1U;
    assert(PWM_Input_IsStable() != 0U);

    mock_tick += PWM_TIMEOUT_MS;
    assert(PWM_Input_IsStable() == 0U);
    assert_inputs_cleared();

    send_frames(PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() != 0U);

    puts("PWM input startup, invalid-pulse, timeout, and recovery tests passed.");
    return 0;
}
