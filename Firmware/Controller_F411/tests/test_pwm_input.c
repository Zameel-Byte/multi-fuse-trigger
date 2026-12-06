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

typedef enum
{
    ELRS_OUTPUT_PWM,
    ELRS_OUTPUT_SERIAL
} ELRS_OutputMode_t;

typedef struct
{
    uint32_t frame_period_us;
    uint16_t trigger_us;
    uint16_t mode_us;
    uint16_t failsafe_trigger_us;
    uint16_t failsafe_mode_us;
    uint8_t powered;
    uint8_t transmitter_connected;
    uint8_t failsafe_active;
    ELRS_OutputMode_t output_mode;
} ELRS_PWM_ReceiverEmulator_t;

static uint64_t emulator_elapsed_us = 0U;

static void emulator_send_serial_burst(uint16_t pin,
                                       uint16_t bit_time_us,
                                       uint16_t bit_count);

static void reset_pwm_emulator(void)
{
    emulator_elapsed_us = 0U;
    mock_tim2.CNT = 0U;
    mock_gpiob.levels = 0U;
    mock_tick = 0U;
    inject_frame_on_primask_read = 0U;
    PWM_Input_Init();
}

static void emulator_advance_us(uint32_t elapsed_us)
{
    emulator_elapsed_us += elapsed_us;
    mock_tim2.CNT += elapsed_us;
    mock_tick = (uint32_t)(emulator_elapsed_us / 1000U);
}

static void emulator_set_pin(uint16_t pin, uint8_t high)
{
    if (high)
    {
        mock_gpiob.levels |= pin;
    }
    else
    {
        mock_gpiob.levels &= (uint16_t)~pin;
    }

    PWM_Input_EXTI_Callback(pin);
}

static void emulator_send_frame(const ELRS_PWM_ReceiverEmulator_t *receiver)
{
    if (!receiver->powered)
    {
        emulator_advance_us(receiver->frame_period_us);
        return;
    }

    if (receiver->output_mode == ELRS_OUTPUT_SERIAL)
    {
        if (receiver->transmitter_connected)
        {
            emulator_send_serial_burst(GPIO_PIN_15, 2U, 100U);
            emulator_send_serial_burst(GPIO_PIN_14, 2U, 100U);
            emulator_advance_us(receiver->frame_period_us - 800U);
        }
        else
        {
            emulator_advance_us(receiver->frame_period_us);
        }

        return;
    }

    uint16_t trigger_us = receiver->trigger_us;
    uint16_t mode_us = receiver->mode_us;
    if (!receiver->transmitter_connected)
    {
        if (!receiver->failsafe_active)
        {
            emulator_advance_us(receiver->frame_period_us);
            return;
        }

        trigger_us = receiver->failsafe_trigger_us;
        mode_us = receiver->failsafe_mode_us;
    }

    uint16_t longest_pulse = (trigger_us > mode_us) ? trigger_us : mode_us;
    assert(receiver->frame_period_us >= longest_pulse);

    emulator_set_pin(GPIO_PIN_15, 1U);
    emulator_set_pin(GPIO_PIN_14, 1U);

    if (trigger_us <= mode_us)
    {
        emulator_advance_us(trigger_us);
        emulator_set_pin(GPIO_PIN_15, 0U);
        emulator_advance_us(mode_us - trigger_us);
        emulator_set_pin(GPIO_PIN_14, 0U);
    }
    else
    {
        emulator_advance_us(mode_us);
        emulator_set_pin(GPIO_PIN_14, 0U);
        emulator_advance_us(trigger_us - mode_us);
        emulator_set_pin(GPIO_PIN_15, 0U);
    }

    emulator_advance_us(receiver->frame_period_us - longest_pulse);
}

static void emulator_send_frames(const ELRS_PWM_ReceiverEmulator_t *receiver,
                                 uint8_t frame_count)
{
    for (uint8_t frame = 0U; frame < frame_count; frame++)
    {
        emulator_send_frame(receiver);
    }
}

static void emulator_send_serial_burst(uint16_t pin,
                                       uint16_t bit_time_us,
                                       uint16_t bit_count)
{
    for (uint16_t bit = 0U; bit < bit_count; bit++)
    {
        emulator_set_pin(pin, 1U);
        emulator_advance_us(bit_time_us);
        emulator_set_pin(pin, 0U);
        emulator_advance_us(bit_time_us);
    }
}

