/*
 * stm32f103x6_EXTI_driver.c
 *
 *  Created on: Aug 10, 2025
 *  Author: Ahmed Ezzat
 */


#include "stm32f103x6_RCC_driver.h"

//=========================================================================

//-------------------------------
// Generic Variables
//-------------------------------

// Bits 10:8 PPRE1: APB low-speed prescaler (APB1)
// Set and cleared by software to control the division factor of the APB low-speed clock
// (PCLK1).
// Warning: the software has to set correctly these bits to not exceed 36 MHz on this domain.
// 0xx: HCLK not divided
// 100: HCLK divided by 2
// 101: HCLK divided by 4
// 110: HCLK divided by 8
// 111: HCLK divided by 16
const uint8_t APBPrescTable[8U] = {0, 0, 0, 0, 1, 2, 3, 4};


// Bits 7:4HPRE: AHB prescaler
// Set and cleared by software to control the division factor of the AHB clock.
// 0xxx: SYSCLK not divided
// 1000: SYSCLK divided by 2
// 1001: SYSCLK divided by 4
// 1010: SYSCLK divided by 8
// 1011: SYSCLK divided by 16
// 1100: SYSCLK divided by 64
// 1101: SYSCLK divided by 128
// 1110: SYSCLK divided by 256
// 1111: SYSCLK divided by 512
// Note: The prefetch buffer must be
const uint8_t AHBPrescTable[16U] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

//=========================================================================

/*
 * ========================================================================
 * 				 APIs Supported by "MCAL EXTI GPIO DRIVER"
 * ========================================================================
 */
uint32_t MCAL_RCC_GetSYS_CLKFreq(void){
	// Bits 3:2 SWS: System clock switch status
	// Set and cleared by hardware to indicate which clock source is used as system clock.
	//	00: HSI oscillator used as system clock
	//	01: HSE oscillator used as system clock
	//	10: PLL used as system clock
	//	11: not applicable
	switch((RCC->CFGR >> 2) & 0xb11){
		case 0: return HSI_RC_CLK; break;
		case 1: /* To do */ return HSE_CLK; break;
		case 2: /* To do */ return /* PLL */; break;
	}
	return 0;
}

uint32_t MCAL_RCC_GetHCLKFreq(void){
	return ((MCAL_RCC_GetSYS_CLKFreq()) >> AHBPrescTable[(RCC->CFGR >> 4) & 0xb111]);
}

uint32_t MCAL_RCC_GetPCLK1Freq(void){
	// Bits 10:8 PPRE1: APB low-speed prescaler (APB1)
	return ((MCAL_RCC_GetHCLKFreq()) >> APBPrescTable[(RCC->CFGR >> 8) & 0xb111]);
}

uint32_t MCAL_RCC_GetPCLK2Freq(void){
	// Bits 13:11 PPRE2: APB low-speed prescaler (APB2)
	return ((MCAL_RCC_GetHCLKFreq()) >> APBPrescTable[(RCC->CFGR >> 11) & 0xb111]);
}
