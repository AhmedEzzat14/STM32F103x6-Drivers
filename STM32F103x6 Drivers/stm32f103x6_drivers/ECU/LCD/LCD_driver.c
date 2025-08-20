/*
 * LCD_driver.c
 *
 * Created on: Aug 11, 2025
 * Author: Ahmed Ezzat
 */

#include "LCD_driver.h"

/*
 * LCD_driver.c
 *
 * Created on: Aug 11, 2025
 * Author: Ahmed Ezzat
 */

#include "LCD_driver.h"

static void my_dealy(uint32_t x){
	for(uint32_t i = 0; i < x; i++){
		for(uint32_t j = 0; j < 255; j++);
	}
}

static void LCD_SEND_4Bits(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t data){
	MCAL_GPIO_WritePin(GPIOx, lcd->data[0].GPIO_PinNumber, (data >> 0) & 0x01);
	MCAL_GPIO_WritePin(GPIOx, lcd->data[1].GPIO_PinNumber, (data >> 1) & 0x01);
	MCAL_GPIO_WritePin(GPIOx, lcd->data[2].GPIO_PinNumber, (data >> 2) & 0x01);
	MCAL_GPIO_WritePin(GPIOx, lcd->data[3].GPIO_PinNumber, (data >> 3) & 0x01);
}

static void LCD_4Bits_SEND_EN_Signal(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd){
	MCAL_GPIO_WritePin(GPIOx, lcd->en.GPIO_PinNumber, LCD_EN);
	my_dealy(2);
	MCAL_GPIO_WritePin(GPIOx, lcd->en.GPIO_PinNumber, LCD_DIS);
}

//void LCD_RS_EN_INIT(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd){
//	MCAL_GPIO_Init(GPIOx, &(lcd->rs));
//	MCAL_GPIO_Init(GPIOx, &(lcd->en));
//}

void HAL_LCD_4Bit_Init(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd){
	MCAL_GPIO_Init(GPIOx, &(lcd->rs));
	MCAL_GPIO_Init(GPIOx, &(lcd->en));

	for(uint32_t i = 0; i < 4; i++){
		MCAL_GPIO_Init(GPIOx, &(lcd->data[i]));
	}

	my_dealy(20);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_FUNCTION_4BIT_2LINES);

	my_dealy(5);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_FUNCTION_4BIT_2LINES);

	my_dealy(150);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_FUNCTION_4BIT_2LINES);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_CLEAR_SCREEN);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_RETURN_HOME);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_ENTRY_MODE);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_DISP_ON);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_FUNCTION_4BIT_2LINES);
	HAL_LCD_4Bit_Write_Command(GPIOx, lcd, LCD_DDRAM_START);
}

void HAL_LCD_4Bit_Write_Command(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t cmd){
	MCAL_GPIO_WritePin(GPIOA, lcd->rs.GPIO_PinNumber, 0);
	LCD_SEND_4Bits(GPIOx, lcd, (cmd >> 4));
	LCD_4Bits_SEND_EN_Signal(GPIOx, lcd);
	LCD_SEND_4Bits(GPIOx, lcd, cmd);
	LCD_4Bits_SEND_EN_Signal(GPIOx, lcd);
}

void HAL_LCD_4Bit_Write_Char(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t data){
	MCAL_GPIO_WritePin(GPIOx, lcd->rs.GPIO_PinNumber, 1);
	LCD_SEND_4Bits(GPIOx, lcd, (data >> 4));
	LCD_4Bits_SEND_EN_Signal(GPIOx, lcd);
	LCD_SEND_4Bits(GPIOx, lcd, data);
	LCD_4Bits_SEND_EN_Signal(GPIOx, lcd);
}

//void HAL_LCD_4Bit_Write_String(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t *str){
//
//}
//
//void HAL_LCD_4Bit_Write_Custom_Char(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t _chr[], uint8_t mem_pos){
//
//}
//
//void HAL_LCD_4Bit_Get_Char_Pos(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t data){
//
//}
//
//void HAL_LCD_4Bit_Get_String_Pos(GPIO_TypeDef *GPIOx, chr_lcd_4bit_t *lcd, uint8_t row, uint8_t col, uint8_t *str){
//
//}
//
//
//// For 8-Bit Mode
//void HAL_LCD_8Bit_Init(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd)void ECU_LCD_8Bit_Init(GPIO_TypeDef *data_GPIOx, *GPIO_TypeDef command_GPIOx, chr_lcd_4bit_t *lcd)
//}
//
//void HAL_LCD_8Bit_Write_Command(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t cmd){
//
//}
//
//void HAL_LCD_8Bit_Write_Char(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t data){
//
//}
//
//void HAL_LCD_8Bit_Write_String(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t *str){
//
//}
//
//void HAL_LCD_8Bit_Write_Custom_Char(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t _chr[], uint8_t mem_pos){
//
//}
//
//void HAL_LCD_8Bit_Get_Char_Pos(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t data){
//
//}
//
//void HAL_LCD_8Bit_Get_String_Pos(GPIO_TypeDef *GPIOx, chr_lcd_8bit_t *lcd, uint8_t row, uint8_t col, uint8_t *str){
//
//}
//
//
//void HAL_LCD_Clear_screen(void){
//
//}
//
//void HAL_LCD_Check_Busy(void){
//
//}
//
//void convert_byte_to_string(uint8_t value, uint8_t *str){
//
//}
//
//void convert_short_to_string(uint16_t value, uint8_t *str){
//
//}
//
//void convert_int_to_string(uint32_t value, uint8_t *str){
//
//}


