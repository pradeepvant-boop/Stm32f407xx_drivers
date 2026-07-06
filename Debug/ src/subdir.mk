################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../\ src/main.c 

OBJS += \
./\ src/main.o 

C_DEPS += \
./\ src/main.d 


# Each subdirectory must supply rules for building sources it contributes
\ src/main.o: ../\ src/main.c \ src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F407G_DISC1 -DSTM32F4 -DSTM32F407VGTx -c -I"C:/Users/dell/OneDrive/Desktop/MCU/prjct/Stm32f407xx_drivers/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF" src/main.d" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean--20-src

clean--20-src:
	-$(RM) ./\ src/main.cyclo ./\ src/main.d ./\ src/main.o ./\ src/main.su

.PHONY: clean--20-src

