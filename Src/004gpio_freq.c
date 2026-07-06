/*
 * 002led_button.c
 *
 *  Created on: May 11, 2026
 *      Author: dell
 */

#include "stm32f407xx.h"


#define HIGH 1
#define LOW 0
#define BTN_PRESSED LOW


int main(void)
{
	GPIO_Handle_t GpioLed;

	//this is LED gpio configuration
	GpioLed.pGPIOx = GPIOA;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_MODE_OP_TYP_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_PeriClockControl(GPIOD,ENABLE);

	GPIO_Init(&GpioLed);

	while(1)
	{
		GPIO_ToggleOutputPin(GPIOA,GPIO_PIN_NO_8);
	}
	return 0;
}


