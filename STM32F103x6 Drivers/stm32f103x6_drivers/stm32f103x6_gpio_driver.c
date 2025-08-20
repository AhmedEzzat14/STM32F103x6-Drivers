/*
 * stm32f103x6_gpio_driver.c
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */


#include "stm32f103x6_gpio_driver.h"

/**================================================================
  * @Fn				- get_CRLH_position
  * @brief 			- Function used to return the position of the selected pin to determine the 4 bits that changed
  * @param [in]  	- pinNo: number of pin from 0 ... 15
  * @retval 		- Number of the bits shifted
  * Note 			- none
  */
sint8_t Get_CRLH_Position(uint16_t PinNumber){
	switch(PinNumber){
		case GPIO_PIN_0:  return 0;  break;
		case GPIO_PIN_1:  return 4;  break;
		case GPIO_PIN_2:  return 8;  break;
		case GPIO_PIN_3:  return 12; break;
		case GPIO_PIN_4:  return 16; break;
		case GPIO_PIN_5:  return 20; break;
		case GPIO_PIN_6:  return 24; break;
		case GPIO_PIN_7:  return 20; break;
		case GPIO_PIN_8:  return 0;  break;
		case GPIO_PIN_9:  return 4;  break;
		case GPIO_PIN_10: return 8;  break;
		case GPIO_PIN_11: return 12; break;
		case GPIO_PIN_12: return 16; break;
		case GPIO_PIN_13: return 20; break;
		case GPIO_PIN_14: return 24; break;
		case GPIO_PIN_15: return 28; break;
	}
	return Wrong_RET_Val;
}

/**================================================================
  * @Fn				- MCAL_GPIO_Init
  * @brief 			- Initializes GPIOx PINy
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in] 	- pinConfig: pointer to GPIO_PinConfig_t structure that contains the config info for pin
  * @retval 		- none
  * Note 			- stm32f103xx have GPIO A,B,C,D,E but this package has only A and B fully and some of C and D
  */
void MCAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_PinConfig_t *PinConfig){
	// Prevent User from Using PA13 PA14 PA15 & PB3 PB4 as used for debugging and programming
	if((GPIOx == GPIOA) && ((PinConfig->GPIO_PinNumber == GPIO_PIN_13) || (PinConfig->GPIO_PinNumber == GPIO_PIN_14) || (PinConfig->GPIO_PinNumber == GPIO_PIN_15))){
		/* Do Nothing */
	}
	else if((GPIOx == GPIOB) && ((PinConfig->GPIO_PinNumber == GPIO_PIN_3) || (PinConfig->GPIO_PinNumber == GPIO_PIN_4))){
		/* Do Nothing */
	}
	else{
		// Port configuration register low  (GPIOx_CRL) from 0 >> 7
		// Port configuration register High (GPIOx_CRH) from 8 >> 15

		volatile uint32_t *config_register = NULL;
		uint8_t PIN_Config = 0;

		config_register = (PinConfig->GPIO_PinNumber < 8) ? &GPIOx->CRL : &GPIOx->CRH;

		// Clear CNFx & MODEx
		(*config_register) &= ~(0x0F << Get_CRLH_Position(PinConfig->GPIO_PinNumber));

		// Check if PIN is Output Mode
		if((PinConfig->GPIO_MODE == GPIO_MODE_PP) || (PinConfig->GPIO_MODE == GPIO_MODE_OD) || (PinConfig->GPIO_MODE == GPIO_MODE_AF_PP) || (PinConfig->GPIO_MODE == GPIO_MODE_AF_OD)){
			PIN_Config = (((PinConfig->GPIO_MODE -4) << 2) | ((PinConfig->GPIO_Output_Speed) & 0x0F));
		}
		else{ // Input Mode MODEx = 0x00
			if((PinConfig->GPIO_MODE == GPIO_MODE_Analog) || PinConfig->GPIO_MODE == GPIO_MODE_FLO){
				PIN_Config = ((PinConfig->GPIO_MODE << 2));
			}
			else if(PinConfig->GPIO_MODE == GPIO_MODE_AF_FLO){
				PIN_Config = ((GPIO_MODE_FLO) << 2);
			}
			else{
				PIN_Config = ((GPIO_MODE_PU) << 2);
				if((PinConfig->GPIO_MODE) == GPIO_MODE_PU){
					// Table 20. Port bit configuration table PxODR = 1
					GPIOx->ODR |= PinConfig->GPIO_PinNumber;
				}
				else{
					// Table 20. Port bit configuration table PxODR = 0
					GPIOx->ODR &= ~(PinConfig->GPIO_PinNumber);
				}
			}
		}

		// Set CNFx & MODEx
		(*config_register) |= ((PIN_Config) << Get_CRLH_Position(PinConfig->GPIO_PinNumber));
	}
}

/**================================================================
  * @Fn				- MCAL_GPIO_Reset
  * @brief 			- Reset all GPIOx regesters
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @retval 		- None
  * Note 			- None
  */
