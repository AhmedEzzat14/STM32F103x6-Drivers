/*
 * stm32f103x6_EXTI_driver.h
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */

#ifndef INC_STM32F103X6_EXTI_DRIVER_H_
#define INC_STM32F103X6_EXTI_DRIVER_H_

//------------------------------
// Includes
//------------------------------
#include "stm32f103x6.h"

//============================================================

//-----------------------
// Generic Macros
//-----------------------
#define HSI_RC_CLK						(uint32_t)8000000
#define HSE_CLK						    (uint32_t)16000000

//============================================================

/*
 * ==================================================
 * 		 APIs Supported by "MCAL RCC DRIVER"
 * ==================================================
 */
uint32_t MCAL_RCC_GetSYS_CLKFreq(void);
uint32_t MCAL_RCC_GetHCLKFreq(void);
uint32_t MCAL_RCC_GetPCLK1Freq(void);
uint32_t MCAL_RCC_GetPCLK2Freq(void);

#endif /* INC_STM32F103X6_RCC_DRIVER_H_ */
