/*
 * stm32f407xx_spi_driver.c
 *
 *  Created on: Nov 28, 2026
 *      Author: abhimanyu-0294
 */
#include <stm32f407xx_spi_driver.h>

/*
 * Private helper functions (used only inside this driver file)
 */
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);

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
 * @fn                - SPI_IRQConfig
 *
 * @brief             - Enables or disables a given IRQ number in the
 *                      NVIC (Nested Vectored Interrupt Controller).
 *
 * @param[in]         - IRQNumber : IRQ position in the vector table
 *                                  (e.g. IRQ_NO_SPI1 = 35,
 *                                        IRQ_NO_SPI2 = 36,
 *                                        IRQ_NO_SPI3 = 51)
 * @param[in]         - EnorDi    : ENABLE or DISABLE macros
 *
 * @return            - none
 *
 * @Note              - The NVIC is part of the ARM Cortex-M4 processor,
 *                      not the SPI peripheral. So this logic is the same
 *                      for GPIO, SPI, I2C, USART etc. Only the IRQ
 *                      number changes.
 *
 *                      Each ISER/ICER register is 32 bits wide and
 *                      handles 32 IRQs (1 bit per IRQ):
 *                        ISER0/ICER0 -> IRQ  0 to 31
 *                        ISER1/ICER1 -> IRQ 32 to 63
 *                        ISER2/ICER2 -> IRQ 64 to 95
 *
 *                      ISER = Interrupt Set-Enable Register   (write 1 to enable)
 *                      ICER = Interrupt Clear-Enable Register (write 1 to disable)
 *                      Writing 0 to either register has no effect.
 *
 *                      Example: SPI2 = IRQ 36 -> ISER1, bit (36 % 32) = 4
 *                               SPI3 = IRQ 51 -> ISER1, bit (51 % 32) = 19
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)    // was SPI_IRQConfig

