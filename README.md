# CH32V003 4-channel PWM demo (General Purpose Timer)

A minimal implementation of 4-channel PWM bouncing wave effect on LEDs.

## The setup

**Microcontroller** CH32V003F4P6

**Peripherals** four LEDs with appropriate resistors in series

**Toolchain** CH32fun (included in the repo), riscv-unknown-elf-gcc

## The architecture

- **pwm.h** - handles Timer2 initialization, 4-channel PWM initialization 
and PWM duty setting.

- **main.c** - the entrypoint, handles GPIO initialization, AFIO remapping
and the bouncing wave algorithm.


### The pinout 

LED 1 - C5

LED 2 - C2

LED 3 - D2

LED 4 - C1


## Build guide (on linux)

1. Clone the repository.
2. Make sure you have riscv-unknown-elf-gcc compiler added to PATH.
3. Run the following commands:
- cd pwm
- make


If you have a minichlink-compatible programmer available connected the program
should get flashed automatically. For extra help visit the 
[ch32fun repository](http://github.com/cnlohr/ch32fun).
