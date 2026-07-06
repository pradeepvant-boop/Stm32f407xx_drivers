/*
 * 007spi_txonly_arduino.c
 *
 *  Created on: May 22, 2026
 *      Author: dell
 */

#include <string.h>
#include "stm32f407xx.h"

void delay(void)
{
	for(uint32_t i = 0; i < 5000/2; i++);
}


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

			//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
			//GPIO_Init(&SPIPins);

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
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;  //change it to to high and medium for testing the wave form in
	SPI2handle.SPIConfig.SPI_CPHA= SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI;  //Hardware slave management enable for NSS pin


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

	}



int main()
{

	char user_data[] = "Hello World";

	//this fun is used to initialize the GPIO pins to behave as SPI2pins
	SPI2_GPIOInits();

	//This fun is used to initialize the SPI2 peripheral perimeters
	SPI2_Inits();

	/*
	 * making SSOE 1 does NSS output enable
	 * the NSS pin is automatically managed by the hardware
	 * i.e. when SPE =1, NSS will be pulled to low
	 * and NSS pin will be high when SPE = 0
	 */


	SPI_SSOEConfig(SPI2,ENABLE);

	while(1)
	{
	   while( ! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0) );


	  //Enable the SPI2 peripheral
	   SPI_PeripheralControl(SPI2,ENABLE);

	   //first send length info
	   uint8_t dataLen = strlen(user_data);
	   SPI_SendData(SPI2,&dataLen, 1);

       //to send the data
	    SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));

	     //lets confirm SPI is not busy
	    while(SPI_GetFlagStatus(SPI2,SPI_BUSY_FLAG) )
	    {
	    	//wait until  spi is not busy
	    }


         //Disable the SPI2 peripheral
		 SPI_PeripheralControl(SPI2,DISABLE);

	}

	return 0;
}

