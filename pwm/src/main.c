#include "ch32fun.h"
#include "ch32v003hw.h"
#include "pwm.h"
#include "stdint.h"

typedef enum direction_c { UP, DOWN } direction_t;

static inline void setup_gpios(void) {
  RCC->APB2PCENR |=
      RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO;

  // Remapping timer 2 channels because by default ch3 is assigned to NRST (D7)
  AFIO->PCFR1 = (AFIO->PCFR1 & ~AFIO_PCFR1_TIM2_REMAP) |
                AFIO_PCFR1_TIM2_REMAP_PARTIALREMAP1;

  GPIOC->CFGLR = (GPIOC->CFGLR & ~(0xF << 4 * 5)) |
                 (GPIO_CFGLR_OUT_10Mhz_AF_PP << (4 * 5));
  GPIOC->CFGLR = (GPIOC->CFGLR & ~(0xF << 4 * 2)) |
                 (GPIO_CFGLR_OUT_10Mhz_AF_PP << (4 * 2));
  GPIOD->CFGLR = (GPIOD->CFGLR & ~(0xF << 4 * 2)) |
                 (GPIO_CFGLR_OUT_10Mhz_AF_PP << (4 * 2));
  GPIOC->CFGLR = (GPIOC->CFGLR & ~(0xF << 4 * 1)) |
                 (GPIO_CFGLR_OUT_10Mhz_AF_PP << (4 * 1));
}

int main() {
  SystemInit();

  pwm_init_timer(16, 4800);

  pwm_init_ch1();
  pwm_init_ch2();
  pwm_init_ch3();
  pwm_init_ch4();
  pwm_start();

  setup_gpios();

  uint16_t duty[4] = {0};
  int current_channel = 0;

  const uint16_t MAX_DUTY = 2048;
  const uint16_t decrement = 6;
  uint8_t timer = 0;

  direction_t direction = UP;

  while (1) {
    for (int i = 0; i < 4; i++) {
      duty[i] = (duty[i] > decrement) ? (duty[i] - decrement) : 0;
    }
    duty[current_channel] = MAX_DUTY;

    pwm_set_duty_ch1(duty[0]);
    pwm_set_duty_ch2(duty[1]);
    pwm_set_duty_ch3(duty[2]);
    pwm_set_duty_ch4(duty[3]);
    Delay_Us(400);
    timer++;
    if (timer == 0) {
      if (direction == UP) {
        current_channel += 1;
      } else
        current_channel -= 1;

      if (current_channel > 3) {
        current_channel = 2;
        direction = DOWN;
      }
      if (current_channel < 0) {
        current_channel = 1;
        direction = UP;
      }
    }
  }
}
