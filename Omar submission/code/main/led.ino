#include <avr/io.h>
#include "led.h"

void ledInitialization(void)
{
    pinDirectionSet(3, 1, 7);
}

void ledOn(void)
{
    writePin(3, 7, 1);
}

void ledOff(void)
{
    writePin(3, 7, 0);
}