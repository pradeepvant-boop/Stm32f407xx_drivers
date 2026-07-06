/*
 * stm32f407xx_spi_driver.c
 *
 *  Created on: May 19, 2026
 *      Author: dell
 */


#include "stm32f407xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);





void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi )
{
	if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
			   SPI1_PCLK_EN();
			}else if (pSPIx == SPI2)
		    {
				SPI2_PCLK_EN();
		    }else if (pSPIx == SPI3)
		    {
		    	SPI3_PCLK_EN();
		    }
	}
		else
		{
//disable
		}
}


void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	//peripheral clock enable
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	//first configure the SPI_CR1 register

	uint32_t tempreg = 0;

	//1.configure the device mode

	tempreg |= pSPIHandle -> SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR ;

	//2. configure the bus

	if(pSPIHandle -> SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		//bit mode should be cleared

		tempreg &= ~(1 << 15);
	} else if(pSPIHandle -> SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		//bit mode should be set

		tempreg |= (1 << 15);
	} else if(pSPIHandle -> SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		//bit mode should be cleared

		tempreg &= ~(1 << 15);
	} else if(pSPIHandle -> SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		//bit mode should be cleared
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);

		//RXONLY bit must be set

		tempreg |= (1 << SPI_CR1_RXONLY);
	}

	//3. configure the spi serial clock speed (baud rate)

	tempreg |= pSPIHandle -> SPIConfig.SPI_SclkSpeed << SPI_CR1_BR;

	//4. configure the DFF

	tempreg |= pSPIHandle -> SPIConfig.SPI_DFF << SPI_CR1_DFF ;


	//5. configure the CPOL

	tempreg |= pSPIHandle -> SPIConfig.SPI_CPOL << SPI_CR1_CPOL;

	//6. configure the CPAH

	tempreg |= pSPIHandle -> SPIConfig.SPI_CPHA << SPI_CR1_CPHA ;


	pSPIHandle -> pSPIx->CR1 = tempreg;

}


void SPI_DeInit(SPI_RegDef_t *pSPIx)
{


}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx,uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}



//this is Blocking call
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
while(Len > 0)
{
	//1.wait until TXE is set
	while(SPI_GetFlagStatus(pSPIx,SPI_TXE_FLAG) == FLAG_RESET);

	//2.Check the DFF bit in CR1
	if((pSPIx -> CR1 & (1 << SPI_CR1_DFF)))
	{
		//16 bit dff
		//load the data into the DR
		pSPIx->DR = *((uint16_t*)pTxBuffer);
		Len--;
		Len--;
		(uint16_t*)pTxBuffer++;
	}else
	{
		//8 bit DFF
		pSPIx->DR = *pTxBuffer;
		Len--;
		pTxBuffer++;
	}
}


}



void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)

{
	while(Len > 0)
	{
		//1.wait until RXNE is set
		while(SPI_GetFlagStatus(pSPIx,SPI_RXNE_FLAG) == FLAG_RESET);

		//2.Check the DFF bit in CR1
		if((pSPIx -> CR1 & (1 << SPI_CR1_DFF)))
		{
			//16 bit dff
			//load the data into the DR
		 *((uint16_t*)pRxBuffer) = pSPIx -> DR;
			Len--;
			Len--;
			(uint16_t*)pRxBuffer++;
		}else
		{
			//8 bit DFF
			*(pRxBuffer) = *pRxBuffer;
			Len--;
			pRxBuffer++;
		}
	}


}


void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnOrDi)
{
if(EnOrDi == ENABLE)
{
	pSPIx->CR1 |=  (1 << SPI_CR1_SPE);
}else
{
	pSPIx->CR1 &=  ~(1 << SPI_CR1_SPE);
}

}

void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnOrDi)
{
if(EnOrDi == ENABLE)
{
	pSPIx->CR1 |=  (1 << SPI_CR1_SSI);
}else
{
	pSPIx->CR1 &=  ~(1 << SPI_CR1_SSI);
}

}


void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnOrDi)
{
if(EnOrDi == ENABLE)
{
	pSPIx->CR2 |=  (1 << SPI_CR2_SSOE);
}else
{
	pSPIx->CR2 &=  ~(1 << SPI_CR2_SSOE);
}

}

void SPI_IRQInteruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(IRQNumber <= 31)                 // IRQ Number
		{
			//Program ISER0 register
		 *NVIC_ISER0 |= (1 << IRQNumber );

		}else if(IRQNumber > 31 && IRQNumber < 64)
		{
			//Program ISER1 register
		*NVIC_ISER1 |= (1 << IRQNumber % 32 );
		}else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			//Program ISER2 register  //64 to 95
			*NVIC_ISER2 |= (1 << IRQNumber % 64 );
		}
	}else
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ICER0 |= (1 << IRQNumber );
		}else if(IRQNumber > 31 && IRQNumber < 64)
		{
			*NVIC_ICER1 |= (1 << IRQNumber % 32 );

		}else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			*NVIC_ICER2 |= (1 << IRQNumber % 64 );
		}
	}
}

