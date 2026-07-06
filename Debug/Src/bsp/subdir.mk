################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/bsp/ds1307.c \
../Src/bsp/lcd.c 

OBJS += \
./Src/bsp/ds1307.o \
./Src/bsp/lcd.o 

C_DEPS += \
./Src/bsp/ds1307.d \
./Src/bsp/lcd.d 


# Each subdirectory must supply rules for building sources it contributes
Src/bsp/%.o Src/bsp/%.su Src/bsp/%.cyclo: ../Src/bsp/%.c Src/bsp/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F407G_DISC1 -DSTM32F4 -DSTM32F407VGTx -c -I"C:/Users/dell/OneDrive/Desktop/MCU/prjct/Stm32f407xx_drivers/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-bsp

clean-Src-2f-bsp:
	-$(RM) ./Src/bsp/ds1307.cyclo ./Src/bsp/ds1307.d ./Src/bsp/ds1307.o ./Src/bsp/ds1307.su ./Src/bsp/lcd.cyclo ./Src/bsp/lcd.d ./Src/bsp/lcd.o ./Src/bsp/lcd.su

.PHONY: clean-Src-2f-bsp

