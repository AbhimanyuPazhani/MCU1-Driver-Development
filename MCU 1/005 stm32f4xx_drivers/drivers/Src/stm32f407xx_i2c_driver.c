/*
 * stm32f407xx_i2c_driver.c
 *
 *  Created on: Dec 17, 2026
 *      Author: abhimanyu-0294
 */



#include "stm32f407xx_i2c_driver.h"
uint16_t AHB_PreScaler[8] = {2,4,8,16,64,128,256,512};
uint16_t APB1_PreScaler[4] = {2,4,8,16};

/*********************************************************************
 * @fn      		  - I2C_PeriClockControl
 *
 * @brief             - Enables or disables the peripheral clock for the given I2C port
 *
 * @param[in]         - Base address of the I2C peripheral
 * @param[in]         - ENABLE or DISABLE macro
 *
 * @return            - none
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}

uint32_t RCC_GetPLLOutputClock()
{
	return 0;
}




uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1, SystemClk;

	uint8_t clksrc, temp;

	uint16_t ahbp, apb1p;

	clksrc = ((RCC->CFGR >>2)& 0x3);

	if (clksrc == 0)
	{
		SystemClk = 16000000;

	}else if (clksrc == 1)
	{
		SystemClk = 8000000;
	}else if (clksrc ==2)
	{
		SystemClk  = RCC_GetPLLOutputClock();
	}

	//This is for AHB bus
	temp = ((RCC->CFGR>>4)& 0xF);

	if (temp < 8)
	{
		ahbp =1;

	}else
	{
		ahbp = AHB_PreScaler[temp-8];
	}

	//This is for APB Bus
	temp = ((RCC->CFGR>>10)& 0x7);

		if (temp < 4)
		{
			apb1p =1;

		}else
		{
			apb1p = APB1_PreScaler[temp-4];
		}

		pclk1 = (SystemClk / ahbp)/apb1p;


	return pclk1;

}


/*********************************************************************
 * @fn      		  - I2C_Init
 *
 * @brief             - Initializes the I2C peripheral (to be done with the course)
 */
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	/* TODO: implement along with the lecture */
	uint32_t tempreg = 0;


	//ack control bit

	tempreg |= pI2CHandle->I2C_Config.I2C_ACKControl << 10;
	pI2CHandle->pI2Cx->CR1 = tempreg;

	//Configure the FREQ field  of CR2
	tempreg =0;
	tempreg |= (RCC_GetPCLK1Value()/1000000U);
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	//Program the device own Address
	tempreg = pI2CHandle->I2C_Config.I2C_DeviceAddress <<1;
	tempreg |= (1<<14);

	pI2CHandle->pI2Cx->OAR1 = tempreg
}


/*********************************************************************
 * @fn      		  - I2C_DeInit
 *
 * @brief             - Resets all registers of the given I2C peripheral
 *
 * @param[in]         - Base address of the I2C peripheral
 *
 * @return            - none
 */
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
	if(pI2Cx == I2C1)
	{
		I2C1_REG_RESET();
	}
	else if(pI2Cx == I2C2)
	{
		I2C2_REG_RESET();
	}
	else if(pI2Cx == I2C3)
	{
		I2C3_REG_RESET();
	}
}


/*********************************************************************
 * @fn      		  - I2C_PeripheralControl
 *
 * @brief             - Enables or disables the I2C peripheral (PE bit in CR1)
 *
 * @param[in]         - Base address of the I2C peripheral
 * @param[in]         - ENABLE or DISABLE macro
 *
 * @return            - none
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}


/*********************************************************************
 * @fn      		  - I2C_GetFlagStatus
 *
 * @brief             - Returns the status of the given flag in SR1
 *
 * @param[in]         - Base address of the I2C peripheral
 * @param[in]         - Flag mask (@I2C_FLAGS)
 *
 * @return            - FLAG_SET or FLAG_RESET
 */
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
	if(pI2Cx->SR1 & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}


/*********************************************************************
 * @fn      		  - I2C_IRQInterruptConfig
 *
 * @brief             - Enables or disables the given IRQ number in the NVIC
 *
 * @param[in]         - IRQ number
 * @param[in]         - ENABLE or DISABLE macro
 *
 * @return            - none
 *
 * @Note              - ISER/ICER are write-1-to-act registers, so plain '='
 *                      is used. Writing 0 to other bits has no effect.
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ISER0 = (1 << IRQNumber);
		}
		else if(IRQNumber < 64)
		{
			*NVIC_ISER1 = (1 << (IRQNumber % 32));
		}
		else if(IRQNumber < 96)
		{
			*NVIC_ISER2 = (1 << (IRQNumber % 32));
		}
	}
	else
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ICER0 = (1 << IRQNumber);
		}
		else if(IRQNumber < 64)
		{
			*NVIC_ICER1 = (1 << (IRQNumber % 32));
		}
		else if(IRQNumber < 96)
		{
			*NVIC_ICER2 = (1 << (IRQNumber % 32));
		}
	}
}


/*********************************************************************
 * @fn      		  - I2C_IRQPriorityConfig
 *
 * @brief             - Sets the priority of the given IRQ number
 *
 * @param[in]         - IRQ number
 * @param[in]         - Priority value (0 - 15)
 *
 * @return            - none
 */
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	uint8_t iprx         = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFFU << (8 * iprx_section));   /* clear old priority */
	*(NVIC_PR_BASE_ADDR + iprx) |=  (IRQPriority << shift_amount);
}


/*********************************************************************
 * @fn      		  - I2C_ApplicationEventCallback
 *
 * @brief             - Weak implementation; the application may override it
 */
__weak void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
	/* This is a weak implementation. The application may override this function. */
}
