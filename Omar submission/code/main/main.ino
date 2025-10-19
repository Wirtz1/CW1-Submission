#include <util/delay.h>
#include "led.h"
#include "button.h"

int main(void)
{
    uint8_t lastButtonState;
    uint8_t currentButtonState;
    unsigned char command;
    char releaseMsg[] = "BUTTON RELEASED\r\n";
    char pressMsg[] = "BUTTON PRESSED\r\n";
    uartInitialization();
    ledInitialization();
    buttonInitialization();

    _delay_ms(500);
    uartSendString("START\r\n");

    lastButtonState = buttonCheck();

    while (1)
    {
        currentButtonState = buttonCheck();

        if (currentButtonState != lastButtonState)
        {
            if (currentButtonState == 0)
            {
                uartSendString(releaseMsg);
            }
            else
            {
                uartSendString(pressMsg);
            }
            lastButtonState = currentButtonState;
        }

        if (uartByteReciever() == 1)
        {
            command = uartReadData();

            if (command == '1')
            {
                ledOn();
                uartSendString("ledOn\r\n");
            }
            else if (command == '0')
            {
                ledOff();
                uartSendString("ledOff\r\n");
            }
        }

        _delay_ms(50);
    }

    return 0;
}