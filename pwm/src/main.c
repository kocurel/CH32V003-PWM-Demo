#include "ch32fun.h"
#include "ch32v003hw.h"
#include "pwm.h"
#include "stdint.h"

typedef enum direction_c {UP, DOWN} direction_t;

inline uint16_t min( uint16_t a, uint16_t b )
{
	if ( a < b )
	{
		return a;
	}
	else
		return b;
}

void setup_gpios();

int main()
{
	SystemInit();

	pwm_init_timer( 16, 4800 );

	pwm_init_ch1();
	pwm_init_ch2();
	pwm_init_ch3();
	pwm_init_ch4();

	setup_gpios();

	uint16_t duty[4] = { 0 };
	int current_channel = 0;

	const uint16_t MAX_DUTY = 2048;
	const uint16_t decrement = 6;
	uint8_t timer = 0;

	direction_t direction = UP;

	while ( 1 )
	{
		for ( int i = 0; i < 4; i++ )
		{
			duty[i] = min( duty[i], duty[i] - decrement );
		}
		duty[current_channel] = MAX_DUTY;

		pwm_set_duty_ch1( duty[0] );
		pwm_set_duty_ch2( duty[1] );
		pwm_set_duty_ch3( duty[2] );
		pwm_set_duty_ch4( duty[3] );
		Delay_Us( 400 );
		timer++;
		if ( timer == 0 )
		{
			if ( direction == UP )
			{
				current_channel += 1;
			}
			else
				current_channel -= 1;

			if ( current_channel > 3 )
			{
				current_channel = 2;
				direction = DOWN;
			}
			if ( current_channel < 0 )
			{
				current_channel = 1;
				direction = UP;
			}
		}
	}
}

void setup_gpios()
{

	// Enable clock for Port D, C and AFIO
	RCC->APB2PCENR |= ( 1 << 5 ) | ( 1 << 4 ) | 1; 

	// Remapping timer 2 channels because by default ch3 is assigned to NRST (D7)
	AFIO->PCFR1 &= ~( 0b11 << 8 );
	AFIO->PCFR1 |= ( 0b01 << 8 );

	// Timer 2 channel 1 : C5
	GPIOC->CFGLR &= ~( 0xf << ( 4 * 5 ) );
	GPIOC->CFGLR |= ( 0b1001 << ( 4 * 5 ) ); // set multiplexed push pull at 10MHz

	// Timer 2 channel 1 : C2
	GPIOC->CFGLR &= ~( 0xf << ( 4 * 2 ) );
	GPIOC->CFGLR |= ( 0b1001 << ( 4 * 2 ) ); // set multiplexed push pull at 10MHz

	// Timer 2 channel 1 : D2
	GPIOD->CFGLR &= ~( 0xf << ( 4 * 2 ) );
	GPIOD->CFGLR |= ( 0b1001 << ( 4 * 2 ) ); // set multiplexed push pull at 10MHz

	// Timer 2 channel 1 : C1
	GPIOC->CFGLR &= ~( 0xf << ( 4 * 1 ) );
	GPIOC->CFGLR |= ( 0b1001 << ( 4 * 1 ) ); // set multiplexed push pull at 10MHz
}
