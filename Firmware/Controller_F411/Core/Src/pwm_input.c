
#include "pwm_input.h"

typedef struct
{
    volatile uint32_t rise_time;
    volatile uint32_t last_ms;
    volatile uint16_t width;
    volatile uint8_t have_rise;
    volatile uint8_t valid;
    volatile uint8_t valid_frames;

} PWM_Channel_t;

static PWM_Channel_t trigger_channel = {0};
static PWM_Channel_t mode_channel = {0};

static volatile uint32_t trigger_rising_edges = 0U;
static volatile uint32_t trigger_falling_edges = 0U;
static volatile uint32_t mode_rising_edges = 0U;
static volatile uint32_t mode_falling_edges = 0U;


/* Process rising and falling edges */
static void PWM_ProcessEdge(PWM_Channel_t *channel,
                            GPIO_TypeDef *port,
                            uint16_t pin,
                            volatile uint32_t *rising_edges,
                            volatile uint32_t *falling_edges)
{
	uint32_t now_us = TIM2->CNT;
	GPIO_PinState pin_state = HAL_GPIO_ReadPin(port, pin);

	if (pin_state == GPIO_PIN_SET)
	{
	    (*rising_edges)++;
	    channel->rise_time = now_us;
	    channel->have_rise = 1U;
	}
	else
	{
	    (*falling_edges)++;

	    if (!channel->have_rise)
	        return;

	    channel->have_rise = 0U;

	    uint32_t width = now_us - channel->rise_time;

	    if ((width >= PWM_MIN_US) && (width <= PWM_MAX_US))
	    {
	        channel->width = (uint16_t)width;
	        channel->last_ms = HAL_GetTick();
	        channel->valid = 1U;

	        if (channel->valid_frames < PWM_REQUIRED_FRAMES)
	            channel->valid_frames++;
	    }
	    else
	    {
	        channel->valid = 0U;
	        channel->valid_frames = 0U;
	        channel->width = 0U;
	    }
	}
}


/* Initialize PWM input state */
void PWM_Input_Init(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    trigger_channel.rise_time = 0;
    trigger_channel.last_ms = 0;
    trigger_channel.width = 0;
    trigger_channel.have_rise = 0;
    trigger_channel.valid = 0;
    trigger_channel.valid_frames = 0;

    mode_channel.rise_time = 0;
    mode_channel.last_ms = 0;
    mode_channel.width = 0;
    mode_channel.have_rise = 0;
    mode_channel.valid = 0;
    mode_channel.valid_frames = 0;

    trigger_rising_edges = 0U;
    trigger_falling_edges = 0U;
    mode_rising_edges = 0U;
    mode_falling_edges = 0U;

    __set_PRIMASK(primask);
}


/* Called from HAL_GPIO_EXTI_Callback */
void PWM_Input_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_15)
    {
        /* Receiver PWM CH2 -> PB15 -> Trigger */
        PWM_ProcessEdge(&trigger_channel,
                        GPIOB,
                        GPIO_PIN_15,
                        &trigger_rising_edges,
                        &trigger_falling_edges);
    }
    else if (GPIO_Pin == GPIO_PIN_14)
    {
        /* Receiver PWM CH3 -> PB14 -> Mode */
        PWM_ProcessEdge(&mode_channel,
                        GPIOB,
                        GPIO_PIN_14,
                        &mode_rising_edges,
                        &mode_falling_edges);
    }
}


/* Safely copy PWM status */
void PWM_Input_GetStatus(PWM_InputStatus_t *status)
{
    if (status == NULL)
        return;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    status->trigger_us = trigger_channel.width;
    status->mode_us = mode_channel.width;

    status->trigger_valid = trigger_channel.valid;
    status->mode_valid = mode_channel.valid;

    status->trigger_frames = trigger_channel.valid_frames;
    status->mode_frames = mode_channel.valid_frames;

    status->trigger_last_ms = trigger_channel.last_ms;
    status->mode_last_ms = mode_channel.last_ms;

    __set_PRIMASK(primask);
}


/* Check whether both PWM inputs are stable */
uint8_t PWM_Input_IsStable(void)
{
    uint32_t now = HAL_GetTick();

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    /* Check trigger timeout */
    if ((uint32_t)(now - trigger_channel.last_ms) >= PWM_TIMEOUT_MS)
    {
        trigger_channel.valid = 0U;
        trigger_channel.valid_frames = 0U;
        trigger_channel.have_rise = 0U;
        trigger_channel.width = 0U;
    }

    /* Check mode timeout */
    if ((uint32_t)(now - mode_channel.last_ms) >= PWM_TIMEOUT_MS)
    {
        mode_channel.valid = 0U;
        mode_channel.valid_frames = 0U;
        mode_channel.have_rise = 0U;
        mode_channel.width = 0U;
    }

    uint8_t stable =
        (trigger_channel.valid &&
         mode_channel.valid &&
         trigger_channel.valid_frames >= PWM_REQUIRED_FRAMES &&
         mode_channel.valid_frames >= PWM_REQUIRED_FRAMES);

    __set_PRIMASK(primask);

    return stable;
}


void PWM_Input_GetEdgeCounters(PWM_EdgeCounters_t *counters)
{
    if (counters == NULL)
        return;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    counters->trigger_rising  = trigger_rising_edges;
    counters->trigger_falling = trigger_falling_edges;
    counters->mode_rising     = mode_rising_edges;
    counters->mode_falling    = mode_falling_edges;

    __set_PRIMASK(primask);
}
