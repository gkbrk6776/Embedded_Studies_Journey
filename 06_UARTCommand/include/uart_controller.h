#ifndef UART_CONTROLLER_H
#define UART_CONTROLLER_H

/* 
 * UartController_Init: Initializes the UART system and welcome message.
 */
void UartController_Init(void);

/* 
 * UartController_Update: Checks for incoming characters and handles commands.
 */
void UartController_Update(void);

#endif // UART_CONTROLLER_H
