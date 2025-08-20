/*
 * stm32f103x6_EXTI_driver.c
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */


#include "stm32f103x6_EXTI_driver.h"

//=========================================================================

//-------------------------------
// Generic Variables
//-------------------------------
void (*GP_IRQ_Callback[16])(void) = {NULL};

//=========================================================================

//-------------------------------
// Generic Macros
//-------------------------------
#define AFIO_GPIO_EXTI_Mapping(x)				((x == GPIOA)? 0:\
												 (x == GPIOB)? 1:\
												 (x == GPIOC)? 2:\
												 (x == GPIOD)? 3:-1)

/*
 * ========================================================================
 * 							Helper Functions
 * ========================================================================
 */
void Enable_NVIC(uint16_t IRQ_Number){
	switch(IRQ_Number){
		case 0:  NVIC_IRQ6_EXTI0_EN(); 	   break;
		case 1:  NVIC_IRQ7_EXTI1_EN(); 	   break;
		case 2:  NVIC_IRQ8_EXTI2_EN(); 	   break;
		case 3:  NVIC_IRQ9_EXTI3_EN(); 	   break;
		case 4:  NVIC_IRQ10_EXTI4_EN();    break;
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:  NVIC_IRQ23_EXTI_5_9_EN(); break;
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15: NVIC_IRQ40_EXTI_10_15_EN(); break;
	}
}

void Disable_NVIC(uint16_t IRQ_Number){
	switch(IRQ_Number){
		case 0:  NVIC_IRQ6_EXTI0_DIS(); 	  break;
		case 1:  NVIC_IRQ7_EXTI1_DIS(); 	  break;
		case 2:  NVIC_IRQ8_EXTI2_DIS(); 	  break;
		case 3:  NVIC_IRQ9_EXTI3_DIS(); 	  break;
		case 4:  NVIC_IRQ10_EXTI4_DIS();      break;
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:  NVIC_IRQ23_EXTI_5_9_DIS();   break;
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15: NVIC_IRQ40_EXTI_10_15_DIS(); break;
	}
}

