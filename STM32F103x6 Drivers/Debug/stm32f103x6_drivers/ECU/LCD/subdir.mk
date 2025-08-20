################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../stm32f103x6_drivers/ECU/LCD/LCD_driver.c 

OBJS += \
./stm32f103x6_drivers/ECU/LCD/LCD_driver.o 

C_DEPS += \
./stm32f103x6_drivers/ECU/LCD/LCD_driver.d 


# Each subdirectory must supply rules for building sources it contributes
stm32f103x6_drivers/ECU/LCD/%.o stm32f103x6_drivers/ECU/LCD/%.su stm32f103x6_drivers/ECU/LCD/%.cyclo: ../stm32f103x6_drivers/ECU/LCD/%.c stm32f103x6_drivers/ECU/LCD/subdir.mk
	arm-none-eabi-gcc -gdwarf-2 "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F1 -DSTM32F103C6Tx -c -I../Inc -I"D:/Electric Programs/Embeded Systems/LearnInDepth/Drivers/stm32f103x6_drivers/ECU/Inc" -I"D:/Electric Programs/Embeded Systems/LearnInDepth/Drivers/stm32f103x6_drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-stm32f103x6_drivers-2f-ECU-2f-LCD

clean-stm32f103x6_drivers-2f-ECU-2f-LCD:
	-$(RM) ./stm32f103x6_drivers/ECU/LCD/LCD_driver.cyclo ./stm32f103x6_drivers/ECU/LCD/LCD_driver.d ./stm32f103x6_drivers/ECU/LCD/LCD_driver.o ./stm32f103x6_drivers/ECU/LCD/LCD_driver.su

.PHONY: clean-stm32f103x6_drivers-2f-ECU-2f-LCD

