/*
 * 006spi_tx_testing.c
 *
 *  Created on: May 20, 2026
 *      Author: dell
 */
/*PB14     ----> SPMISO
 * PB15     ---->MOSI
 * PB13     ---->SCLK
 * PB12     ---->NSS
 * ALT functions --S
 */
#include <string.h>
#include "stm32f407xx.h"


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
				//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
			//	GPIO_Init(&SPIPins);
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
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_EN;  //software slave management enable for NSS pin


	SPI_Init(&SPI2handle);
}



int main()
{

	char user_data[] = "Hello World";
	//this fun is used to initialize the GPIO pins to behave as SPI2pins
	SPI2_GPIOInits();

	//This fun is used to initialize the SPI2 peripheral perimeters
	SPI2_Inits();

	//This makes NSS signal internally high and avoids MODF error

		SPI_SSIConfig(SPI2,ENABLE);


	//Enable the SPI2 peripheral
	SPI_PeripheralControl(SPI2,ENABLE);

//to send the data
	SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));

	       //lets confirm SPI is not busy
		    while(SPI_GetFlagStatus(SPI2,SPI_BUSY_FLAG) );

	         //Disable the SPI2 peripheral
			 SPI_PeripheralControl(SPI2,DISABLE);

	while(1);

	return 0;
}
