/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include <stdint.h>
#include<math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/BLE_UART.h"

#define PWM_NOMINAL 3000

void Process_BLE_UART_Data(char BLE_UART_Buffer[])
{
    if(Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN"))
    {
        LED2_Output(RGB_LED_GREEN);
    }
    else if(Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF"))
    {
        LED2_Output(RGB_LED_OFF);
    }
    else
    {
        printf("BLE UART Command Not Found\n");
    }
}

int main(void)
{


 //Initial main function from lab
    DisableInterrupts();
    Clock_Init48MHz();
    LED2_Init();
    EUSCI_A0_UART_Init_Printf();
    BLE_UART_Init();
    Motor_Init();
    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};
    EnableInterrupts();
    Clock_Delay1ms(1000);
    BLE_UART_OutString("BLE UART Active\r\n");
    Clock_Delay1ms(1000);

    while(1)
    {

        int string_size = BLE_UART_InString(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);
        printf("BLE UART Data: ");

        for(int i = 0; i < string_size; i++)
        {
            printf("%c", BLE_UART_Buffer[i]);
        }

        printf("\n");

        Process_BLE_UART_Data(BLE_UART_Buffer);

    }


/*
    //6.1A fixed Byte Transmission
    DisableInterrupts();
    Clock_Init48MHz();
    BLE_UART_Init();
    EnableInterrupts();

    while(1)
    {
        BLE_UART_OutChar(0xAA);
        Clock_Delay1ms(500);

        BLE_UART_OutChar(0x55);
        Clock_Delay1ms(500);

        BLE_UART_OutChar(0xFF);
        Clock_Delay1ms(500);

        BLE_UART_OutChar(0x00);
        Clock_Delay1ms(500);
    }
*/

/*
    //6.1B UART Transmission Using PMOD SWT

    while(1)
    {
        uint8_t switch_state = PMOD_SWT_Input();
        uint8_t byte_to_send = 0x00;

        switch(switch_status)
            {
            case 0x01:
                byte_to_send = 0xAA;
               break;

           case 0x02:
               byte_to_send = 0x10;
               break;

           case 0x04:
                byte_to_send = 0xF0;
               break;

           case 0x08:
               byte_to_send = 0x0F;
               break;

           default:
               byte_to_send = 0x00;
               break;


        }

    }


}

//6.2 BLE Controller

#define MOTOR_SPEED 50


void Process_Controller_Packet(uint8_t button, uint8_t pressed)
{

    if(pressed == '0')
    {
        Motor_Stop();
        return;
    }

    switch(button)
    {
        case '5':       // Up arrow
            Motor_Forward(MOTOR_SPEED, MOTOR_SPEED);
            break;

        case '6':       // Down arrow
            Motor_Backward(MOTOR_SPEED, MOTOR_SPEED);
            break;

        case '7':       // Left arrow
            Motor_Left(MOTOR_SPEED, MOTOR_SPEED);
            break;

        case '8':       // Right arrow
            Motor_Right(MOTOR_SPEED, MOTOR_SPEED);
            break;

        default:
            // Stop for an unknown button
            Motor_Stop();
            break;
    }
}
*/
int main(void)
{
    uint8_t first_byte;
    uint8_t packet_type;
    uint8_t button;
    uint8_t pressed;
    uint8_t checksum;
    uint8_t sum;
    uint8_t expected_checksum;

    DisableInterrupts();

    Clock_Init48MHz();
    BLE_UART_Init();
    Motor_Init();

    // Make sure the robot is stopped at startup
    Motor_Stop();

    EnableInterrupts();

    while(1)
    {
        // Wait for the beginning of a Bluefruit packet
        first_byte = BLE_UART_InChar();

        if(first_byte == '!')
        {
            // Read the packet type
            packet_type = BLE_UART_InChar();

            // 'B' identifies a button/controller packet
            if(packet_type == 'B')
            {
                button = BLE_UART_InChar();
                pressed = BLE_UART_InChar();
                checksum = BLE_UART_InChar();

                // Calculate the expected checksum
                sum = (uint8_t)('!' + 'B' + button + pressed);
                expected_checksum = (uint8_t)(~sum);

                if(checksum == expected_checksum)
                {
                    Process_Controller_Packet(button, pressed);
                }
                else
                {
                    // Stop if the packet is invalid
                    Motor_Stop();
                }
            }
        }
    }
}