void Set_EXTI(EXTI_PinConfig_t *EXTI_Config){
	// Configure the GPIO pin to be AF as floating input
	GPIO_PinConfig_t GPIO_Config;
	GPIO_Config.GPIO_PinNumber = EXTI_Config->EXTI_PIN.GPIO_PIN_Number;
	GPIO_Config.GPIO_MODE = GPIO_MODE_FLO;
	MCAL_GPIO_Init(EXTI_Config->EXTI_PIN.GPIOx_Port, &GPIO_Config);

	// Configure the EXTI line with AFIO port A,B,C,D
	uint8_t AFIO_EXTI_Index = (EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber) / 4;
	uint8_t AFIO_EXTI_Position = ((EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber) % 4) * 4;

	// Clear the four bits for the EXTI line
	AFIO->EXTICR[AFIO_EXTI_Index] &= ~(0xF << AFIO_EXTI_Position);

	// Set the four bits for the EXTI line
	AFIO->EXTICR[AFIO_EXTI_Index] |= ((AFIO_GPIO_EXTI_Mapping(EXTI_Config->EXTI_PIN.GPIOx_Port) & 0xF) << AFIO_EXTI_Position);

	// Configure the trigger condition
	// Clear trigger registers
	EXTI->RTSR &= ~(1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	EXTI->FTSR &= ~(1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);

	// Set trigger register
	if(EXTI_Config->Trigger_Case == EXTI_TRIGGER_RISING){
		EXTI->RTSR |= (1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	}
	else if(EXTI_Config->Trigger_Case == EXTI_TRIGGER_FALLING){
		EXTI->FTSR |= (1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	}
	else if(EXTI_Config->Trigger_Case == EXTI_TRIGGER_RISING_FALLING){
		EXTI->RTSR |= (1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
		EXTI->FTSR |= (1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	}

	// Set the IRQ callback function
	if(EXTI_Config->P_IRQ_CallBack != NULL){
		GP_IRQ_Callback[EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber] = EXTI_Config->P_IRQ_CallBack;
	}
	else{
		GP_IRQ_Callback[EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber] = NULL;
	}

	// Enable or disable the EXTI IRQ & NVIC
	if(EXTI_Config->IRQ_EN == EXTI_IRQ_EN){
		EXTI->IMR |= (1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
		Enable_NVIC(EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	}
	else{
		EXTI->IMR &= ~(1 << EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
		Disable_NVIC(EXTI_Config->EXTI_PIN.EXTI_PIN_LineNumber);
	}
}

/*
 * =========================================================================
 * 								ISR Functions
 * =========================================================================
 */
void EXTI0_IRQHandler(void){
	// Clear the pending bit for EXTI line 0
	EXTI->PR |= (1 << 0);

	// Call the IRQ callback function if set

	if (GP_IRQ_Callback[0] != NULL)
	{
		GP_IRQ_Callback[0]();
	}
}

void EXTI1_IRQHandler(void){
	// Clear the pending bit for EXTI line 1
	EXTI->PR |= (1 << 1);

	// Call the IRQ callback function if set

	if (GP_IRQ_Callback[1] != NULL)
	{
		GP_IRQ_Callback[1]();
	}
}

void EXTI2_IRQHandler(void){
	// Clear the pending bit for EXTI line 2
	EXTI->PR |= (1 << 2);

	// Call the IRQ callback function if set

	if (GP_IRQ_Callback[2] != NULL)
	{
		GP_IRQ_Callback[2]();
	}
}

void EXTI3_IRQHandler(void){
	// Clear the pending bit for EXTI line 3
	EXTI->PR |= (1 << 3);

	// Call the IRQ callback function if set

	if (GP_IRQ_Callback[3] != NULL)
	{
		GP_IRQ_Callback[3]();
	}
}

void EXTI4_IRQHandler(void){
	// Clear the pending bit for EXTI line 4
	EXTI->PR |= (1 << 4);

	// Call the IRQ callback function if set

	if (GP_IRQ_Callback[4] != NULL)
	{
		GP_IRQ_Callback[4]();
	}
}

void EXTI9_5_IRQHandler(void){
	if((EXTI->PR) & (1 << 5)){ EXTI->PR |= (1 << 5); if (GP_IRQ_Callback[5] != NULL){ GP_IRQ_Callback[5](); } }
	if((EXTI->PR) & (1 << 6)){ EXTI->PR |= (1 << 6); if (GP_IRQ_Callback[6] != NULL){ GP_IRQ_Callback[6](); } }
	if((EXTI->PR) & (1 << 7)){ EXTI->PR |= (1 << 7); if (GP_IRQ_Callback[7] != NULL){ GP_IRQ_Callback[7](); } }
	if((EXTI->PR) & (1 << 8)){ EXTI->PR |= (1 << 8); if (GP_IRQ_Callback[8] != NULL){ GP_IRQ_Callback[8](); } }
	if((EXTI->PR) & (1 << 9)){ EXTI->PR |= (1 << 9); if (GP_IRQ_Callback[9] != NULL){ GP_IRQ_Callback[9](); } }
}

void EXTI15_10_IRQHandler(void){
	if((EXTI->PR) & (1 << 10)){ EXTI->PR |= (1 << 10); if (GP_IRQ_Callback[10] != NULL){ GP_IRQ_Callback[10](); } }
	if((EXTI->PR) & (1 << 11)){ EXTI->PR |= (1 << 11); if (GP_IRQ_Callback[11] != NULL){ GP_IRQ_Callback[11](); } }
	if((EXTI->PR) & (1 << 12)){ EXTI->PR |= (1 << 12); if (GP_IRQ_Callback[12] != NULL){ GP_IRQ_Callback[12](); } }
	if((EXTI->PR) & (1 << 13)){ EXTI->PR |= (1 << 13); if (GP_IRQ_Callback[13] != NULL){ GP_IRQ_Callback[13](); } }
	if((EXTI->PR) & (1 << 14)){ EXTI->PR |= (1 << 14); if (GP_IRQ_Callback[14] != NULL){ GP_IRQ_Callback[14](); } }
	if((EXTI->PR) & (1 << 15)){ EXTI->PR |= (1 << 15); if (GP_IRQ_Callback[15] != NULL){ GP_IRQ_Callback[15](); } }
}

/*
 * ========================================================================
 * 				 APIs Supported by "MCAL EXTI GPIO DRIVER"
 * ========================================================================
 */

/**================================================================
  * @Fn				- MCAL_EXTI_GPIO_Init
  * @brief 			- this function is used to initialize the EXTI pin based on the configuration provided in the Mask/Trigger and IRQ Callback
  * @param [in] 	- EXTI_Config set by @ref EXTI_define, EXTI_trigger_define and EXTI_IRQ_define
  * @retval 		- none
  * Note 			- stm32f103xx have GPIO A,B,C,D,E but this package has only A and B fully and some of C and D
  *					- Also Mandatory to enable the RCC Clock for the GPIO port and AFIO before using it
  */
void MCAL_EXTI_GPIO_Init(EXTI_PinConfig_t *EXTI_Config){
	Set_EXTI(EXTI_Config);
}

/**================================================================
  * @Fn				- MCAL_EXTI_GPIO_DeInit
  * @brief 			- reset EXTI registers and NVIC corresponding IRQ Mask
  * @retval 		- none
  * Note 			- none
  */
void MCAL_EXTI_GPIO_DeInit(){
	// Reset all EXTI registers
	EXTI->IMR   = 0x00000000;
	EXTI->EMR   = 0x00000000;
	EXTI->RTSR  = 0x00000000;
	EXTI->FTSR  = 0x00000000;
	EXTI->SWIER = 0x00000000;
	EXTI->PR 	= 0xFFFFFFFF;

	// Disable  EXTI IRQs in NVIC
	NVIC_IRQ6_EXTI0_DIS();
	NVIC_IRQ7_EXTI1_DIS();
	NVIC_IRQ8_EXTI2_DIS();
	NVIC_IRQ9_EXTI3_DIS();
	NVIC_IRQ10_EXTI4_DIS();
	NVIC_IRQ23_EXTI_5_9_DIS();
	NVIC_IRQ40_EXTI_10_15_DIS();
}

/**================================================================
  * @Fn				- MCAL_EXTI_GPIO_Update
  * @brief 			- this function is used to initialize the EXTI pin based on the configuration provided in the Mask/Trigger and IRQ Callback
  * @param [in] 	- EXTI_Config set by @ref EXTI_define, EXTI_trigger_define and EXTI_IRQ_define
  * @retval 		- none
  * Note 			- stm32f103xx have GPIO A,B,C,D,E but this package has only A and B fully and some of C and D
  * 				- Also Mandatory to enable the RCC Clock for the GPIO port and AFIO before using it
  */
void MCAL_EXTI_GPIO_Update(EXTI_PinConfig_t *EXTI_Config){
	Set_EXTI(EXTI_Config);
}

