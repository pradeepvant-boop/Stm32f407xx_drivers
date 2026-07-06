/*
 * 012i2c_master_rx_testingIT.c
 *
 *  Created on: Jun 22, 2026
 *      Author: dell
 */

#include <stdio.h>
#include <string.h>
#include "stm32f407xx.h"

extern void initialise_monitor_handles();

//Flag variable
uint8_t rxComplt = RESET;

#define SLAVE_ADDR    0x68
void delay(void)
{
	for(uint32_t i =0; i < 500000/2; i++);
}

I2C_Handle_t I2C1Handle;

//receive data
uint8_t rcv_buf[32];


/*
 * PB6 -> SCL
 * PB9 -> SDA
 */

void I2C1_GPIOInits(void)
{
   GPIO_Handle_t I2CPins;

   I2CPins.pGPIOx = GPIOB;
   I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
   I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_MODE_OP_TYP_OD;
   I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
   I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
   I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

   //SCL  pin details
   I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
   GPIO_Init(&I2CPins);

   //SDA
      I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
      GPIO_Init(&I2CPins);


}

void I2C1_Inits(void)
{
   I2C1Handle.pI2Cx = I2C1;
   I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
   I2C1Handle.I2C_Config.I2C_DeviceAddress = SLAVE_ADDR;
   I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
   I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

   I2C_Init(&I2C1Handle);


}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;
		//this is btn gpio configuration
		GPIOBtn.pGPIOx = GPIOA;
		GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
		GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
		GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
		GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_NO_PUPD;

		GPIO_Init(&GPIOBtn);

  //this is LED gpio configuration

   GPIO_Handle_t GpioLed;
   GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed =  GPIO_SPEED_LOW;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_MODE_OP_TYP_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_PeriClockControl(GPIOD,ENABLE);

	GPIO_Init(&GpioLed);

}


int main(void)
{
	uint8_t commandcode;
	uint8_t len;

	initialise_monitor_handles();
	printf("Application is running");

	GPIO_ButtonInit();

	//i2c pin inits
    I2C1_GPIOInits();

    //i2c peripheral configuration
    I2C1_Inits();

    //I2C irq Configuration
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV,ENABLE);
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER,ENABLE);

    //enable the i2c peripheral
    I2C_PeripheralControl(I2C1,ENABLE);

    //ack bit is made 1 after PE is 1
    I2C_ManageAcking(I2C1,I2C_ACK_ENABLE);

    while(1)
    {

        //wait till button is pressed
    	while (! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0))
    	{

    	};

    	//to avoid button de-bouncing related issues 200ms of delay
         delay();

         commandcode = 0x51;
          while( I2C_MasterSendDataIT(&I2C1Handle,&commandcode,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY); //send data

          while(I2C_MasterReceiveDataIT(&I2C1Handle,&len,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);      //Receive data

         commandcode = 0x52;
         while( I2C_MasterSendDataIT(&I2C1Handle,&commandcode,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);

         while(I2C_MasterReceiveDataIT(&I2C1Handle,rcv_buf,len,SLAVE_ADDR,I2C_DISABLE_SR) != I2C_READY); //Receive data
         rxComplt = RESET;

         while(rxComplt != SET);

         rcv_buf[len+1] = '\0';
         printf("Data: %s",rcv_buf);

         rxComplt = RESET;
     }
}

void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
	if(AppEv == I2C_EV_TX_CMPLT)
	{
		printf("Tx is completed\n");
	}else if(AppEv == I2C_EV_RX_CMPLT)
	{
		printf("Rx is completed\n");
		 rxComplt = SET;
	}else if(AppEv == I2C_ERROR_AF)
	{
		printf("Error: Ack Failure\n");
		//in master ack failure happens when slave fails to send ack for the byte
		//send from the master.
		I2C_CloseSendData(pI2CHandle);

		//generate the stop condition to releaser the bus
		I2C_GenerateStopCondition(I2C1);

		//hang in infinite loop
		while(1);


	}
}
