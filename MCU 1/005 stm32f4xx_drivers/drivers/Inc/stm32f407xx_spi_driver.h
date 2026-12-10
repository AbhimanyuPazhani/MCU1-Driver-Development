/*
 * stm32f407xx_spi_driver.h
 *
 *  Created on: Nov 28, 2026
 *      Author: abhimanyu-0294
 */

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include <stm32f407xx.h>

/*
 * This is a configuration structure for a SPIx Peripherals
 */

typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
}SPI_Config_t;


/*
 * Handle structure for SPIx Peripherals
 */
typedef struct
{
	SPI_RegDef_t	*pSPIx;		/*!< Holds the base address of SPIx (x = 1, 2, 3) */
	SPI_Config_t	SPIConfig;	/*!< Holds SPI configuration settings */
	uint8_t			*pTxBuffer;	/* NEW */ /*!< To store the app's Tx buffer address */
	uint8_t			*pRxBuffer;	/* NEW */ /*!< To store the app's Rx buffer address */
	uint32_t		TxLen;		/* NEW */ /*!< To store Tx length (bytes left to send) */
	uint32_t		RxLen;		/* NEW */ /*!< To store Rx length (bytes left to receive) */
	uint8_t			TxState;	/* NEW */ /*!< To store Tx state (@SPI_ApplicationStates) */
	uint8_t			RxState;	/* NEW */ /*!< To store Rx state (@SPI_ApplicationStates) */
}SPI_Handle_t;

/*
 * @SPI_DeviceMode
 */

#define SPI_DEVICE_MODE_MASTER	1
#define SPI_DEVICE_MODE_SLAVE 	0

/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD					1
#define SPI_BUS_CONFIG_HD					2
//#define SPI_BUS_CONFIG_SIMPLEX_TXONLY		3
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY		3

/*
 * @SPI_SclkSpeed
 */
#define SPI_SCLK_SPEED_DIV2					0
#define SPI_SCLK_SPEED_DIV4					1
#define SPI_SCLK_SPEED_DIV8					2
#define SPI_SCLK_SPEED_DIV16				3
#define SPI_SCLK_SPEED_DIV32				4
#define SPI_SCLK_SPEED_DIV64				5
#define SPI_SCLK_SPEED_DIV128				6
#define SPI_SCLK_SPEED_DIV256				7

/*
 * @SPI_DFF
 */
#define SPI_DFF_8BITS	0
#define SPI_DFF_16BITS	1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_HIGH	1
#define SPI_CPHA_LOW	0

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_HIGH	1
#define SPI_CPOL_LOW 	0

/*
 * @SPI_SSM
 */
#define SPI_SSM_EN	1
#define SPI_SSM_DI 	0

/*
 * SPI Related status flags definitions
 */
#define SPI_TXE_FLAG 	(1<<SPI_SR_TXE)
#define SPI_RXNE_FLAG	(1<<SPI_SR_RXNE)
#define SPI_BUSY_FLAG	(1<<SPI_SR_BSY)

/*
 * @SPI_ApplicationStates						 NEW
 */
#define SPI_READY			0
#define SPI_BUSY_IN_RX		1
#define SPI_BUSY_IN_TX		2

/*
 * @SPI_ApplicationEvents
 * Possible SPI application events (passed to SPI_ApplicationEventCallback)
 */
#define SPI_EVENT_TX_CMPLT		1
#define SPI_EVENT_RX_CMPLT		2
#define SPI_EVENT_OVR_ERR		3
#define SPI_EVENT_CRC_ERR		4

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmisson(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);

/*
 * Application callback
 */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv);


/***********************************************************************************************
 * 						APIs Supported by this driver
 * 			For more information about the APIs check the function definitions
 ***********************************************************************************************/
/*
 * Peripheral clock setup
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

/*
 * Init and De-Init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * Data send and Receive
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

/*
 * Data send and Receive in Interrupt mode
 */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ configuration and ISR Handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);   // was SPI_IRQConfig
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * Other Peripheral control APIs
 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

//SPI SSI Function
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
//SPI SSOE Function
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);



#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
