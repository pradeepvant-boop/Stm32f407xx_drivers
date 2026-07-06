/*
 * Stm32f407xx_i2c_driver.c
 *
 *  Created on: Jun 5, 2026
 *      Author: dell
 */

#include "Stm32f407xx_i2c_driver.h"

uint16_t AHB_PreScaler[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_PreScaler[4] = {2,4,8,16};

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);


static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr &= ~(1);  //slaveAddr is Slave Address +  r/w bit=0
    pI2Cx->DR = SlaveAddr;
}

static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr |= 1;  //slaveAddr is Slave Address +  r/w bit=1
    pI2Cx->DR = SlaveAddr;
}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummy_read;
	//check for device
	if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
	{
		//device is in master mode
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			if(pI2CHandle->RxSize == 1)
			{
				//first disable the ack
				I2C_ManageAcking(pI2CHandle->pI2Cx,DISABLE);

				//clear the ADDR flag (read SR1, read SR2)
				dummy_read = pI2CHandle->pI2Cx->SR1;
				dummy_read = pI2CHandle->pI2Cx->SR2;
				(void)dummy_read;


			}
		}else
		{
			//clear the ADDR flag (read SR1, read SR2)
			dummy_read = pI2CHandle->pI2Cx->SR1;
			dummy_read = pI2CHandle->pI2Cx->SR2;
			(void)dummy_read;
		}
	}else
	{
		//device is in slave mode
		//clear the ADDR flag (read SR1, read SR2)
		dummy_read = pI2CHandle->pI2Cx->SR1;
		dummy_read = pI2CHandle->pI2Cx->SR2;
		(void)dummy_read;
	}
}


void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}else
	{
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITERREN);
	}
}


void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi )
{
	if(EnorDi == ENABLE)
		{
			  pI2Cx->CR1 |= (1 << I2C_CR1_PE);
			  //pI2CBaseAddress ->CR1 |= I2C_CR1_PE_Bit_Mask;
			}else
		    {
				pI2Cx->CR2 &= ~(1 << 0);
		    }

}


void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi )
{
	if(EnorDi == ENABLE)
		{
		   if(pI2Cx == I2C1)
		   {
			   I2C1_PCLK_EN();
		   }else if(pI2Cx == I2C2)
		   {
			   I2C2_PCLK_EN();
		   }else if(pI2Cx == I2C3)
		   {
			   I2C3_PCLK_EN();
		   }
		}
	else
	{

	}

}

uint32_t RCC_GetPLLOutputClock()
{
	//not implementing because we are not using pll in this
return 0;

}


uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1,SystemClk;
	uint8_t clksrc, temp,ahbp,apb1p;
	clksrc = ((RCC->CFGR >> 2) & 0x3);

	if(clksrc == 0)
	{
		SystemClk = 16000000;
	}else if(clksrc == 1)
	{
		SystemClk = 8000000;
	}else if(clksrc == 2)
	{
		SystemClk = RCC_GetPLLOutputClock();
	}

	temp = ((RCC->CFGR >> 4) & 0xF);

	if(temp < 8)
	{
		ahbp = 1;
	}else
	{
		ahbp = AHB_PreScaler[temp-8];
	}


	//apb1
	temp = ((RCC->CFGR >> 10) & 0x7);

		if(temp < 4)
		{
			apb1p = 1;
		}else
		{
			ahbp = APB1_PreScaler[temp-4];
		}

		pclk1 = (SystemClk / ahbp) / apb1p;


	return pclk1;
}


void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;

	//enable the Clock for the I2Cx peripheral
	I2C_PeriClockControl(pI2CHandle->pI2Cx,ENABLE);

	//ack control bit
	tempreg |= pI2CHandle->I2C_Config.I2C_ACKControl << 10;
	pI2CHandle->pI2Cx->CR1 = tempreg;

	//configure the frequency field of CR2
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Value() / 1000000U ;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	//program the device own address
	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1 << 14);
	pI2CHandle->pI2Cx->CR1 = tempreg;

	//ccr calculations
	uint16_t ccr_value = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		//standard mode
		ccr_value = (RCC_GetPCLK1Value() / (2 * pI2CHandle ->I2C_Config.I2C_SCLSpeed));
		tempreg |= (ccr_value & 0xFFF);
	}else
	{
		//fast mode
		tempreg |= (1 << 15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = (RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}else
		{
			ccr_value = (RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		tempreg |= (ccr_value & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR = tempreg;

	//Trise Configuration
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
		{
			//standard mode
			tempreg |= (RCC_GetPCLK1Value() / 1000000U) + 1 ;
		}else
		{
			//fast mode
			tempreg |= ((RCC_GetPCLK1Value() * 300) / 1000000U) + 1;
	    }
	pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);

}


void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{

}



uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx,uint32_t FlagName)
{
	if(pI2Cx->SR1 & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}


void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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

void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
{
	//1. first lets find out the ipr register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber %4;

	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	*( NVIC_PR_BASE_ADDR + iprx ) |= (IRQPriority << shift_amount);
}



void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	//1.Generate the start condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.configure the start generation is completed by checking the SB flag in the sr1
	//Note: Until SB is cleared scl will be started(pulled to low)
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//3.send the addr of the slave with r/rw bit set to w(0) (total 8bits)

	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,SlaveAddr);

    //4.confirm the addr phase is completed by checking the addr flag in the SR1
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR));

	//5.clear the Addr flag according to its software sequence
	//Note: until addr is cleared scl will stretched(pulled to low)
	I2C_ClearADDRFlag(pI2CHandle);

	//6.send the data until length becomes zero
	while(Len > 0)
	{
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE)); //wait till TXE is set
		pI2CHandle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		Len--;

	}

	//7.when Len becomes zero wait for TxE=1 and BTF=1 before Generating the stop condition
	// Note: TXE=1, BTF=1,means that both sr and Dr is empty and next transisssion should begin
	// when BTF=1 SCL will be stretched(pulled to Low)

	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE) );

	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_BTF) );

	//8.Generate stop condition and master meed not to wait for the completion of stop condition.
	//Note: Generating stop automatically clears the BTF

  if(Sr == I2C_DISABLE_SR)
	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);


	}


