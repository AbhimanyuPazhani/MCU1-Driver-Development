/*
 * 008spi_cmd_handling.c
 *
 *  Created on: Dec 7, 2026
 *      Author: abhimanyu-0294
 */




/*
 * PB14 -> MISO
 * PB15 -> MOSI
 * PB13 -> SCLK
 * PB12 -> NSS
 * ALT Function Mode: 5
 */

#include"stm32f407xx.h"
#include<string.h>
#include <stdio.h>

extern void initialise_monitor_handles();

//command codes
#define COMMAND_LED_CTRL		0x50
#define COMMAND_SENSOR_READ 	0x51
#define COMMAND_LED_READ		0x52
#define COMMAND_PRINT			0x53
#define COMMAND_ID_READ			0x54

#define LED_ON					1
#define LED_OFF					0

//Arduino Analog pins
#define ANALOG_PIN0				0
#define ANALOG_PIN1				1
#define ANALOG_PIN2				2
#define ANALOG_PIN3				3
#define ANALOG_PIN4				4

//Arduino LED
#define LED_PIN					9


void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);

}
void SPI2_Inits(void)
{
	SPI_Handle_t SPI2handle;
	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI; //Hardware

	SPI_Init(&SPI2handle);
}
void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;
	/* Button */

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GPIO_Init(&GPIOBtn);
}

void delay(void)
{
	for(uint32_t i =0; i<500000/2; i++);
}

uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if (ackbyte == 0xF5)
	{
		//ack
		return 1;
	}
	return 0;
}

int main (void)
{
	uint8_t dummy_write = 0xff;
	uint8_t dummy_read;
	initialise_monitor_handles();

	printf("Application is running\n");

	GPIO_ButtonInit();
	//This function is used to initialize the GPIO Pins to behave as a SPI2 pins
	SPI2_GPIOInits();
	SPI2_Inits();

	printf("SPI Initialized...!\n");

	/*
	 * We are not using the Software slave management, so this SSI needed only we are using the SSM
	 *
	 * SPI SSI Enable; This makes the NSS signal internally HIGH and avoids MODF error
	 * SPI_SSIConfig(SPI2, ENABLE);
	 *
	 *
	 */

	//Making SSOE 1 makes the NSS output enable, The NSS pin automatically managed by the hardware
	//i.e when SPE=1, NSS will be pulled to LOW
	//NSS pin will be high when SPE =0
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1)
	{
		//wait till button is pressed
		while(! GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );
		delay();

		uint8_t ackbyte;
		uint8_t args[2];
		//Enable the SPI2 peripheral
		SPI_PeripheralControl(SPI2,ENABLE);

		//1.CMD_LED_CTRL <pin no (1)>  <value(1)>
		uint8_t commandcode = COMMAND_LED_CTRL;
		SPI_SendData(SPI2, &commandcode, 1);

		//Do dummy read to clear of the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//Send some dummy bit (1Byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);
		//Read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if (SPI_VerifyResponse(ackbyte))
		{
			//send Arguments
			args[0] = LED_PIN;
			args[1] = LED_ON;
			SPI_SendData(SPI2, args, 1);
		}// End of COMMAND_LED_CTRL

		//2. CMD_SENSOR_READ <analog pin (1)>
		//wait till button is pressed
		while(! GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );
		delay();

		commandcode = COMMAND_SENSOR_READ;

		//send command
		SPI_SendData(SPI2, &commandcode, 1);

		//Do dummy read to clear of the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//Send some dummy bit (1Byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);
		//Read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if (SPI_VerifyResponse(ackbyte))
			{
				//send Arguments
				args[0] = ANALOG_PIN0;

				SPI_SendData(SPI2, args, 1); //sending one Byte

				//Do dummy read to clear of the RXNE
				SPI_ReceiveData(SPI2, &dummy_read, 1);

				//Insert some delay so that the slave can ready with the data
				delay();

				//Send some dummy bit (1Byte) to fetch the response from the slave
				SPI_SendData(SPI2, &dummy_write, 1);

				uint8_t analog_read;
				SPI_ReceiveData(SPI2, &analog_read, 1);
			}// End of COMMAND_SENSOR_READ



		//Lets conform the SPI is not BUSY (BSY)
		while (SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));


		//Disable the SPI2 peripheral
		SPI_PeripheralControl(SPI2,DISABLE);
	}


	return 0;
}


