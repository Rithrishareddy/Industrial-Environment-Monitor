#include <LPC21xx.h>
#include "pin_defines.h"
#include "lm35.h"

void LED_ON(void)
{
    IODIR0 |= (1 << LED_pin);
    IOCLR0 = (1 << LED_pin); /* active-low LED */
}

void LED_OFF(void)
{
    IODIR0 |= (1 << LED_pin);
    IOSET0 = (1 << LED_pin);
}

void Buzzer_ON(void)
{
    IODIR0 |= (1 << Buzzer_pin);
    IOSET0 = (1 << Buzzer_pin); /* active-high buzzer */
}

void Buzzer_OFF(void)
{
    IODIR0 |= (1 << Buzzer_pin);
    IOCLR0 = (1 << Buzzer_pin);
}