void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint8_t Len, uint8_t SLAVEADDR,uint8_t Sr)
{
	//1.Generate the Start Condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.confirm that the start condi is completed by checking the SB flag in the SR1
	//Note- until SB is cleared SCL will be stetched(pulled to low)
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//3.send the address of the slave with r/rw bit set
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,SLAVEADDR);

	//4.wait until address phase is completed by checking the Addr flag in the SR!
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR));

	//proccedure to read only 1 byte from slave
	if(Len == 1)
	{
		//Disable Acking
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);



		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//wait until RXNE become 1
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE))

		//generate Stop condition
		 if(Sr == I2C_DISABLE_SR)
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		//read data into buffer
		*pRxBuffer = pI2CHandle->pI2Cx->DR;


	}

	if(Len > 1)
	{
		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//read the data until Len becomes zero
		for(uint32_t i =Len; i>0; i--)
		{
			//wait until RXNE becomes 1
			while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));

			if(i == 2) //if last 2 bytes are remaining
			{
			   //Disable Acking
			   I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);

				//generate Stop condition
			   if(Sr == I2C_DISABLE_SR)
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}

			//read the data from data register in in to buffer
			*pRxBuffer = pI2CHandle->pI2Cx->DR;

			//increment the buffer address
			pRxBuffer++;

		}
	}

	//re-enable Acking
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
	 I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_ENABLE);
	}


}

void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
	if(EnOrDi == I2C_ACK_ENABLE)
	{
		//enable the ack
		pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}else
	{
		//disable the ack
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}


uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX) )
	{
        pI2CHandle->pTxBuffer = pTxBuffer;
        pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		 //implement code to generate start condition
		 I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		 //implement code to enable the ItBuffer control bit
		 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

		 //implement code to enable the ITEvent control bit
		 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

		 //implement code to enable the ITERRENABLE control bit
		 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

		if((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX) )
		{
	        pI2CHandle->pRxBuffer = pRxBuffer;
	        pI2CHandle->RxLen = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
			 pI2CHandle->DevAddr = SlaveAddr;
			 pI2CHandle->Sr = Sr;

			 //implement code to generate start condition
			 I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

			 //implement code to enable the ItBuffer control bit
			 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

			 //implement code to enable the ITEvent control bit
			 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

			 //implement code to enable the ITERRENABLE control bit
			 pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
		}

		return busystate;
}

static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->TxLen > 0)
		{
		  //1.Load the data in DR
			pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

			//2.decrement the TxLen
			pI2CHandle->TxLen--;

			//3.Increment the buffer address
			pI2CHandle->pTxBuffer++;
		}
}

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{

	  //we have to do the data reception
	  if(pI2CHandle->RxSize == 1)
	  {
		  *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
		  pI2CHandle->RxLen--;
	  }

	  if(pI2CHandle->RxSize > 1)
	  {
		  if(pI2CHandle->RxSize == 2)
		  {
			  //clear the ack bit
			  I2C_ManageAcking(pI2CHandle->pI2Cx,DISABLE);
		  }

		  //read DR
		  *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
		  pI2CHandle->pRxBuffer++;
		  pI2CHandle->RxLen--;
	  }

	  if(pI2CHandle->RxLen == 0)
	  {
		  //close the I2C data reception and notify the application

		  //1.Generate the stop condition
		  if(pI2CHandle->Sr == I2C_DISABLE_SR)
			  I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		  //2.close the I2C rx
		  I2C_CloseReceiveData(pI2CHandle);

		  //3.Notify the application
		  I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_RX_CMPLT);



	  }
}


