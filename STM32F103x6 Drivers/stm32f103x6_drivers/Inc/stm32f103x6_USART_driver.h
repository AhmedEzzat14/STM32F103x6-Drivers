/*
 * stm32f103x6_USART_driver.h
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */

#ifndef INC_STM32F103X6_USART_DRIVER_H_
#define INC_STM32F103X6_USART_DRIVER_H_

//----------------
// Includes
//----------------
#include "stm32f103x6.h"
#include "stm32f103x6_gpio_driver.h"
#include "stm32f103x6_RCC_driver.h"

//============================================================

//------------------------------------------
// User Type Definitions (Structures)
//------------------------------------------
typedef struct{
	uint8_t  UART_Mode	  	     ;	// Specifies TX/RX Enable/Disable
								    // This parameter must be set base on @ref UART_MODE_define

	uint32_t UART_BaudRate		 ;  // This member configures UART communication baudrate
	  	   	   	   	   	   	   	    // This parameter must be set base on @ref UART_BAUDRATE_define

	uint8_t  UART_PayLoad_Length ;  // Specifies Number of data bits transmitted or received in data frame
									// This parameter must be set base on @ref UART_PayLoad_Length_define

	uint8_t	 UART_ParityMode	 ;  // Specifies parity mode
									// This parameter must be set base on @ref UART_Parity_define

	uint8_t	 UART_StopBits		 ;	// Specifies the number of stop bits transmitted
									// This parameter must be set base on @ref UART_StopBits_define

	uint32_t HW_Flow_Ctrl		 ;	// Specifies whether hardware flow control enabled or disabled
    								// This parameter must be set base on @ref UART_HW_FLW_CTRL_define

	uint8_t IRQ_Enable			 ;	// Specifies whether hardware flow control enabled or disabled
									// This parameter must be set base on @ref UART_IRQ_ENABLE_define

	void(* P_IRQ_CallBack)(void) ;	// Set the C function which will be call when interrupt happens
}UART_PinConfig_t;

typedef enum{
	Disable,
	Enable
}PollingMechanism_t;

//============================================================

//------------------------------------------
// Macros Configuration References
//------------------------------------------

// @ref UART_MODE_define
// Bit 3 TE: Transmitter enable
//	0: Transmitter is disabled
//	1: Transmitter is enabled
// Bit 2 RE: Receiver enable
//	0: Receiver is disabled
//	1: Receiver is enabled and begins searching for a start bit
#define UART_MODE_TX							(uint32_t)(1 << 3)
#define UART_MODE_RX							(uint32_t)(1 << 2)
#define UART_MODE_TX_TX							(uint32_t)((1 << 3) | (1 << 2))

// @ref UART_BAUDRATE_define
#define UART_BaudRate_2400						2400
#define UART_BaudRate_9600						9600
#define UART_BaudRate_19200						19200
#define UART_BaudRate_57600						57600
#define UART_BaudRate_115200					115200
#define UART_BaudRate_230400					230400
#define UART_BaudRate_460800					460800
#define UART_BaudRate_921600					921600
#define UART_BaudRate_2250000					2250000
#define UART_BaudRate_4500000					4500000

// @ref UART_PayLoad_Length_define
// Bit 12 M: Word length
//	0: 1 Start bit, 8 Data bits, n Stop bit
//	1: 1 Start bit, 9 Data bits, n Stop bit
#define UART_PayLoad_Length_8B					(uint32_t)(0)
#define UART_PayLoad_Length_9B					(uint32_t)(1 << 12)

// @ref UART_Parity_define
// Bit 10 PCE: Parity control enable
//	0: Parity control disabled
//	1: Parity control enabled
// Bit 9 PS: Parity selection
//	0: Even parity
//	1: Odd parity
#define UART_Parity_DIS							(uint32_t)(0)
#define UART_Parity_EVEN						(uint32_t)(1 << 10)
#define UART_Parity_ODD							(uint32_t)((1 << 9) | (1 << 10))

