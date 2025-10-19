# Detailed Design Document

| **Author**  | `Omar Ahmed Mohamed Ahmed Youssif` |
| :---------- | :--------------------------------- |
| **Status**  | `Approved`                         |
| **Version** | `1.0`                              |
| **Date**    | `17/10/2025`                       |

## Introduction

This project visualises a UART data recieving control system enabling a connection for communication between a PC and Arduino. It reads the inputs from the button and transmits the recieved states while processing commands to control the LED.

### Purpose

Represents real world applications in the industry such as the monitoring of sensor data and taking control over the actuators on communication networks.

### Scope

Shows data transfer, control functions, and their processing. This portraits fundamental principles of data acquisition in the industry and in communication systems.

## Architectural Overview

Application Layer: Controls main system logic, such as button inputs, sending their status to the PC and processing UART commands to control the LED state.

MCU Layer: Hardware microcontroller unit which integrates the LCD and keypad for input and display.

MCAL: Software layer between the code and the hardware registers with the main function being providing easy to use functions such as the UART.

```plantuml

@startuml
rectangle UartApp #orange {
rectangle Application
rectangle MCU #green {
rectangle LCD
rectangle KeyPad
}

    rectangle MCAL #skyblue {
            rectangle ADC
            rectangle UART
            rectangle DIO
            rectangle Register
    }

    Application -[hidden]-> MCU
    MCU -[hidden]-> MCAL

}
@enduml

```

### Assumptions & Constraints

Assumptions:

1. The arduino supports UART communication and is connected to the PC with a seroal interface.
2. LED outputsand inputs from the button are properly fixated to the digital I/O pins.
3. BAUD rate,stop bits, data bits, etc., ae configured correctly and matched between the PC and Arduino.
4. Stable power provided with minimalistic electrical noise.
5. No simultaneous button presses or commands.

Constraints:

1. Limited Arduino memory and processing speed.
2. Communication speed decided by the chosen baud rate.
3. Just one UART channel available for PC communication
4. Follows a fixed set of commands only
5. Hardware limitations.

## Functional Description

Enables communication between the PC and Arduino through the UART interface.

1. Coressponding messages are sent for detected button presses and releases
2. Recieves UART commands from the PC and updates the state of the LED accordingly.

## Implementation of the Module

Using the MCU layered software architecture; Application layer coordinates data flow, MCAL manages hardware acces through UART and DIO drivers.

1. UART initialization
2. Button Monitoring
3. Command Reception
4. LED Control

## Integration and Configuration

1. UART Configuration: Baud rate,data bits, stop bits, and parity match the PC terminal settings.
2. DIO Configuration: Button pins are configured as digital inputs. Led pins are configured as digital outputs

### Static Files

Several static files determine configurations,constants, and interface.

| File name            | Contents                                   |
| -------------------- | ------------------------------------------ |
| header files (.h)    | Function protoypes                         |
| Configuration files  | Uart settings and pin mappings             |
| Constant Definitions | Contains symbolic constants such as LED_ON |

### Include Structure

```plantuml
@startuml
package "UART_DataAcquisition" {
    [App.c] ..> [App.h] : includes
    [App.c] ..> [UART.h] : uses
    [App.c] ..> [DIO.h] : uses

    [UART.c] ..> [UART.h] : includes
    [DIO.c] ..> [DIO.h] : includes
    [Config.h]

    interface UART_Interface
    interface DIO_Interface

    App.c ..> UART_Interface : UART communication
    App.c ..> DIO_Interface : I/O control

    note left of App.c
        Main application logic:
        - Reads button states
        - Sends UART data
        - Receives commands
        - Controls LED
    end note
}
@enduml
```

### Configuration

UART Configuration:
BAUD RATE 9600 bps
data bits 8
stop bits 1
Parity none
Mode asynchronous

DIGITAL I/O Configuration:
Button as digital inputs
LED as digital outputs
