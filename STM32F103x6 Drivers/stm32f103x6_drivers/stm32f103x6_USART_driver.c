/*
 * stm32f103x6_EXTI_driver.c
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */

//----------------
// Includes
//----------------
#include "stm32f103x6_USART_driver.h"

//=========================================================================

//-------------------------------
// Generic Variables
//-------------------------------
UART_PinConfig_t *Global_UART_Config = NULL;

//=========================================================================

//-------------------------------
// Generic Macros
//-------------------------------

//=========================================================================

/*
 * ========================================================================
 * 				 				  ISR
 * ========================================================================
 */
// ISR
void USART1_IRQHandler(void){
	Global_UART_Config->P_IRQ_CallBack();
}

void USART2_IRQHandler(void){
	Global_UART_Config->P_IRQ_CallBack();
}

void USART3_IRQHandler(void){
	Global_UART_Config->P_IRQ_CallBack();
}


//=========================================================================

/*
 * ========================================================================
 * 				 APIs Supported by "MCAL EXTI GPIO DRIVER"
 * ========================================================================
 */

/**=====================================
 * @Fn			- MCAL_UART_INIT
 * @brief		- Initializes UART (Supported feature ASYNCH. Only)
 * @param [in]	- USARTx: where x can be(1...3 depending on device used)
 * @param [in]	- UART_config: all UART configuration
 * @retval		- None
 *
 * Note			- Support for now ASYNCH mode & 8 MHz
 */
void MCAL_UART_Init(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config){
	uint32_t PCLK = 0, BRR = 0;

	Global_UART_Config = UART_Config;

	if(USART1 == USARTx){
		RCC_USART1_CLK_EN();
	}
	else if(USART2 == USARTx){
		RCC_USART2_CLK_EN();
	}
	else if(USART3 == USARTx){
		RCC_USART3_CLK_EN();
	}

	// Enable the USART by writing the UE bit in USART_CR1 register to 1.
	USARTx->CR1 |= (1 << 13);

	// Enable TX and RX engines according to USART_Mode configuration
	// Bit 3 TE: Transmitter enable & Bit 2 RE: Receiver enable
	USARTx->CR1 |= UART_Config->UART_Mode;

	// Program the M bit in USART_CR1 to define the word length.
	USARTx->CR1 |= UART_Config->UART_PayLoad_Length;

	// Select Parity Mode
	// Bit 10 PCE: Parity control enable & Bit 9 PS: Parity selection
	USARTx->CR1 |= UART_Config->UART_ParityMode;

	// Program the number of stop bits in USART_CR2.
	USARTx->CR2 |= UART_Config->UART_StopBits;

	// USART HardWare flow control
	// Bit 8 RTSE: RTS enable & Bit 9 CTSE: CTS enable
	USARTx->CR3 |= UART_Config->HW_Flow_Ctrl;

	// Configuration of BRR (BaudRate Register)
	// PCLK1 for USART2, USART3
	// PCLK2 for USART1
	if(USARTx == USART1){
		//PCLK = MCAL_RCC_GetPCLK2Freq();
	}
	else{
		//PCLK = MCAL_RCC_GetPCLK1Freq();
	}

	BRR = UART_BRR_Register(PCLK, UART_Config->UART_BaudRate);
	USARTx->BRR = BRR;

	if((UART_Config->IRQ_Enable) != UART_IRQ_ENABLE_NONE){
		USARTx->CR1 |= UART_Config->IRQ_Enable;

		if(USART1 == USARTx){
			NVIC_IRQ_USART1_EN();
		}
		else if(USART2 == USARTx){
			NVIC_IRQ_USART2_EN();
		}
		else if(USART3 == USARTx){
			NVIC_IRQ_USART2_EN();
		}
	}
}

/**=====================================
 * @Fn			- MCAL_UART_DeINIT
 * @brief		- DeInitializes UART (Supported feature ASYNCH. Only)
 * @param [in]	- USARTx: where x can be(1...3 depending on device used)
 * @retval		- None
 *
 * Note			- Reset the model by the RCC
 */
void MCAL_UART_DeInit(USART_TypeDef *USARTx){
	if(USART1 == USARTx){
		RCC_USART1_CLK_RST_SET();
		NVIC_IRQ_USART1_DIS();
	}
	else if(USART2 == USARTx){
		RCC_USART2_CLK_RST_SET();
		NVIC_IRQ_USART2_DIS();
	}
	else if(USART3 == USARTx){
		RCC_USART3_CLK_RST_SET();
		NVIC_IRQ_USART3_DIS();
	}
}