// @ref UART_StopBits_define
// Bits 13:12 STOP: STOP bits
//	00: 1 Stop bit
//	01: 0.5 Stop bit
//	10: 2 Stop bits
//	11: 1.5 Stop bit
// The 0.5 Stop bit and 1.5 Stop bit are not available for UART4 & UART5
#define UART_StopBits_Half						(uint32_t)(1 << 12)
#define UART_StopBits_1							(uint32_t)(0)
#define UART_StopBits_1_Half					(uint32_t)(3 << 12)
#define UART_StopBits_2							(uint32_t)(2 << 12)

// @ref UART_HW_FLW_CTRL_define
// Bit 9 CTSE: CTS enable (Clear to Send)
//	0: CTS hardware flow control disabled
//	1: CTS mode enabled, data is only transmitted when the CTS input is asserted (tied to 0). If

// Bit 8 RTSE: RTS enable (Resquest to Send)
//	0: RTS hardware flow control disable
//	1: RTS interrupt enabled, data is only requested when there is space in the receive buffer.
#define UART_HW_FLW_CTRL_DIS					(uint32_t)(0)
#define UART_HW_FLW_CTRL_CTS					(uint32_t)(1 << 9)
#define UART_HW_FLW_CTRL_RTS					(uint32_t)(1 << 8)
#define UART_HW_FLW_CTRL_CTS_RTS				(uint32_t)((1 << 9) | (1 << 8))

// @ref UART_IRQ_ENABLE_define
#define UART_IRQ_ENABLE_NONE					(uint32_t)(0)
#define UART_IRQ_ENABLE_RXNEIE					(uint32_t)(1 << 5)
#define UART_IRQ_ENABLE_TCIE					(uint32_t)(1 << 6)
#define UART_IRQ_ENABLE_TXEIE					(uint32_t)(1 << 7)
#define UART_IRQ_ENABLE_PEIE					(uint32_t)(1 << 8)

//============================================================

// BaudRate calculation
// USARTDIV = Fclk/(16 * BaudRate)
// USARTDIV_MUL100 = (25 * Fclk)/(4 * BaudRate)
// Mantissa = Integer part of (USARTDIV)
// Mantissa_MUL100 = Integer part of (USARTDIV) * 100
// DIV_Fractiion = (((USARTDIV_MUL100 - Mantissa_MUL100) * 16) / 100)
#define USARTDIV(_PCLK_, _BAUD_)			(uint32_t)(_PCLK_/(16 * _BAUD_))
#define USARTDIV_MUL100(_PCLK_, _BAUD_)		(uint32_t)((25 * _PCLK_)/(4 * _BAUD_))
#define Mantissa(_PCLK_, _BAUD_)			(uint32_t)(USARTDIV(_PCLK_, _BAUD_))
#define Mantissa_MUL100(_PCLK_, _BAUD_)		(uint32_t)(USARTDIV(_PCLK_, _BAUD_) * 100)
#define DIV_Fractiion(_PCLK_, _BAUD_)		(uint32_t)(((USARTDIV_MUL100(_PCLK_, _BAUD_) - Mantissa_MUL100(_PCLK_, _BAUD_)) * 16) / 100)
#define UART_BRR_Register(_PCLK_, _BAUD_)	((Mantissa(_PCLK_, _BAUD_) << 4) | (DIV_Fractiion(_PCLK_, _BAUD_) & 0xF))

/*
 * ==================================================
 * 		 APIs Supported by "MCAL USART DRIVER"
 * ==================================================
 */
void MCAL_UART_Init(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config);
void MCAL_UART_DeInit(USART_TypeDef *USARTx);

void MCAL_UART_SetPins(USART_TypeDef *USARTx);

void MCAL_UART_SendData(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config, uint16_t *PxBuffer, PollingMechanism_t polling_status);
void MCAL_UART_ReceiveData(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config, uint16_t *PxBuffer, PollingMechanism_t polling_status);

void MCAL_UART_WAIT_TC(USART_TypeDef *USARTx);

#endif /* INC_STM32F103X6_USART_DRIVER_H_ */
