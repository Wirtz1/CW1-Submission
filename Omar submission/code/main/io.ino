#include <avr/io.h>
#include "io.h"

void pinDirectionSet(int numPort, int portDirection, int pin)
{
    if (numPort == 1)
    {
        if (portDirection == 1)
            DDRB |= (1 << pin);
        else
            DDRB &= ~(1 << pin);
    }
    else if (numPort == 2)
    {
        if (portDirection == 1)
            DDRC |= (1 << pin);
        else
            DDRC &= ~(1 << pin);
    }
    else if (numPort == 3)
    {
        if (portDirection == 1)
            DDRD |= (1 << pin);
        else
            DDRD &= ~(1 << pin);
    }
}

void writePin(int numPort, int pin, int val)
{
    if (numPort == 1)
    {
        if (val == 1)
            PORTB |= (1 << pin);
        else
            PORTB &= ~(1 << pin);
    }
    else if (numPort == 2)
    {
        if (val == 1)
            PORTC |= (1 << pin);
        else
            PORTC &= ~(1 << pin);
    }
    else if (numPort == 3)
    {
        if (val == 1)
            PORTD |= (1 << pin);
        else
            PORTD &= ~(1 << pin);
    }
}

int pinRead(int numPort, int pin)
{
    int read = 0;

    if (numPort == 1)
        read = (PINB & (1 << pin)) ? 1 : 0;
    else if (numPort == 2)
        read = (PINC & (1 << pin)) ? 1 : 0;
    else if (numPort == 3)
        read = (PIND & (1 << pin)) ? 1 : 0;

    return read;
}