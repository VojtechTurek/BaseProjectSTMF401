/*
 * Spi.h
 *
 *  Created on: 30. 5. 2024
 *      Author: turek002
 */

#ifndef SRC_HW_SPI_SPI_H_
#define SRC_HW_SPI_SPI_H_

#include "stm32f4xx.h"
#include "stm32f4xx_ll_spi.h"
#include "stm32f4xx_ll_gpio.h"
#include <stdbool.h>
#include "common_f4.h"

#define SPI_DIVIDER2 LL_SPI_BAUDRATEPRESCALER_DIV2
#define SPI_DIVIDER4 LL_SPI_BAUDRATEPRESCALER_DIV4
#define SPI_DIVIDER8 LL_SPI_BAUDRATEPRESCALER_DIV8
#define SPI_DIVIDER16 LL_SPI_BAUDRATEPRESCALER_DIV16
#define SPI_DIVIDER32 LL_SPI_BAUDRATEPRESCALER_DIV32
#define SPI_DIVIDER64 LL_SPI_BAUDRATEPRESCALER_DIV64
#define SPI_DIVIDER128 LL_SPI_BAUDRATEPRESCALER_DIV128
#define SPI_DIVIDER256 LL_SPI_BAUDRATEPRESCALER_DIV256

#define SPI_DATA_8BIT LL_SPI_DATAWIDTH_8BIT
#define SPI_DATA_16BIT LL_SPI_DATAWIDTH_16BIT

#define SPI_DATA_LSB LL_SPI_LSB_FIRST
#define SPI_DATA_MSB LL_SPI_MSB_FIRST

typedef struct
{
	gpio_pins_e mosi;
	gpio_pins_e miso;
	gpio_pins_e clk;
	SPI_TypeDef* spi;
}SpisInstanceT;

/* 0 on pin (MISO or MOSI) = ignore */
void Spi_Init(const SpisInstanceT* const pSpiInstance, uint32_t baudRate, uint32_t bitOrder);

void Spi_InitChipSel(gpio_pins_e cs);

void Spi_Transmit2B(uint16_t* data, uint16_t lenght, const SpisInstanceT* const pSpiInstance);

void Spi_Transmit1B(uint8_t* data,  uint8_t startRegisterAddress, uint8_t lenght, const SpisInstanceT* const pSpiInstance);

void Spi_BeginComunition(gpio_pins_e cs);

void Spi_ReadSynchronous(uint8_t* data,uint8_t startRegisterAddress, uint8_t lenght, const SpisInstanceT* const pSpiInstance);

void Spi_StopComunication(gpio_pins_e cs);

void Spi_ChangeBaudRate(uint32_t baudRate, const SpisInstanceT* const pSpiInstance);

#endif /* SRC_HW_SPI_SPI_H_ */