{
	if(EnorDi == ENABLE)
	{
		/* ---------------- Enable the IRQ (ISERx) ---------------- */
		if(IRQNumber <= 31)						// IRQ 0 to 31
		{
			// Program ISER0 register
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber < 64)	// IRQ 32 to 63
		{
			// Program ISER1 register
			// % 32 converts the IRQ number to a bit position 0 to 31
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)	// IRQ 64 to 95
		{
			// Program ISER2 register
			// % 64 converts the IRQ number to a bit position 0 to 31
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	}
	else
	{
		/* ---------------- Disable the IRQ (ICERx) ---------------- */
		if(IRQNumber <= 31)						// IRQ 0 to 31
		{
			// Program ICER0 register
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber < 64)	// IRQ 32 to 63
		{
			// Program ICER1 register
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)	// IRQ 64 to 95
		{
			// Program ICER2 register
			*NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}
}


/*********************************************************************
 * @fn                - SPI_IRQPriorityConfig
 *
 * @brief             - Sets the priority of a given IRQ number in the
 *                      NVIC Interrupt Priority Registers (IPR).
 *
 * @param[in]         - IRQNumber   : IRQ position in the vector table
 *                                    (e.g. IRQ_NO_SPI2 = 36)
 * @param[in]         - IRQPriority : Priority value 0 to 15
 *                                    (use NVIC_IRQ_PRI0 ... NVIC_IRQ_PRI15)
 *                                    Lower value = higher priority.
 *
 * @return            - none
 *
 * @Note              - Each IPR register is 32 bits wide and holds the
 *                      priority of 4 IRQs (8 bits per IRQ):
 *
 *                        | 31..24 | 23..16 | 15..8  | 7..0   |
 *                        | IRQ n+3| IRQ n+2| IRQ n+1| IRQ n  |
 *
 *                      STM32F4 implements only the UPPER 4 bits of each
 *                      8-bit field (NO_PR_BITS_IMPLEMENTED = 4). The lower
 *                      4 bits are not implemented (read as 0, writes ignored).
 *                      So the priority value must be shifted left by an
 *                      extra (8 - 4) = 4 bits.
 *
 *                        8-bit field:  | P3 | P2 | P1 | P0 | x | x | x | x |
 *                                        implemented          not implemented
 *
 *                      Formulas:
 *                        iprx         = IRQNumber / 4  -> which IPR register
 *                        iprx_section = IRQNumber % 4  -> which 8-bit field
 *                        shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED)
 *
 *                      Example: SPI2 = IRQ 36
 *                        iprx         = 36 / 4 = 9  -> IPR9
 *                        iprx_section = 36 % 4 = 0  -> bits 7..0
 *                        shift_amount = (8 * 0) + 4 = 4
 */
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// 1. Find out which IPR register holds this IRQ
	uint8_t iprx = IRQNumber / 4;

	// 2. Find out which 8-bit section (0 to 3) inside that register
	uint8_t iprx_section = IRQNumber % 4;

	// 3. Calculate the shift:
	//    (8 * iprx_section)            -> moves to the correct 8-bit field
	//    (8 - NO_PR_BITS_IMPLEMENTED)  -> skips the lower 4 unimplemented bits
	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	// 4. Write the priority to the IPR register
	//    NOTE: NVIC_PR_BASE_ADDR is a (uint32_t *) pointer, so "+ iprx"
	//          already moves iprx * 4 bytes. Do NOT write (iprx * 4) here,
	//          or it will jump to the wrong register.
	*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
/*********************************************************************
 * @fn                - SPI_IRQHandling
 *
 * @brief             - Common interrupt handler for an SPI peripheral.
 *                      Finds out WHICH event caused the interrupt
 *                      (TXE, RXNE or OVR error) and calls the
 *                      matching helper function.
 *
 * @param[in]         - pHandle : pointer to the SPI handle structure
 *
 * @return            - none
 *
 * @Note              - Each SPI has only ONE IRQ line in the NVIC
 *                      (e.g. IRQ_NO_SPI2 = 36), shared by all its events.
 *                      So we must read SR (status flags) and CR2
 *                      (interrupt enable bits) to find the cause.
 *
 *                      An event is handled only if BOTH are true:
 *                        temp1 -> the flag is SET in SR (event happened)
 *                        temp2 -> its interrupt is ENABLED in CR2
 *
 *                      Called from the application's IRQ handler:
 *                        void SPI2_IRQHandler(void)
 *                        {
 *                            SPI_IRQHandling(&SPI2handle);
 *                        }
 */
void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
	uint8_t temp1, temp2;

	/* ---------------- 1. Check for TXE ---------------- */
	// temp1: is the TXE flag set? (Tx buffer empty, ready for next data)
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	// temp2: is the TXE interrupt enabled?
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

	if(temp1 && temp2)
	{
		// Handle TXE: send the next byte
		spi_txe_interrupt_handle(pHandle);
	}

	/* ---------------- 2. Check for RXNE ---------------- */
	// temp1: is the RXNE flag set? (new data received in DR)
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	// temp2: is the RXNE interrupt enabled?
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

	if(temp1 && temp2)
	{
		// Handle RXNE: read the received byte
		spi_rxne_interrupt_handle(pHandle);
	}

	/* ---------------- 3. Check for OVR error ---------------- */
	// temp1: is the OVR flag set? (new data arrived before old data was read)
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	// temp2: is the error interrupt enabled?
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

	if(temp1 && temp2)
	{
		// Handle overrun error
		spi_ovr_err_interrupt_handle(pHandle);
	}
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

/*
 * Data send and Receive in Interrupt mode
 */
/*********************************************************************
 * @fn                - SPI_SendDataIT
 *
 * @brief             - Starts an interrupt-based SPI transmission.
 *                      This function does NOT send the data itself.
 *                      It only saves the information and enables the
 *                      TXE interrupt. The actual sending is done byte
 *                      by byte inside the ISR (SPI_IRQHandling).
 *
 * @param[in]         - pSPIHandle : pointer to the SPI handle structure
 * @param[in]         - pTxBuffer  : pointer to the data to be sent
 * @param[in]         - Len        : number of bytes to send
 *
 * @return            - Tx state before the call:
 *                        SPI_READY      -> transmission started
 *                        SPI_BUSY_IN_TX -> previous transmission still
 *                                          running, nothing started
 *
 * @Note              - Non-blocking call. The function returns
 *                      immediately, and the CPU is free to do other work.
 *                      The app gets notified via SPI_ApplicationEventCallback
 *                      when the transmission completes.
 */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len)
{
	// Read the current Tx state
	uint8_t state = pSPIHandle->TxState;

	// Start a new transmission only if SPI is not already busy in Tx.
	// Otherwise the ongoing transfer's buffer/length would be overwritten.
	if(state != SPI_BUSY_IN_TX)
	{
		//1. Save the Tx buffer address and Len information in the handle.
		//   The ISR has no arguments, so it reads them from here later.
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;

		//2. Mark the SPI state as busy in transmission so that
		//   no other code can take over the same SPI peripheral
		//   until the transmission is over.
		pSPIHandle->TxState = SPI_BUSY_IN_TX;

		//3. Enable the TXEIE control bit to get an interrupt whenever
		//   the TXE flag is set in SR. TXE is usually already 1 (Tx buffer
		//   empty), so the interrupt fires almost immediately.
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);

		//4. Data transmission will be handled by the ISR code
		//   (SPI_IRQHandling -> TXE handler, implemented later)
	}

	// Return the state the SPI was in when this function was called
	return state;
}


