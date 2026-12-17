################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/ILI9341/fonts.c \
../Drivers/ILI9341/ili9341.c 

OBJS += \
./Drivers/ILI9341/fonts.o \
./Drivers/ILI9341/ili9341.o 

C_DEPS += \
./Drivers/ILI9341/fonts.d \
./Drivers/ILI9341/ili9341.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/ILI9341/%.o Drivers/ILI9341/%.su Drivers/ILI9341/%.cyclo: ../Drivers/ILI9341/%.c Drivers/ILI9341/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G070xx -c -I../Core/Inc -I"C:/Users/upaa2/STM32CubeIDE/workspace_1.18.0/ArcMod1.0/Drivers/ILI9341" -I../Drivers/STM32G0xx_HAL_Driver/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G0xx/Include -I../Drivers/CMSIS/Include -Ofast -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-ILI9341

clean-Drivers-2f-ILI9341:
	-$(RM) ./Drivers/ILI9341/fonts.cyclo ./Drivers/ILI9341/fonts.d ./Drivers/ILI9341/fonts.o ./Drivers/ILI9341/fonts.su ./Drivers/ILI9341/ili9341.cyclo ./Drivers/ILI9341/ili9341.d ./Drivers/ILI9341/ili9341.o ./Drivers/ILI9341/ili9341.su

.PHONY: clean-Drivers-2f-ILI9341