void MCAL_UART_SetPins(USART_TypeDef *USARTx){
	GPIO_PinConfig_t UART_PinConfig;

	if(USART1 == USARTx){
		// PA9  TX1
		// PA10 RX1
		// PA11 CTS1
		// PA12 RTS1

		// PA9  TX1
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_9;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
		UART_PinConfig.GPIO_Output_Speed = GPIO_SPEED_10MHz;
		MCAL_GPIO_Init(GPIOA, &UART_PinConfig);

		// PA10  RX1
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_10;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
		MCAL_GPIO_Init(GPIOA, &UART_PinConfig);

		// PA11 CTS1
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_11;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
			MCAL_GPIO_Init(GPIOA, &UART_PinConfig);
		}

		// PA12 RTS1
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
			MCAL_GPIO_Init(GPIOA, &UART_PinConfig);
		}
	}
	else if(USART2 == USARTx){
		// PA2 TX2
		// PA3 RX2
		// PA0 CTS2
		// PA1 RTS2

		// PA2 TX2
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_2;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
		UART_PinConfig.GPIO_Output_Speed = GPIO_SPEED_10MHz;
		MCAL_GPIO_Init(GPIOA, &UART_PinConfig);

		// PA3 RX2
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_3;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
		MCAL_GPIO_Init(GPIOA, &UART_PinConfig);

		// PA0 CTS2
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
			MCAL_GPIO_Init(GPIOA, &UART_PinConfig);
		}

		// PA1 RTS2
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_1;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
			MCAL_GPIO_Init(GPIOA, &UART_PinConfig);
		}
	}
	else if(USART3 == USARTx){
		// PB10 TX3
		// PB11 RX3
		// PB13 CTS3
		// PB14 RTS3

		// PB10 TX3
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_10;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
		UART_PinConfig.GPIO_Output_Speed = GPIO_SPEED_10MHz;
		MCAL_GPIO_Init(GPIOB, &UART_PinConfig);

		// PB11 RX3
		UART_PinConfig.GPIO_PinNumber = GPIO_PIN_11;
		UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
		MCAL_GPIO_Init(GPIOB, &UART_PinConfig);

		// PB13 CTS3
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_FLO;
			MCAL_GPIO_Init(GPIOB, &UART_PinConfig);
		}

		// PB14 RTS3
		if((Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_RTS) | (Global_UART_Config->HW_Flow_Ctrl == UART_HW_FLW_CTRL_CTS)){
			UART_PinConfig.GPIO_PinNumber = GPIO_PIN_14;
			UART_PinConfig.GPIO_MODE = GPIO_MODE_AF_PP;
			MCAL_GPIO_Init(GPIOB, &UART_PinConfig);
		}
	}
}

void MCAL_UART_SendData(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config, uint16_t *PxBuffer, PollingMechanism_t polling_status){
	// Wait until TXE flag is set in SR
	if(polling_status == Enable){
		while (!(USARTx->SR & (1 << 7)));
	}

	/* When transmitting with the parity enabled (PCE bit set to 1 in the USART_CR1 register),
	 * the value written in the MSB (bit 7 or bit 8 depending on the data length) has no effect
	 * because it is replaced by the parity.
	 * When receiving with the parity enabled, the value read in the MSB bit is the received parity
	 * bit.
	 */
	if((UART_Config->UART_PayLoad_Length) == UART_PayLoad_Length_8B){
		USARTx->DR = (*PxBuffer & (uint16_t)0x01FF);
	}
	else{
		// If the Data sent is 8-bit
		USARTx->DR = (*PxBuffer & (uint16_t)0xFF);
	}
}

void MCAL_UART_ReceiveData(USART_TypeDef *USARTx, UART_PinConfig_t *UART_Config, uint16_t *PxBuffer, PollingMechanism_t polling_status){
	// Wait until RXNE flag is set in SR
	if(polling_status == Enable){
		while (!(USARTx->SR & (1 << 5)));
	}

	if(UART_Config->UART_PayLoad_Length == UART_PayLoad_Length_9B){
		if(UART_Config->UART_ParityMode == UART_Parity_DIS){
			*((uint16_t *)PxBuffer) = USARTx->DR;
		}
		else{
			*((uint16_t *)PxBuffer) = (USARTx->DR & (uint8_t)0xFF);
		}
	}
	else{
		// This for Data sent 8-bit
		if(UART_Config->UART_ParityMode == UART_Parity_DIS){
			*((uint16_t *)PxBuffer) = USARTx->DR;
		}
		else{
			*((uint16_t *)PxBuffer) = (USARTx->DR & (uint8_t)0x7F);
		}
	}
}

void MCAL_UART_WAIT_TC(USART_TypeDef *USARTx){
	// Wait until TC flag is set in SR
	// Bit 6 TC: Transmission complete
	//	0: Transmission is not complete
	//	1: Transmission is complete
	while (!(USARTx->SR & (1 << 6)));
}