/*********************************************************************
 * @fn                - SPI_ReceiveDataIT
 *
 * @brief             - Starts an interrupt-based SPI reception.
 *                      This function does NOT read the data itself.
 *                      It only saves the information and enables the
 *                      RXNE interrupt. The actual reading is done byte
 *                      by byte inside the ISR (SPI_IRQHandling).
 *
 * @param[in]         - pSPIHandle : pointer to the SPI handle structure
 * @param[in]         - pRxBuffer  : pointer to the buffer for received data
 * @param[in]         - Len        : number of bytes to receive
 *
 * @return            - Rx state before the call:
 *                        SPI_READY      -> reception started
 *                        SPI_BUSY_IN_RX -> previous reception still
 *                                          running, nothing started
 *
 * @Note              - Non-blocking call. The app gets notified via
 *                      SPI_ApplicationEventCallback when the reception
 *                      completes.
 */
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	// Read the current Rx state
	uint8_t state = pSPIHandle->RxState;

	// Start a new reception only if SPI is not already busy in Rx
	if(state != SPI_BUSY_IN_RX)
	{
		//1. Save the Rx buffer address and Len information in the handle
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;

		//2. Mark the SPI state as busy in reception so that
		//   no other code can take over the same SPI peripheral
		//   until the reception is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		//3. Enable the RXNEIE control bit to get an interrupt whenever
		//   the RXNE flag is set in SR (a new byte has arrived in DR)
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);

		//4. Data reception will be handled by the ISR code
		//   (SPI_IRQHandling -> RXNE handler, implemented later)
	}

	// Return the state the SPI was in when this function was called
	return state;
}

/*********************************************************************
 * @fn                - spi_txe_interrupt_handle  (private)
 *
 * @brief             - Sends ONE data item (8 or 16 bit) each time the
 *                      TXE interrupt fires. Closes the transmission
 *                      when all bytes are sent.
 */
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	// Check the DFF bit in CR1
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// 16-bit DFF: load 2 bytes into DR
		pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen -= 2;
		pSPIHandle->pTxBuffer += 2;		// move pointer by 2 bytes
	}
	else
	{
		// 8-bit DFF: load 1 byte into DR
		pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer++;
	}

	if(!pSPIHandle->TxLen)
	{
		// TxLen is zero: all data sent.
		// Close the transmission and inform the application.
		SPI_CloseTransmisson(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);
	}
}


/*********************************************************************
 * @fn                - spi_rxne_interrupt_handle  (private)
 *
 * @brief             - Reads ONE data item (8 or 16 bit) each time the
 *                      RXNE interrupt fires. Closes the reception
 *                      when all bytes are received.
 */
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	// Check the DFF bit in CR1
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// 16-bit DFF: read 2 bytes from DR
		*((uint16_t*)pSPIHandle->pRxBuffer) = (uint16_t)pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen -= 2;
		pSPIHandle->pRxBuffer += 2;		// move pointer by 2 bytes
	}
	else
	{
		// 8-bit DFF: read 1 byte from DR
		*(pSPIHandle->pRxBuffer) = (uint8_t)pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}

	if(!pSPIHandle->RxLen)
	{
		// RxLen is zero: all data received.
		// Close the reception and inform the application.
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_RX_CMPLT);
	}
}


/*********************************************************************
 * @fn                - spi_ovr_err_interrupt_handle  (private)
 *
 * @brief             - Handles the overrun (OVR) error.
 *
 * @Note              - OVR happens when new data arrives in DR before
 *                      the previous data was read.
 *                      It is cleared by: reading DR, then reading SR.
 *
 *                      If SPI is busy in Tx, we do NOT clear it here,
 *                      because reading DR during transmission could
 *                      disturb the ongoing transfer. The application
 *                      gets the OVR event and can call SPI_ClearOVRFlag()
 *                      itself at a safe time.
 */
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp;

	//1. Clear the OVR flag (only if not busy in transmission)
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;	// step 1: read DR
		temp = pSPIHandle->pSPIx->SR;	// step 2: read SR
	}
	(void)temp;		// avoids "unused variable" warning

	//2. Inform the application
	SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);
}


/*********************************************************************
 * @fn                - SPI_CloseTransmisson
 *
 * @brief             - Ends an interrupt-based transmission:
 *                      disables the TXE interrupt and resets the
 *                      Tx fields of the handle.
 */
void SPI_CloseTransmisson(SPI_Handle_t *pSPIHandle)
{
	// Disable TXEIE, otherwise TXE (which stays 1) keeps
	// triggering the interrupt forever
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;
}


/*********************************************************************
 * @fn                - SPI_CloseReception
 *
 * @brief             - Ends an interrupt-based reception:
 *                      disables the RXNE interrupt and resets the
 *                      Rx fields of the handle.
 */
void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}


/*********************************************************************
 * @fn                - SPI_ClearOVRFlag
 *
 * @brief             - Clears the OVR flag. Called by the application
 *                      after receiving SPI_EVENT_OVR_ERR.
 *
 * @Note              - Clear sequence: read DR, then read SR.
 */
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;
}


/*********************************************************************
 * @fn                - SPI_ApplicationEventCallback
 *
 * @brief             - Weak default implementation of the callback.
 *
 * @Note              - __attribute__((weak)) means: if the application
 *                      defines its own function with the same name,
 *                      the linker uses the application's version.
 *                      If not, this empty one is used (no link error).
 */
__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv)
{
	// This is a weak implementation. The application may override this function.
}
