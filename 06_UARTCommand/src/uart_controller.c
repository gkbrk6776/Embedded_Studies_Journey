#include "uart_controller.h"
#include "hal_uart.h"
#include "hal_gpio.h"
#include <string.h>
#include <stdio.h>

#define MAX_BUFFER_SIZE 32

static uint8_t rx_buffer[MAX_BUFFER_SIZE];
static uint8_t rx_index = 0;

/* 
 * UartController_Init: 
 * WHAT: System initialization for the UART communication module.
 * WHY: To ensure the communication starts in a known state and tells the user 
 *      that the system is powered on and ready to receive commands.
 * WHEN: Called once at the start of the program (Setup phase).
 */
void UartController_Init(void) {
    const char *msg = "\r\n--- UART Command System Ready ---\r\nType 'LED_ON' or 'LED_OFF'\r\n> ";
    /* 
     * HAL_UART_Transmit: 
     * HOW: Takes the string message, its length, and a timeout to send bytes over the wire.
     */
    HAL_UART_Transmit((uint8_t*)msg, strlen(msg), 100);
}

/*
 * ProcessCommand:
 * WHAT: The "Brain" of the command system. It interprets raw strings as logical actions.
 * WHY: Decouples the low-level character receiving from the high-level application logic.
 * HOW: Uses string comparison (strcmp) to match received energy to predefined commands.
 */
static void ProcessCommand(const char *cmd) {
    if (strcmp(cmd, "LED_ON") == 0) {
        HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_SET);
        const char *resp = "OK: LED is now ON\r\n> ";
        HAL_UART_Transmit((uint8_t*)resp, strlen(resp), 100);
    } 
    else if (strcmp(cmd, "LED_OFF") == 0) {
       /* 
        * RESET logic: Turns the physical pin back to 0V (Low).
        */
       HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_RESET);
       const char *resp = "OK: LED is now OFF\r\n> ";
       HAL_UART_Transmit((uint8_t*)resp, strlen(resp), 100); 
    } 
    else {
        /*
         * Error Handling: Essential in embedded systems to let the user know 
         * that the input was received but not recognized.
         */
        const char *err = "ERROR: Unknown Command\r\n> ";
        HAL_UART_Transmit((uint8_t*)err, strlen(err), 100);
    }
}

/*
 * UartController_Update:
 * WHAT: Continuous polling loop for UART data.
 * WHERE: Called inside the main while(1) loop (The Super Loop).
 * WHY: UART is "Asynchronous" (data can come at any time). We must check 
 *      the hardware frequently to avoid losing incoming characters.
 */
void UartController_Update(void) {
    uint8_t received_char;
    
    /* 
     * HAL_UART_Receive (Polling Mode):
     * HOW: Checks the UART data register. Returns HAL_OK if a character arrived.
     * WHY timeout is short (10ms): If we wait too long, other parts of the system 
     *                              (like LED blinking) might stutter.
     */
    if (HAL_UART_Receive(&received_char, 1, 10) == HAL_OK) {
        
        /* 
         * ECHO: Sends the character back to the transmitter.
         * WHY: Terminals are usually "dark". Sending the character back 
         *      allows the user to see what they are typing.
         */
        HAL_UART_Transmit(&received_char, 1, 10);

        /* 
         * Detect Command Termination:
         * WHAT: Standard protocol uses '\r' (Carriage Return) or '\n' (Line Feed).
         * WHY: We need to know when the "sentence" ends to start processing.
         */
        if (received_char == '\r' || received_char == '\n') {
            /* 
             * Null Termination: Strings in C must end with '\0'.
             * WHY: Without this, 'strcmp' wouldn't know where the word ends.
             */
            rx_buffer[rx_index] = '\0'; 
            
            printf("\nDEBUG: Processing UART Command: %s\n", rx_buffer);
            ProcessCommand((char*)rx_buffer);
            
            /* RESET Index: Prepare the buffer for the next sentence. */
            rx_index = 0; 
        } 
        else if (rx_index < MAX_BUFFER_SIZE - 1) {
            /* 
             * BUFFERING:
             * HOW: Storing each character at the current index and moving to the next.
             * WHY: UART gives us characters one-by-one, but we need the whole word.
             */
           rx_buffer[rx_index++] = received_char; 
        }
    }
}