/**********************************************************************************************
 *  @fn                     -  GPIO_IRQ
 *
 *  @brief                  -   It Enables or Disables peripheral clock for given GPIO port
 *
 *  @param[in]              - base address of gpio peripheral
 *  @param[in]              - Enale or Disable Macros
 *
 *
 *  @param[in]
 *
 *
 *  @return
 *
 *  @Note
 **********************************************************************************************/

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	//Find out IPR registers
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED );

	*(NVIC_PR_BASE_ADDR + iprx ) |= (IRQPriority << shift_amount ); //pending registers - PR
}




uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len)
{
    uint8_t state = pSPIHandle->TxState;

    if(state != SPI_BUSY_IN_TX)
      {
	//1.save the tx buffer address and Len information in some global variable
	pSPIHandle -> pTxBuffer = pTxBuffer;
	pSPIHandle-> TxLen = Len;

	//2. make the spi status as busy in transmission so that
	//no other code can take over same SPIperipheral
	pSPIHandle -> TxState = SPI_BUSY_IN_TX;
	//3.Enable the TxEIE control bit to get interrupt whenever TXE Flag is set in SR
	pSPIHandle ->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE );

	//4.Data transmission will be handled by ISR code
}
return state;

}


uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	 uint8_t state = pSPIHandle->RxState;

	    if(state != SPI_BUSY_IN_RX)
	      {
		//1.save the tx buffer address and Len information in some global variable
		pSPIHandle -> pRxBuffer = pRxBuffer;
		pSPIHandle-> RxLen = Len;

		//2. make the spi status as busy in transmission so that
		//no other code can take over same SPIperipheral
		pSPIHandle -> RxState = SPI_BUSY_IN_RX;

		//3.Enable the RxEIE control bit to get interrupt whenever TXE Flag is set in SR
		pSPIHandle ->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE );


		//4.Data transmission will be handled by ISR code
	}
	    return state;

}



void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
uint8_t temp1, temp2;
//let check for TXE
temp1 = pHandle -> pSPIx->SR & (1 << SPI_SR_TXE);
temp2 = pHandle -> pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

if(temp1 && temp2)
{
	//handle TXE
	spi_txe_interrupt_handle(pHandle);
}

//check for RXNE

temp1 = pHandle -> pSPIx->SR & (1 << SPI_SR_RXNE);
temp2 = pHandle -> pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

if(temp1 && temp2)
{
	//handle TXE
	spi_rxne_interrupt_handle(pHandle);
}

//check for ovr and err

temp1 = pHandle -> pSPIx->SR & (1 << SPI_SR_OVR);
temp2 = pHandle -> pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

if(temp1 && temp2)
{
	//handle ovr and err
	spi_ovr_err_interrupt_handle(pHandle);
}

}

//some helper function implimentation
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	//Check the DFF bit in CR1
		if(pSPIHandle->pSPIx -> CR1 & (1 << SPI_CR1_DFF))
		{
			//16 bit dff
			//load the data into the DR
			pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
			pSPIHandle->TxLen--;
			pSPIHandle->TxLen--;
			(uint16_t*)pSPIHandle->pTxBuffer++;
		}else
		{
			//8 bit DFF
			pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
			pSPIHandle->TxLen--;
			pSPIHandle->pTxBuffer++;
		}

		if(! pSPIHandle->TxLen)
		{
			//Tx Len isbzero,so close the spi Transsioson and inform the application that
			//tx is over.

			//this prevents interrupt from setting up of TXE flag
			SPI_CloseTransmission(pSPIHandle);
			SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
		}

}

static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	//do rxne as per the dff
	if(pSPIHandle->pSPIx -> CR1 & (1 << 11))
			{
				//16 bit dff
				*((uint16_t*)pSPIHandle->pRxBuffer)= (uint16_t)pSPIHandle->pSPIx->DR;
				pSPIHandle->RxLen-= 2;
				pSPIHandle->pRxBuffer--;
				pSPIHandle->pRxBuffer--;

			}else
			{
				//8 bit DFF
				*(pSPIHandle->pRxBuffer)= (uint8_t)pSPIHandle->pSPIx->DR;
				pSPIHandle->RxLen--;
				pSPIHandle->pRxBuffer--;
			}

			if(! pSPIHandle->RxLen)
			{
				//reception is complete

                SPI_CloseReception(pSPIHandle);
				SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
			}


}

static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp;
	//clear the ovr flag
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void) temp;
	//2.inform the application
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);

}


void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx -> CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;

}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx -> CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void) temp;
}

__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv)
{
	//this is a weak implimentation.the application may override this
}





