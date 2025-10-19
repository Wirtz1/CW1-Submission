Settings
Documentation    Embedded Systems Project Test Cases

*** Test Cases ***
Test Case 1: UART Initialistaion:
    [Verify that the UART interface is initialised in the right way between the PC and
    microcontroller at the specific given Baud rate]
    # Arrange 
    Connect UART TX/RX pins to serial port on the PC
    Open serial terminal on PC, 9600bps, 8-N-1 configuration
    Turn on microcontroller

    # Act 
    Run UART initialisation code on the microcontroller

    # Assert 
    PC terminal displays that UART is connected
    No errors on the UART status registers

Test Case 2: Detection of Button Press
    [Makes sure that pressing the button sends the correct UART message to the PC]
    # Arrange 
    Connect a button to a digital input pin of the Arduino/microcontroller
    Ensure UART communication is active between PC and Arduino

    # Act 
    Hold press the button for a second

    # Assert 
    PC terminal displays that the button has been pressed
    Timestamp same as duration of button pressed
    Only one message per press is sent

Test Case 3: Detection of Button Release
    [Makes sure that pressing the button sends the correct UART message to the PC]
    # Arrange 
    Same as test case 2
    Button is in pressed state

    # Act 
    Release button

    # Assert 
    PC terminal displays that the button has been released
    Message immediately sent after button is released

Test Case 4: Detection of Button multiple events
    [Verify multiple presses and releases are sent in the right order] 
    # Arrange 
    Connected button, UART connected 
   
    # Act 
    Press and release multiple times,eg. 4 times 
    
    # Assert 
    Sequence recieved on PC
    No missed messages and in correct order

Test Case 5: Debouncing check
    [Verify quick taps do not result in wrong transmissions from the UART] 
    # Arrange 
     UART active, button connected, has hardware and software debounce

    # Act 
    Quickly tap button
    
    # Assert 
    Only one message of button pressed and button released is shown

Test Case 6: LED on
    [Check that the PC command of turning the LED on , turns it on] 
    # Arrange 
    LED connected to output digital pin
    UART Active 
   
    # Act 
    Send LED on command using the PC Terminal 
    
    # Assert 
    LED turns on in a second

Test Case 7: LED off
    [Check that the PC command of turning off the LED, turns it off] 
    # Arrange 
    LED connected to output digital pin, already on at the moment
    UART Active 
   
    # Act 
    Send LED off command using the PC Terminal 
    
    # Assert 
    LED turns off in a second

Test Case 8: Lost connection and its recovery
    [Checking what happens when the UART connection is lost and re established] 
    # Arrange 
    Connection of UART between PC and Arduino 
   
    # Act 
    Unplug during the operation and plug again 
    
    # Assert 
    No data corruption
    No system crash errors
    Communication automatically is resumed

Test Case 9: Reliability
    [Test the performance under stress; continous fast inputs] 
    # Arrange 
    Connect button and LED
    Keep UART existing session 
   
    # Act 
    Fast button pressing and send commands alternatively 
    
    # Assert 
    All messages are recieved and given correctly
    No delay/data loss/errors







