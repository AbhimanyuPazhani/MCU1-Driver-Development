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



#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
