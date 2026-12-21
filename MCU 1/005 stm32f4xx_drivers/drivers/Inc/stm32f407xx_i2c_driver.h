/*
 * stm32f407xx_i2c_driver.h
 *
 *  Created on: Dec 17, 2026
 *      Author: abhimanyu-0294
 */

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"
/*
 * Configuration structure for I2Cx peripheral
 */
typedef struct
{
	uint32_t I2C_SCLSpeed;          /* possible values from @I2C_SCLSpeed      */
	uint8_t  I2C_DeviceAddress;     /* 7-bit own address (used in slave mode)  */
	uint8_t  I2C_ACKControl;        /* possible values from @I2C_ACKControl    */
	uint8_t  I2C_FMDutyCycle;       /* possible values from @I2C_FMDutyCycle   */
} I2C_Config_t;

/*
 * Handle structure for I2Cx peripheral
 */
typedef struct
{
	I2C_RegDef_t  *pI2Cx;           /* holds the base address of I2Cx (x = 1, 2, 3) */
	I2C_Config_t   I2C_Config;      /* holds I2C configuration settings             */
} I2C_Handle_t;


/*
 * @I2C_SCLSpeed
 */
#define I2C_SCL_SPEED_SM        100000U     /* Standard mode, 100 kHz */
#define I2C_SCL_SPEED_FM2K      200000U     /* Fast mode, 200 kHz     */
#define I2C_SCL_SPEED_FM4K      400000U     /* Fast mode, 400 kHz     */

/*
 * @I2C_ACKControl
 */
#define I2C_ACK_ENABLE          1
#define I2C_ACK_DISABLE         0

/*
 * @I2C_FMDutyCycle  (DUTY bit in I2C_CCR, fast mode only)
 */
#define I2C_FM_DUTY_2           0           /* Tlow/Thigh = 2    */
#define I2C_FM_DUTY_16_9        1           /* Tlow/Thigh = 16/9 */



/***********************************************************************************************
 * 						APIs Supported by this driver
 * 			For more information about the APIs check the function definitions
 ***********************************************************************************************/
/*
 * Peripheral clock setup
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/*
 * Init and De-Init
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/*
 * Data send and Receive
 */

/*
 * Data send and Receive in Interrupt mode
 */


/*
 * IRQ configuration and ISR Handling
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);   // was I2C_IRQConfig
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);


/*
 * Other Peripheral control APIs
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);


void I2C_ApplicationEventCallback ( I2C_Handle_t *pI2CHandle, uint8_t AppEv);

#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
