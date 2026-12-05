#include "stm8s.h"
#include "stm8s_tim4.h"

#define LED_TOGGLE_TICKS 500u
#define PWM_HIGH_TICKS   12u
#define PWM_LOW_TICKS    13u

static void PWM_Output_Init(void)
{
    GPIO_Init(GPIOD, GPIO_PIN_2, GPIO_MODE_OUT_PP_LOW_FAST);
    GPIO_WriteHigh(GPIOD, GPIO_PIN_2);
}

static void LED_Init(void)
{
    GPIO_Init(GPIOA, GPIO_PIN_1, GPIO_MODE_OUT_PP_LOW_FAST);

    TIM4_DeInit();
    TIM4_TimeBaseInit(TIM4_PRESCALER_128, 124u);
    TIM4_ClearFlag(TIM4_FLAG_UPDATE);
    TIM4_Cmd(ENABLE);
}

void main(void)
{
    uint16_t led_ticks = 0u;
    uint16_t pwm_ticks = 0u;
    uint16_t pwm_half_ticks = PWM_HIGH_TICKS;
    BitStatus pwm_high = SET;

    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);

    PWM_Output_Init();
    LED_Init();

    while (1)
    {
        if (TIM4_GetFlagStatus(TIM4_FLAG_UPDATE) != RESET)
        {
            TIM4_ClearFlag(TIM4_FLAG_UPDATE);

            pwm_ticks++;
            if (pwm_ticks >= pwm_half_ticks)
            {
                GPIO_WriteReverse(GPIOD, GPIO_PIN_2);
                pwm_ticks = 0u;

                if (pwm_high == SET)
                {
                    pwm_high = RESET;
                    pwm_half_ticks = PWM_LOW_TICKS;
                }
                else
                {
                    pwm_high = SET;
                    pwm_half_ticks = PWM_HIGH_TICKS;
                }
            }

            led_ticks++;
            if (led_ticks >= LED_TOGGLE_TICKS)
            {
                GPIO_WriteReverse(GPIOA, GPIO_PIN_1);
                led_ticks = 0u;
            }
        }
    }
}
