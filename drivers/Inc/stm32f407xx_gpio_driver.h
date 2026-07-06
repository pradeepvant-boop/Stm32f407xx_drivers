/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: May 8, 2026
 *      Author: dell
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;               /*!< possible values from @GPIO_PIN_MODES >*/
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFunMode;

} GPIO_PinConfig_t;

typedef struct
{
	GPIO_RegDef_t *pGPIOx;     // it holds the base addr of GPIO port to which the pin belongs
	GPIO_PinConfig_t GPIO_PinConfig; // it holds GPIO pin config settings
}GPIO_Handle_t;

/* @GPIO_PIN_NUMBERS
 *  GPIO pin numbers macros
 */

#define GPIO_PIN_NO_0            0
#define GPIO_PIN_NO_1            1
#define GPIO_PIN_NO_2            2
#define GPIO_PIN_NO_3            3
#define GPIO_PIN_NO_4            4
#define GPIO_PIN_NO_5            5
#define GPIO_PIN_NO_6            6
#define GPIO_PIN_NO_7            7
#define GPIO_PIN_NO_8            8
#define GPIO_PIN_NO_9            9
#define GPIO_PIN_NO_10           10
#define GPIO_PIN_NO_11           11
#define GPIO_PIN_NO_12           12
#define GPIO_PIN_NO_13           13
#define GPIO_PIN_NO_14           14
#define GPIO_PIN_NO_15           15

/* @GPIO_PIN_MODES
 *  GPIO pin possible mode macros
 */
#define GPIO_MODE_IN        0   //non interuptinput
#define GPIO_MODE_OUT       1   //non interupt output
#define GPIO_MODE_ALTFN     2   //non interupt alternatefun
#define GPIO_MODE_ANALOG    3   //non interupt analog
#define GPIO_MODE_IT_FT     4   //interupt falling edge
#define GPIO_MODE_IT_RT     5   //interupt raising
#define GPIO_MODE_IT_RFT    6   //interupt raisung and falling

/*
 *  GPIO pin possible output mode macros
 */
#define GPIO_MODE_OP_TYP_PP        0   //pushpull
#define GPIO_MODE_OP_TYP_OD        1   //open drain

/*
 *  GPIO pin possible output mode macros
 */

#define GPIO_SPEED_LOW             0
#define GPIO_SPEED_MEDIUM          1
#define GPIO_SPEED_FAST            2
#define GPIO_SPEED_HIGH            3

/*
 *  GPIO pin pullup and pulldown mode macros
 */

#define GPIO_NO_PUPD               0
#define GPIO_PIN_PU                1
#define GPIO_PIN_PD                2



/*****************************************************************************
  API's Supported by this Driver
 **************************************************************************
 */

//peripheral clock setup
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi );

//enable or disable

//init and deinit
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

//data read and write
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx );
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value); //value-pin to set or reset
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

//IRQ configuration and handling
void GPIO_IRQInteruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);




#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
