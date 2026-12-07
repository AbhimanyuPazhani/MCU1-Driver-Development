/*
 * stm32f407xx_spi_driver.c
 *
 *  Created on: Nov 28, 2026
 *      Author: abhimanyu-0294
 */
#include <stm32f407xx_spi_driver.h>

/*
 * Peripheral Clock Setup
 */

/*********************************************************************
 * @fn      		  - GPIO_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given SPI port
 *
 * @param[in]         - base address of the gpio peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if (EnorDi == ENABLE)
		{
			if (pSPIx ==  SPI1)
			{
				SPI1_PCLK_EN();
			}else if (pSPIx ==  SPI2)
			{
				SPI2_PCLK_EN();
			}else if (pSPIx ==  SPI3)
			{
				SPI3_PCLK_EN();

		}else
		{
			//To Do from ref manual
			if (pSPIx ==  SPI1)
					{
				SPI1_PCLK_DI();
					}else if (pSPIx ==  SPI2)
					{
						SPI2_PCLK_DI();
					}else if (pSPIx ==  SPI3)
					{
						SPI3_PCLK_DI();
					}
		}
		}


}

/*
 * Init and De-Init
 */
/*********************************************************************
 * @fn      		  - SPI_Init
 *
 * @brief             - This function Initialize the SPI
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	//Lets configure the SPI_CR1 Register
	uint32_t tempreg = 0;

	//Peripheral clock control
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	//1. Configure the Device Mode
	tempreg |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR;

	//2. Configure the BUS config.,
	if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		//BIDI mode should be cleared
		tempreg &= ~(1<<SPI_CR1_BIDIMODE);
	}
	else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		//BIDI mode should be SET
		tempreg |= (1<<SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		//BIDI mode should be cleared and RX mode only set
		tempreg &= ~(1<<SPI_CR1_BIDIMODE);
		tempreg |= (1<<SPI_CR1_RXONLY);  //RX set
	}

	//3. Configure the SPI serial clock speed (baud rate)
	tempreg |= pSPIHandle->SPIConfig.SPI_SclkSpeed <<SPI_CR1_BR;

	//4. Configure the DFF
	tempreg |= pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF;

	//5. Configure the CPOL
	tempreg |= pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL;

	//6. Configure the CPHA
	tempreg|= pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA;
	pSPIHandle->pSPIx->CR1 = tempreg;


}

void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
    if (pSPIx == SPI1)
    {
        SPI1_REG_RESET();
    }
    else if (pSPIx == SPI2)
    {
        SPI2_REG_RESET();
    }
    else if (pSPIx == SPI3)
    {
        SPI3_REG_RESET();
    }
}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;

}
/*
 * Data send and Receive
 */
/*********************************************************************
 * @fn      		  - SPI_SendData & SPI_ReceiveData
 *
 * @brief             - This function Initialize the SPI for send and receive
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  This is Blocking call because of LEN

 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len >0)
	{
		//1. wait until TXE is SET
		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

		//2. Check the DFF bit in CR1
		if (pSPIx->CR1 & (1<<SPI_CR1_DFF))
		{
			//16bit DFF
			//1. Load the data into the DR
			pSPIx->DR = *((uint16_t*)pTxBuffer);
			Len--;
			Len--;
			(uint16_t*)pTxBuffer++;
		}else
		{
			//8bit DFF
			pSPIx->DR = (*pTxBuffer);
			Len--;
			pTxBuffer++;

		}
	}

}

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	while(Len >0)
		{
			//1. wait until RXNE is SET
			while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

			//2. Check the DFF bit in CR1
			if (pSPIx->CR1 & (1<<SPI_CR1_DFF))
			{
				//16bit DFF
				//1. Load the data from DR to RX buffer address
				*((uint16_t*)pRxBuffer) = pSPIx->DR ;
				Len--;
				Len--;
				(uint16_t*)pRxBuffer++;
			}else
			{
				//8bit DFF
				(*pRxBuffer)=pSPIx->DR;
				Len--;
				pRxBuffer++;

			}
		}
}


/*
 * IRQ configuration and ISR Handling
 */

/*********************************************************************
 * @fn      		  - SPI_IRQConfig
 *
 * @brief             - This function Initialize the SPI
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi)
{

}

/*********************************************************************
 * @fn      		  - SPI_IRQPriorityConfig
 *
 * @brief             - This function Initialize the SPI
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{

}

/*********************************************************************
 * @fn      		  - SPI_IRQHandling
 *
 * @brief             - This function Initialize the SPI
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */
void SPI_IRQHandling(SPI_Handle_t *pHandle)
{

}

/*
 * Other Peripheral control APIs
 */
/*********************************************************************
 * @fn      		  - SPI_PeripheralControl
 *
 * @brief             - This function Enable the SPI
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= (1<< SPI_CR1_SPE);
	}else
	{
		pSPIx->CR1 &= ~(1<< SPI_CR1_SPE);
	}

}

/*********************************************************************
 * @fn      		  - SPI_SSIConfig
 *
 * @brief             - This function enable or disable the SSI Bit
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */

//SPI SSI Function
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
		{
			pSPIx->CR1 |= (1<< SPI_CR1_SSI);
		}else
		{
			pSPIx->CR1 &= ~(1<< SPI_CR1_SSI);
		}
}

/*********************************************************************
 * @fn      		  - SPI_SSOEConfig
 *
 * @brief             - This function enable or disable the SSOE Bit
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -  0 or 1
 *
 * @Note              -  none

 */

void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
			{
				pSPIx->CR2 |= (1<< SPI_CR2_SSOE);
			}else
			{
				pSPIx->CR2 &= ~(1<< SPI_CR2_SSOE);
			}

}
