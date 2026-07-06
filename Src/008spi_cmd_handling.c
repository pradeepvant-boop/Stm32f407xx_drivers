/*
 * 008spi_cmd_handling.c
 *
 *  Created on: May 25, 2026
 *      Author: dell
 */


#include <string.h>
#include "stm32f407xx.h"

//Command Codes

#define COMMAND_LED_CTRL            0x50
#define COMMAND_SENSOR_READ         0x51
#define COMMAND_LED_READL           0x52
#define COMMAND_LED_PRINT           0x53
#define COMMAND_LED_ID_READ         0x54

#define LED_ON              1
#define LED_OFF             0

//Arduno ANALOG PINS

#define ANALOG_PIN0                 0
#define ANALOG_PIN1                 1
#define ANALOG_PIN2                 2
#define ANALOG_PIN3                 3
#define ANALOG_PIN4                 4

//arduno LED
#define LED_PIN 9

void delay(void)
{
	for(uint32_t i=0; i < 5000/2; i++);
}

/*
 * PB14 ----->  SPI2_MISO
 * PB15 ----->  SPI2_MOSI
 * PB13 ----->  SPI2_SCLK
 * PB12 ----->  SPI2_NSS
 */

void SPI2_GPIOInits(void)
{

	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx  = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_MODE_OP_TYP_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);


	//MISO  As now we are not using MISO and NSS as per the prgrm instructions

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(void)
{
	SPI_Handle_t SPI2handle;

	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode= SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;  //change it to to high and medium for testing the wave form in
	SPI2handle.SPIConfig.SPI_CPHA= SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI;  //software slave management enable for NSS pin


	SPI_Init(&SPI2handle);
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



uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == 0xF5)
	{
		//ack
		return 1;
	}
	return 0;
}



int main(void)
{

	uint8_t dummy_write = 0xff;
	uint8_t dummy_read;

  initialise_monitor_handles();

	//printf("Application is running\n");
	//this fun is used to initialize the GPIO pins to behave as SPI2pins
	SPI2_GPIOInits();

	//This fun is used to initialize the SPI2 peripheral perimeters
	SPI2_Inits();

	//This makes NSS signal internally high and avoids MODF error

		SPI_SSIConfig(SPI2,ENABLE);

		while(1)
		{

           //wait till button is pressed
			while (! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0));

			//to avoid button de-bouncing related issues 200ms of delay

			delay();

	//Enable the SPI2 peripheral
	SPI_PeripheralControl(SPI2,ENABLE);

	//1.CMD_LED_CTRL    <pin no(1)>

     uint8_t commandcode = COMMAND_LED_CTRL;
     uint8_t ackbyte;
     uint8_t args[2];

    //send command
     SPI_SendData(SPI2, &commandcode, 1);

     //do dummy read to clear off the RXNE
     SPI_ReceiveData(SPI2, &dummy_read,1);

	//send some dummy bits (1 byte) to fetch the response from the slave
	 SPI_SendData(SPI2, &dummy_write,1);

	//receive the ack
	 SPI_ReceiveData(SPI2, &ackbyte,1);

	if (SPI_VerifyResponse(ackbyte) )
	{
		args[0] = LED_PIN;
		args[1] = LED_ON;

		//send arguments
		SPI_SendData(SPI2, args,2);
	}         //end of command LED_CNTRL

	//2.CMD_sensor_Read    <analog pin no(1)>

	 //wait till button is pressed
				while (! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0));

				//to avoid button de-bouncing related issues 200ms of delay
               delay();

        commandcode = COMMAND_SENSOR_READ;

        //send command
             SPI_SendData(SPI2, &commandcode, 1);

        //do dummy read to clear off the RXNE
                  SPI_ReceiveData(SPI2, &dummy_read,1);

        //send some dummy bits (1 byte) to fetch the response from the slave
             	 SPI_SendData(SPI2, &dummy_write,1);

        //receive the ack
             	 SPI_ReceiveData(SPI2, &ackbyte,1);

     if (SPI_VerifyResponse(ackbyte) )
       {
           args[0] = ANALOG_PIN0;

       //send arguments
       SPI_SendData(SPI2, args,1);

      //do dummy read to clear off the RXNE
      SPI_ReceiveData(SPI2, &dummy_read,1);

     //insert some delaynso that slave can ready with the data
      delay();

      //send some dummy bits (1 byte) to fetch the response from the slave
       SPI_SendData(SPI2, &dummy_write,1);

      uint8_t analog_read;
      SPI_ReceiveData(SPI2,&analog_read,1);

     }

       //lets confirm SPI is not busy
		    while(SPI_GetFlagStatus(SPI2,SPI_BUSY_FLAG) )
		    {

		    }

	         //Disable the SPI2 peripheral
			 SPI_PeripheralControl(SPI2,DISABLE);

}
	return 0;
}
