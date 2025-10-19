#include <avr/io.h>
#include "button.h"
#include <util/delay.h> // needed for _delay_ms()

void buttonInitialization(void)
{
    // Set Port 3, Pin 0 as input (button pin)
    pinDirectionSet(3, 0, 6);
}

uint8_t buttonCheck(void)
{
    static uint8_t prevState = 1;
    uint8_t presentState = 0;
    uint8_t stateCheck = 0;
    presentState = pinRead(3, 6);
    if (presentState != prevState)
    {
        _delay_ms(20);
        stateCheck = pinRead(3, 6);

        if (stateCheck == presentState)
        {
            prevState = stateCheck; // Update previous state
        }
    }

    return prevState;
}