/*
 * main.c
 *
 *  Created on: May 18, 2026
 *      Author: dell
 */


#include "stm32f407xx.h"

int main()
{
	return 0;
}

void EXTI0_IRQHandler(void)
{
	//handle the interrupt
	GPIO_IRQHandling(0);
}