void MCAL_GPIO_Denit(GPIO_TypeDef *GPIOx){
	if(GPIOx == GPIOA){
		RCC_GPIOA_CLK_RST_SET();
	}
	else if(GPIOx == GPIOB){
		RCC_GPIOB_CLK_RST();
		RCC_GPIOB_CLK_RST_SET();
	}
	else if(GPIOx == GPIOC){
		RCC_GPIOC_CLK_RST();
		RCC_GPIOC_CLK_RST_SET();
	}
	else if(GPIOx == GPIOD){
		RCC_GPIOD_CLK_RST();
		RCC_GPIOD_CLK_RST_SET();
	}
	else if(GPIOx == GPIOE){
		RCC_GPIOE_CLK_RST();
		RCC_GPIOE_CLK_RST_SET();
	}
}

/**================================================================
  * @brief 			- Read specific pin
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in]  	- pinNo: can be (0...15 depends on GPIOx) to select pin number
  * @retval 		- the input value (two values based on @ref GPIO_PIN_state)
  * Note 			- None
  */
uint8_t MCAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t PinNumber){
	uint8_t BitStatus = 0;

	if((GPIOx->IDR & PinNumber) == (uint32_t)GPIO_PIN_RST){
		BitStatus = GPIO_PIN_RST;
	}
	else{
		BitStatus = GPIO_PIN_SET;
	}

	return BitStatus;
}

/**================================================================
  * @Fn				- MCAL_GPIO_READPORT
  * @brief 			- Read all pins in the port
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @retval 		- the input value for all the port (two values for each pin of the port based on @ref GPIO_PIN_state )
  * Note 			- None
  */
uint16_t MCAL_GPIO_ReadPort(GPIO_TypeDef *GPIOx){
	uint16_t PortStatus;
	PortStatus = GPIOx->IDR;
	return PortStatus;
}

/**================================================================
  * @Fn				- MCAL_GPIO_WRITEPIN
  * @brief 			- Write on specific pin
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in]  	- pinNo: can be (0...15 depends on GPIOx) to select pin number
  * @param [in]  	- Value: the sate of the pin (can be two values based on @ref GPIO_PIN_state)
  * @retval 		- None
  * Note 			- None
  */
void MCAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t PinNumber, uint16_t value){
	if(value == GPIO_PIN_RST){
		// BSy: Port x Set bit y (y= 0 .. 15)
		// These bits are write-only and can be accessed in Word mode only.
		// 0: No action on the corresponding ODRx bit
		// 1: Set the corresponding ODRx bit
		GPIOx->BSRR = PinNumber;
	}
	else{
		// BRy: Port x Reset bit y (y= 0 .. 15)
		// These bits are write-only and can be accessed in Word mode only.
		// 0: No action on the corresponding ODRx bit
		// 1: Reset the corresponding ODRx bit
		GPIOx->BRR = PinNumber;
	}
}

/**================================================================
  * @Fn				- MCAL_GPIO_WRITEPORT
  * @brief 			- Write on all pins in the port
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in]  	- Value: the sate of all pins of specific port (can be two values for each pin of the port based on @ref GPIO_PIN_state)
  * @retval 		- None
  * Note 			- None
  */
void MCAL_GPIO_WritePort(GPIO_TypeDef *GPIOx, uint16_t value){
	GPIOx->ODR = (uint32_t) value;
}

/**================================================================
  * @Fn				- MCAL_GPIO_TOGGLEPIN
  * @brief 			- Toggle on specific pin
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in]  	- pinNo: can be (0...15 depends on GPIOx) to select pin number
  * @retval 		- None
  * Note 			- None
  */
void MCAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t PinNumber){
	GPIOx->ODR ^= (uint32_t)PinNumber;
}

/**================================================================
  * @Fn				- MCAL_GPIO_LOCKPIN
  * @brief 			- Lock specific pin
  * @param [in]  	- GPIOx: x can be (A....E depends on device) to select GPIO Peripherals
  * @param [in]  	- pinNo: can be (0...15 depends on GPIOx) to select pin number
  * @retval 		- Enable if pin config is locked or Error if pin is not locked (Ok and Error are based on @ref GPIO_PIN_LOCK_state)
  * Note 			- None
  */
uint8_t MCAL_GPIO_LockPin(GPIO_TypeDef *GPIOx, uint16_t PinNumber){
	//	Bit 16 LCKK[16]: Lock key
	//	This bit can be read anytime. It can only be modified using the Lock Key Writing Sequence.
	//	0: Port configuration lock key not active
	//	1: Port configuration lock key active. GPIOx_LCKR register is locked until the next reset.
	//	LOCK key writing sequence:
	//	Write 1
	//	Write 0
	//	Write 1
	//	Read 0
	//	Read 1 (this read is optional but confirms that the lock is active)
	//	Note: During the LOCK Key Writing sequence, the value of LCK[15:0] must not change.
	//	Any error in the lock sequence will abort the lock.
	//	Bits 15:0 LCKy: Port x Lock bit y (y= 0 .. 15)
	//	These bits are read write but can only be written when the LCKK bit is 0.
	//	0: Port configuration not locked
	//	1: Port configuration locked.

	// Set the LCKK[16]
	volatile uint32_t tmp = (1 << 16);

	// Set the LCKy
	tmp |= PinNumber;

	// Write 1
	GPIOx->LCKR = tmp;

	// Write 0
	GPIOx->LCKR = PinNumber;

	// Write 1
	GPIOx->LCKR = tmp;

	// Read 0
	tmp = GPIOx->LCKR;

	if((uint32_t)((GPIOx->LCKR) & (1 << 16))){
		return GPIO_RET_LOCK_EN;
	}
	else{
		return GPIO_RET_LOCK_DIS;
	}
}
