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


}

void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
	//TODO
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
 * @Note              -  none

 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{

}

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{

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
