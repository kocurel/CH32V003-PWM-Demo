#include "ch32v003hw.h"

#define ARPE_OFFSET 7

void pwm_init_timer( uint16_t prescaler, uint16_t period )
{
	// Enable Timer 2 peripheral clock
	RCC->APB1PCENR |= 1;

	// Enable auto preload
	TIM2->CTLR1 |= ( 1 << ARPE_OFFSET );

	// Set prescaler and period
	TIM2->PSC = prescaler;
	TIM2->ATRLR = period;

	// Enable Timer 2
	TIM2->CTLR1 |= 1;
}

void pwm_init_ch1()
{
	TIM2->CHCTLR1 |= ( 0x6 << 4 ); // Set PWM mode 1
	TIM2->CHCTLR1 |= ( 1 << 3 ); // Enable preload
	TIM2->CCER |= ( 1 << ( 4 * 0 ) ); // Enable capture/compare
	TIM2->SWEVGR |= 1; // Set update generate bit
}

void pwm_init_ch2()
{
	TIM2->CHCTLR1 |= ( 0x6 << 12 ); // Set PWM mode 1
	TIM2->CHCTLR1 |= ( 1 << 11 ); // Enable preload
	TIM2->CCER |= ( 1 << ( 4 * 1 ) ); // Enable capture/compare
	TIM2->SWEVGR |= 1; // Set update generate bit
}

void pwm_init_ch3()
{
	TIM2->CHCTLR2 |= ( 0x6 << 4 ); // Set PWM mode 1
	TIM2->CHCTLR2 |= ( 1 << 3 ); // Enable preload
	TIM2->CCER |= ( 1 << ( 4 * 2 ) ); // Enable capture/compare
	TIM2->SWEVGR |= 1; // Set update generate bit
}

void pwm_init_ch4()
{
	TIM2->CHCTLR2 |= ( 0x6 << 12 ); // Set PWM mode 1
	TIM2->CHCTLR2 |= ( 1 << 11 ); // Enable preload
	TIM2->CCER |= ( 1 << ( 4 * 3 ) ); // Enable capture/compare
	TIM2->SWEVGR |= 1; // Set update generate bit
}

inline void pwm_set_duty_ch1( uint16_t duty )
{
	TIM2->CH1CVR = duty;
}

inline void pwm_set_duty_ch2( uint16_t duty )
{
	TIM2->CH2CVR = duty;
}

inline void pwm_set_duty_ch3( uint16_t duty )
{
	TIM2->CH3CVR = duty;
}

inline void pwm_set_duty_ch4( uint16_t duty )
{
	TIM2->CH4CVR = duty;
}
