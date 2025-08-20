/*
 * stm32f103x6_gpio_driver.h
 *
 *  Created on: Aug 10, 2025
 *      Author: Ahmed Ezzat
 */

#ifndef INC_STM32F103X6_GPIO_DRIVER_H_
#define INC_STM32F103X6_GPIO_DRIVER_H_

//------------------------------
// Includes
//------------------------------
#include "stm32f103x6.h"

//============================================================

//------------------------------------------
// User Type Definitions (Structures)
//------------------------------------------
typedef struct{
	uint16_t GPIO_PinNumber;        // Specifies GPIO pin to configure
						         	// This Parameter can be set based on @ref GPIO_PIN_define

	uint16_t GPIO_MODE;	        	// Specifies the Mode of GPIO
							   	    // This Parameter can be value at @ref GPIO_MODE_define

	uint16_t GPIO_Output_Speed;		// Specifies the output speed of the GPIO
							   	    // This Parameter can be value at @ref GPIO_SPEED_define
}GPIO_PinConfig_t;

//============================================================

// @ref GPIO_PIN_STATE
#define GPIO_PIN_SET					1
#define GPIO_PIN_RST					0

// @ref GPIO_RET_LOCK
#define GPIO_RET_LOCK_EN				1
#define GPIO_RET_LOCK_DIS				0

// Returned Wrong value
#define Wrong_RET_Val					-1

//============================================================

//------------------------------------------
// Macros Configuration References
//------------------------------------------

// @ref GPIO_PIN_define
#define GPIO_PIN_0							(uint16_t)(0x0001)
#define GPIO_PIN_1							(uint16_t)(0x0002)
#define GPIO_PIN_2							(uint16_t)(0x0004)
#define GPIO_PIN_3							(uint16_t)(0x0008)
#define GPIO_PIN_4							(uint16_t)(0x0010)
#define GPIO_PIN_5							(uint16_t)(0x0020)
#define GPIO_PIN_6							(uint16_t)(0x0040)
#define GPIO_PIN_7							(uint16_t)(0x0080)
#define GPIO_PIN_8							(uint16_t)(0x0100)
#define GPIO_PIN_9							(uint16_t)(0x0200)
#define GPIO_PIN_10							(uint16_t)(0x0400)
#define GPIO_PIN_11							(uint16_t)(0x0800)
#define GPIO_PIN_12							(uint16_t)(0x1000)
#define GPIO_PIN_13							(uint16_t)(0x2000)
#define GPIO_PIN_14							(uint16_t)(0x4000)
#define GPIO_PIN_15							(uint16_t)(0x8000)
#define GPIO_PIN_ALL						(uint16_t)(0xFFFF)

#define GPIO_PIN_MASK						0x0000FFFFu

// @ref GPIO_MODE_define
// 0: Analog mode
// 1: Floating input (reset state)
// 2: Input with pull-up
// 3: Input with pull-down
// 4: General purpose output push-pull
// 5: General purpose output Open-drain
// 6: Alternate function output Push-pull
// 7: Alternate function output Open-drain
// 8: Alternate function input
#define GPIO_MODE_Analog							0x00000000u      // Analog Mode
#define GPIO_MODE_FLO								0x00000001u      // Floating Input Mode
#define GPIO_MODE_PU								0x00000002u      // Pull-Up Input Mode
#define GPIO_MODE_PD								0x00000003u      // Pull-Down Input Mode
#define GPIO_MODE_PP								0x00000004u      // Push-Pull Output Mode
#define GPIO_MODE_OD								0x00000005u      // Open-Drain Output Mode
#define GPIO_MODE_AF_PP								0x00000006u      // Alternate Function Push-Pull Output Mode
#define GPIO_MODE_AF_OD								0x00000007u      // Alternate Function Open-Drain Output Mode
#define GPIO_MODE_AF_FLO							0x00000008u      // Alternate Function Floating Input Mode

// @ref GPIO_SPEED_define
// 1: Output mode, max speed 2 MHz.
// 2: Output mode, max speed 10 MHz.
// 3: Output mode, max speed 50 MHz
#define GPIO_SPEED_10MHz							0x00000001u      // Output mode, max speed 10 MHz
#define GPIO_SPEED_2MHz 							0x00000002u      // Output mode, max speed 2 MHz
#define GPIO_SPEED_50MHz							0x00000004u      // Output mode, max speed 50 MHz

/*
 * ==================================================
 * 		 APIs Supported by "MCAL GPIO DRIVER"
 * ==================================================
 */

void MCAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_PinConfig_t *PinConfig);
void MCAL_GPIO_Denit(GPIO_TypeDef *GPIOx);

uint8_t MCAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t PinNumber);
uint16_t MCAL_GPIO_ReadPort(GPIO_TypeDef *GPIOx);

void MCAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t PinNumber, uint16_t value);
void MCAL_GPIO_WritePort(GPIO_TypeDef *GPIOx, uint16_t value);

void MCAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t PinNumber);

uint8_t MCAL_GPIO_LockPin(GPIO_TypeDef *GPIOx, uint16_t PinNumber);

#endif /* INC_STM32F103X6_GPIO_DRIVER_H_ */
