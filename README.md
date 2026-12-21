# MCU1 – Bare-Metal STM32F4 Driver Development

Register-level peripheral drivers for the **STM32F407VG** (Arm Cortex-M4), written from scratch in Embedded C — no HAL, no CubeMX-generated code. Every register access is derived directly from the reference manual (RM0090).

The repository follows a progression: start with raw pointer access to registers, verify clock configuration on real hardware, then build a reusable driver layer (device header + GPIO / SPI / I2C drivers) with test applications.

---

## Hardware & Tools

| | |
|---|---|
| **Board** | STM32F4DISCOVERY (STM32F407VGT6) |
| **IDE / toolchain** | STM32CubeIDE (arm-none-eabi-gcc) |
| **Debugger** | On-board ST-LINK/V2 |
| **Measurement** | Saleae logic analyzer |
| **SPI peer** | Arduino Uno (as SPI slave) |

---

## Repository Structure

```
.
├── projects/
│   ├── 001_hello_world/          # Toolchain / project setup check
│   ├── 002_peri_clock_enable/    # Enable a peripheral clock via RCC, then write its register
│   ├── 003_hsi_measurement/      # Route HSI to MCO1 (PA8) and measure it
│   ├── 004_hse_measurement/      # Switch SYSCLK to HSE, route to MCO1 (PA8) and measure it
│   └── 005_stm32f4xx_drivers/    # Driver layer + test applications
│       ├── drivers/
│       │   ├── Inc/              # stm32f407xx.h (device header) + driver headers
│       │   └── Src/              # gpio, spi, i2c driver sources
│       └── Src/                  # Test applications (001–009)
└── docs/
    └── images/                   # Logic-analyzer captures
```

---

## Driver Status

| Driver | Status | Features |
|---|---|---|
| **Device header** (`stm32f407xx.h`) | ✅ Done | Base addresses, register definition structs, clock enable/disable macros, IRQ numbers |
| **GPIO** | ✅ Done | Init / de-init, read pin & port, write pin & port, toggle, EXTI interrupts with NVIC config & priority |
| **SPI** | ✅ Done | Init / de-init, blocking TX/RX, interrupt-driven TX/RX, SSI/SSOE control, OVR handling, application event callback |
| **I2C** | 🚧 In progress | Register definitions, config & handle structures defined; driver implementation pending |

### GPIO API
```c
void    GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
void    GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void    GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void    GPIO_WriteToOuputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void    GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void    GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void    GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void    GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void    GPIO_IRQHandling(uint8_t PinNumber);
```

### SPI API
```c
void    SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void    SPI_Init(SPI_Handle_t *pSPIHandle);
void    SPI_DeInit(SPI_RegDef_t *pSPIx);
void    SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void    SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);
void    SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void    SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void    SPI_IRQHandling(SPI_Handle_t *pHandle);
void    SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void    SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void    SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);
void    SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void    SPI_CloseTransmisson(SPI_Handle_t *pSPIHandle);
void    SPI_CloseReception(SPI_Handle_t *pSPIHandle);
void    SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv);
```

---

## Test Applications (`projects/005_stm32f4xx_drivers/Src`)

| File | What it tests |
|---|---|
| `001led_toggle.c` | Toggle the on-board green LED (PD12) using the GPIO driver |
| `002led_button.c` | Toggle the LED (PD12) from the on-board user button (PA0) |
| `003led_button_ext.c` | External LED (PA8) controlled by an external button (PB12, internal pull-up) |
| `004gpio_freq.c` | GPIO toggling frequency / EXTI0 handler skeleton |
| `005button_interrupt.c` | Button press handled through an EXTI interrupt |
| `006spi_tx_testing.c` | SPI2 transmit (PB13 SCK, PB15 MOSI, AF5) |
| `007spi_txonly_arduino.c` | SPI2 master sending data to an Arduino slave |
| `008spi_cmd_handling.c` | Command/response protocol over SPI with the Arduino (LED control, sensor read, LED read, print, ID read) |
| `009spi_message_rcv_it.c` | Receive a message from the Arduino using SPI in interrupt mode |

> Only one application file should be included in the build at a time (exclude the others from the build in STM32CubeIDE).

---

## Clock Measurement Results

Clocks were routed to the **MCO1 pin (PA8)** with a ÷4 prescaler and captured on a logic analyzer.

| HSI (16 MHz ÷ 4 = 4 MHz) | HSE (8 MHz ÷ 4 = 2 MHz) |
|---|---|
| ![HSI on MCO1](docs/images/hsi_mco1_pa8_4mhz.png) | ![HSE on MCO1](docs/images/hse_mco1_pa8_2mhz.png) |

---

## Building

1. Open STM32CubeIDE and choose **File → Import → Existing Projects into Workspace**.
2. Select the `projects/` folder and import the project(s) you want.
3. For `005_stm32f4xx_drivers`, exclude all but one file in `Src/` from the build.
4. Build and flash to the STM32F4DISCOVERY via the on-board ST-LINK.

---

## Reference Documents

- **RM0090** – STM32F405/415, STM32F407/417, STM32F427/437, STM32F429/439 reference manual
- **UM1472** – Discovery kit with STM32F407VG MCU user manual
- **AN4031** – Using the STM32F2, STM32F4 and STM32F7 Series DMA controller

All are available from the [STM32F4 series documentation page](https://www.st.com/en/microcontrollers-microprocessors/stm32f4-series/documentation.html) on st.com.

---

## Roadmap

- [x] GPIO driver with interrupt support
- [x] SPI driver (blocking + interrupt mode)
- [ ] I2C driver

## License

See [LICENSE](LICENSE).