void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	//implement the code to disable ITBuffer Control Bit
	pI2CHandle->pI2Cx -> CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//implement the code to disable ITEvent Control Bit
	pI2CHandle->pI2Cx -> CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	 pI2CHandle->TxRxState = I2C_READY;
	 pI2CHandle->pRxBuffer = NULL;
	 pI2CHandle->RxLen = 0;
	 pI2CHandle->RxSize = 0;

	 if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	 {
	 I2C_ManageAcking(pI2CHandle->pI2Cx,ENABLE);
	 }

}

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	//implement the code to disable ITBuffer Control Bit
	pI2CHandle->pI2Cx -> CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//implement the code to disable ITEvent Control Bit
	pI2CHandle->pI2Cx -> CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	 pI2CHandle->TxRxState = I2C_READY;
	 pI2CHandle->pTxBuffer = NULL;
	 pI2CHandle->TxLen = 0;

}

void I2C_SlaveSendData(I2C_RegDef_t *pI2C,uint8_t data)
{
	pI2C->DR = data;
}
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C)
{
	return (uint8_t) pI2C->DR;

}


void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	//Interrupt handling for both master and slave mode of device
	uint32_t temp1,temp2,temp3;

	temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN);
	temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);

	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);
	//1.Handle for  interrupt generated by SB event
	//note : SB flag is only applicable i master mode

	if(temp1 && temp3)
	{
		//the interrupt is generated because of SB event
		//This block will not be executed in slave mode becausse of slave is always zero
		//In this block lets execute the address phase
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX )
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}

		}

	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);
	//2. Handle for interrupt generaytion by Addr event
	//note: When master mode; Addr is sent
	//   when slave mode: Addr matched with own addr
	if(temp1 && temp3)
		{
			//Interrupt is generated because of ADDR event
		I2C_ClearADDRFlag(pI2CHandle);
		}

	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);
	//3. Handle for interrupt geneeration by BTF(byte transfer finished )event
	if(temp1 && temp3)
{
				//BTF flag is set
	if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
	 {
			//make sure that txe is also set
			if(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE))
			 {
				        //BTF,TXE = 1
				if(pI2CHandle->TxLen == 0)
				{
				       //1. Generate the stop condition to close the transmission
				if(pI2CHandle->Sr == I2C_DISABLE_SR)
					I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

				      //2. reset all the memeber elements of the handle structure
				    I2C_CloseSendData(pI2CHandle);

				     //3. Notify the application about transmission complete
				I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_CMPLT);
				}
			}
	 }else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{

		}
}

	//4. Handle for interrupt generated by STOPF event
	//note: Stop detection flag is applicable only slave mode
	//The below code block will not be executed byb the master since STOPF will not sent in master mode
	if(temp1 && temp3)
				{
					//Stop flag is set
		           //clear the STOPF (i.e 1) read SR1 2 ,write the CR1 )
		    pI2CHandle->pI2Cx->CR1 |= 0x0000;

		    //Notify the application that stop is detected
		    I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_STOP);

				}


	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);
	//5.Handle for interrupt generated by TXE event
	if(temp1  && temp2 && temp3)
	{
		//check for device mode
	 if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
	  {
		//TXE flag is set
		//we have to do the data transmission
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			I2C_MasterHandleTXEInterrupt(pI2CHandle);
		}else
		{
			//slave
			//make sure that the slave is really in transmitter mode
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_REQ);
			}
		}

	}


	}


	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);
	//6.Handle for interrupt generated by RXNE event
	if(temp1  && temp2 && temp3)
		{
		//check device mode
		if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
		{
			//the device is master

		//RXNE flag is set
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		     {
			      I2C_MasterHandleRXNEInterrupt(pI2CHandle);
		      }
		}else
		{
			//slave
			//make sure that the slave is really in transmitter mode
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
		    	I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_DATA_RCV);
			}
		}
				}


}


void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

		uint32_t temp1,temp2;

		//know the status of the ITERREN control bit in CR2
		temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITERREN);

		temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BERR);

		if(temp1 && temp2)
		{
			//This is Bus error

			//implement the code to clear the bus error
			pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);

			//implement the code to notify the application about the error
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);

		}

		temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ARLO);
		if(temp1 && temp2)
			{
				//this is arbitration lost errror

			   //Implement the code to clear the arbitration lost error flag
			pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);

			   //Implement the code to notify the application about the error
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);
			}

		temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_AF);
		if(temp1 && temp2)
	        {
			  //This is Ack failure error

			//implement the code to clear the Ack failure error flag
			pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);

			//impliment the code to notify the application about the error
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);
			}

		temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_OVR);
		if(temp1 && temp2)
		  {
				//This is over run under run

			    //implement the code to clear the over / under run error flag
			pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);

			    //impliment the code to notify the application about the error
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_OVR);
			}


	}






