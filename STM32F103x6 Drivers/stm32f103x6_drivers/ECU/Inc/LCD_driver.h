/*
 * LCD_driver.h
 *
 *  Created on: Aug 11, 2025
 *  Author: Ahmed Ezzat
 */

#ifndef LCD_DRIVER_H_
#define LCD_DRIVER_H_

//----------------------------
// Includes
//----------------------------
#include "stm32f103x6.h"
#include "stm32f103x6_gpio_driver.h"

//============================================================

//----------------------------
// Macro Declaration
//----------------------------
#define EIGHT_BIT_MODE
#define FOUR_BIT_MODE

#define LCD_CLEAR_SCREEN							(0x01)
#define LCD_RETURN_HOME             				(0x02)
#define LCD_ENTRY_MODE								(0x06)
#define LCD_ENTRY_DEC   							(0x04)
#define LCD_ENTRY_DEC_SHIFT   						(0x05)
#define LCD_ENTRY_INC_   							(0x06)
#define LCD_ENTRY_INC_SHIFT   						(0x07)
#define LCD_BEGIN_AT_FIRST_ROW						(0x80)
#define LCD_BEGIN_AT_SECOND_ROW						(0xC0)

#define LCD_DISP_ON   								(0x0C)
#define LCD_DISP_OFF   								(0x08)
#define LCD_MOVE_DISP_RIGHT       					(0x1C)
#define LCD_MOVE_DISP_LEFT   						(0x18)

#define LCD_DISP_ON_CURSOR   						(0x0E)
#define LCD_DISP_ON_CURSOR_BLINK   					(0x0F)
#define LCD_MOVE_CURSOR_RIGHT   					(0x14)
#define LCD_MOVE_CURSOR_LEFT 	  					(0x10)

#define LCD_FUNCTION_8BIT_2LINES   					(0x38)
#define LCD_FUNCTION_4BIT_2LINES   					(0x28)

#define LCD_CGRAM_START            					(0x40)
#define LCD_DDRAM_START             				(0x80)

#define LCD_DISP_ON_BLINK   						(0x0D)

#define DATA_shift 									(4) // In 8 bit mode 0 and in 4 bit mode 4

#define ROW1										(1)
#define ROW2										(2)
#define ROW3										(3)
#define ROW4										(4)

#define LCD_DIS										 0
#define LCD_EN										 1

//============================================================

//----------------------------
// Data Type Declaration
//----------------------------
typedef struct{
	GPIO_PinConfig_t rs;
	GPIO_PinConfig_t en;
	GPIO_PinConfig_t data[4];
}chr_lcd_4bit_t;

typedef struct{
	GPIO_PinConfig_t rs;
	GPIO_PinConfig_t en;
	GPIO_PinConfig_t data[8];
}chr_lcd_8bit_t;

//============================================================

//-----------------------------------------
// 		APIs Interfaces Declaration
//-----------------------------------------

// For 4-Bit Mode
void HAL_LCD_4Bit_Init(GPIO_TypeDef *data_GPIOx, chr_lcd_4bit_t *lcd);
void HAL_LCD_4Bit_Write_Command(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t cmd);
void HAL_LCD_4Bit_Write_Char(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t data);
void HAL_LCD_4Bit_Write_String(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t *str);
void HAL_LCD_4Bit_Write_Custom_Char(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t _chr[], uint8_t mem_pos);

void HAL_LCD_4Bit_Get_Char_Pos(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t data);
void HAL_LCD_4Bit_Get_String_Pos(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t *str);

// For 8-Bit Mode
//void HAL_LCD_8Bit_Init(GPIO_TypeDef *data_GPIOx, *GPIO_TypeDef command_GPIOx, chr_lcd_4bit_t *lcd);
//void HAL_LCD_8Bit_Write_Command(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t cmd);
//void HAL_LCD_8Bit_Write_Char(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t data);
//void HAL_LCD_8Bit_Write_String(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t *str);
//void HAL_LCD_8Bit_Write_Custom_Char(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t _chr[], uint8_t mem_pos);
//
//void HAL_LCD_8Bit_Get_Char_Pos(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t data);
//void HAL_LCD_8Bit_Get_String_Pos(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t *str);

void HAL_LCD_Clear_screen(void);
void HAL_LCD_Check_Busy(void);

void convert_byte_to_string(uint8_t value, uint8_t *str);
void convert_short_to_string(uint16_t value, uint8_t *str);
void convert_int_to_string(uint32_t value, uint8_t *str);

void LCD_RS_EN_INIT(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd);
#endif