static void test_elrs_pwm_frequencies(void)
{
    static const uint32_t frame_periods_us[] =
        {20000U, 16667U, 10000U, 6250U, 3000U, 2500U};

    for (size_t i = 0U;
         i < sizeof(frame_periods_us) / sizeof(frame_periods_us[0]);
         i++)
    {
        reset_pwm_emulator();
        ELRS_PWM_ReceiverEmulator_t receiver =
        {
            .frame_period_us = frame_periods_us[i],
            .trigger_us = 988U,
            .mode_us = 2012U,
            .powered = 1U,
            .transmitter_connected = 1U,
            .output_mode = ELRS_OUTPUT_PWM
        };

        emulator_send_frames(&receiver, PWM_REQUIRED_FRAMES);
        assert(PWM_Input_IsStable() != 0U);

        PWM_InputStatus_t status = {0};
        PWM_Input_GetStatus(&status);
        assert(status.trigger_us == receiver.trigger_us);
        assert(status.mode_us == receiver.mode_us);
    }

    reset_pwm_emulator();
    ELRS_PWM_ReceiverEmulator_t extended_receiver =
    {
        .frame_period_us = 10000U,
        .trigger_us = 885U,
        .mode_us = 2115U,
        .powered = 1U,
        .transmitter_connected = 1U,
        .output_mode = ELRS_OUTPUT_PWM
    };
    emulator_send_frames(&extended_receiver, PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() != 0U);
}

static void test_elrs_startup_and_power_cycle(void)
{
    reset_pwm_emulator();
    ELRS_PWM_ReceiverEmulator_t receiver =
    {
        .frame_period_us = 20000U,
        .trigger_us = 1500U,
        .mode_us = 1500U,
        .failsafe_trigger_us = 1500U,
        .failsafe_mode_us = 988U,
        .powered = 1U,
        .output_mode = ELRS_OUTPUT_PWM
    };

    emulator_send_frames(&receiver, 10U);
    assert(PWM_Input_IsStable() == 0U);
    assert_edge_counts(0U, 0U);
    assert_inputs_cleared();

    receiver.transmitter_connected = 1U;
    emulator_send_frames(&receiver, PWM_REQUIRED_FRAMES - 1U);
    assert(PWM_Input_IsStable() == 0U);
    emulator_send_frame(&receiver);
    assert(PWM_Input_IsStable() != 0U);

    receiver.transmitter_connected = 0U;
    receiver.failsafe_active = 1U;
    emulator_send_frames(&receiver, PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() != 0U);
    PWM_InputStatus_t failsafe_status = {0};
    PWM_Input_GetStatus(&failsafe_status);
    assert(failsafe_status.trigger_us == receiver.failsafe_trigger_us);
    assert(failsafe_status.mode_us == receiver.failsafe_mode_us);

    receiver.powered = 0U;
    receiver.failsafe_active = 0U;
    emulator_send_frames(&receiver, 6U);
    assert(PWM_Input_IsStable() == 0U);
    assert_inputs_cleared();

    receiver.powered = 1U;
    receiver.transmitter_connected = 0U;
    emulator_send_frames(&receiver, 6U);
    assert(PWM_Input_IsStable() == 0U);

    receiver.transmitter_connected = 1U;
    emulator_send_frames(&receiver, PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() != 0U);
}

static void test_elrs_serial_output_and_half_width(void)
{
    reset_pwm_emulator();
    ELRS_PWM_ReceiverEmulator_t receiver =
    {
        .frame_period_us = 20000U,
        .trigger_us = 1500U,
        .mode_us = 1500U,
        .powered = 1U,
        .transmitter_connected = 1U,
        .output_mode = ELRS_OUTPUT_SERIAL
    };

    emulator_send_frames(&receiver, 10U);
    assert(PWM_Input_IsStable() == 0U);
    assert_edge_counts(1000U, 1000U);
    assert_inputs_cleared();

    receiver.output_mode = ELRS_OUTPUT_PWM;
    receiver.trigger_us = 494U;
    receiver.mode_us = 750U;
    emulator_send_frames(&receiver, PWM_REQUIRED_FRAMES);
    assert(PWM_Input_IsStable() == 0U);
    assert_inputs_cleared();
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

    test_elrs_pwm_frequencies();
    test_elrs_startup_and_power_cycle();
    test_elrs_serial_output_and_half_width();

    puts("PWM input and ELRS receiver-emulator tests passed.");
    return 0;
}
