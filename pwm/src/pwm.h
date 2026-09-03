#include "ch32v003hw.h"

// Auto-reload preload enable
#define TIM2_CTLR1_ARPE (1U << 7)
// Counter enable
#define TIM2_CTLR1_CEN 1U

// Channel 1 output compare PWM mode
#define TIM2_CHCTLR_OC1M_PWM_MODE1 (0x6U << 4)
// Channel 1 preload enable
#define TIM2_CHCTLR_OC1PE (1U << 3)
// Channel 2 preload enable
#define TIM2_CHCTLR_OC2PE (1U << 11)
// Channel 2 output compare PWM mode
#define TIM2_CHCTLR_OC2M_PWM_MODE1 (0x6U << 12)

// Channel 1 output compare PWM mode
#define TIM2_CHCTLR_OC3M_PWM_MODE1 (0x6U << 4)
// Channel 1 preload enable
#define TIM2_CHCTLR_OC3PE (1U << 3)
// Channel 2 preload enable
#define TIM2_CHCTLR_OC4PE (1U << 11)
// Channel 2 output compare PWM mode
#define TIM2_CHCTLR_OC4M_PWM_MODE1 (0x6U << 12)

// Channel 1 capture compare enable
#define TIM2_CCER_CC1E 1U
// Channel 2 capture compare enable
#define TIM2_CCER_CC2E (1U << 4)
// Channel 3 capture compare enable
#define TIM2_CCER_CC3E (1U << 8)
// Channel 4 capture compare enable
#define TIM2_CCER_CC4E (1U << 12)

// Update generate
#define TIM2_SWEVGR_UG 1U

void pwm_init_timer(uint16_t prescaler, uint16_t period) {
  RCC->APB1PCENR |= RCC_APB1Periph_TIM2;

  TIM2->CTLR1 |= TIM2_CTLR1_ARPE;

  TIM2->PSC = prescaler;
  TIM2->ATRLR = period;
}

void pwm_init_ch1(void) {

  TIM2->CHCTLR1 |= TIM2_CHCTLR_OC1M_PWM_MODE1 | TIM2_CHCTLR_OC1PE;
  TIM2->CCER |= TIM2_CCER_CC1E;
}

void pwm_init_ch2(void) {
  TIM2->CHCTLR1 |= TIM2_CHCTLR_OC2M_PWM_MODE1 | TIM2_CHCTLR_OC2PE;
  TIM2->CCER |= TIM2_CCER_CC2E;
}

void pwm_init_ch3(void) {
  TIM2->CHCTLR2 |= TIM2_CHCTLR_OC3M_PWM_MODE1 | TIM2_CHCTLR_OC3PE;
  TIM2->CCER |= TIM2_CCER_CC3E;
}

void pwm_init_ch4(void) {
  TIM2->CHCTLR2 |= TIM2_CHCTLR_OC4M_PWM_MODE1 | TIM2_CHCTLR_OC4PE;
  TIM2->CCER |= TIM2_CCER_CC4E;
}

void pwm_start(void) {
  TIM2->SWEVGR = TIM2_SWEVGR_UG;
  TIM2->INTFR = 0; // resets the update interrupt flag set by UG
  TIM2->CTLR1 |= TIM2_CTLR1_CEN;
}

inline void pwm_set_duty_ch1(uint16_t duty) { TIM2->CH1CVR = duty; }

inline void pwm_set_duty_ch2(uint16_t duty) { TIM2->CH2CVR = duty; }

inline void pwm_set_duty_ch3(uint16_t duty) { TIM2->CH3CVR = duty; }

inline void pwm_set_duty_ch4(uint16_t duty) { TIM2->CH4CVR = duty; }
