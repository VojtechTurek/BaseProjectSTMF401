/*
 * Spi.c
 *
 *  Created on: 30. 5. 2024
 *      Author: turek002
 */

#include <stddef.h>
#include "Spi.h"
#include "stm32f4xx_ll_bus.h"

typedef struct
{
	SPI_TypeDef* spi;
	uint32_t clocks;
}busReferenceT;

void Spi_Init(const SpisInstanceT* const pSpiInstance, uint32_t baudRate, uint32_t bitOrder)
{
	const busReferenceT tableClock[] =
	{
			{SPI1, LL_APB2_GRP1_PERIPH_SPI1},
			{SPI4, LL_APB2_GRP1_PERIPH_SPI4},
	};

	GPIO_ConfigPin(pSpiInstance->clk, mode_alternate, outtype_pushpull, pushpull_no, speed_high);
	GPIO_SetAFpin(pSpiInstance->clk, 5);

	if (pSpiInstance->miso != 0)
	{
		GPIO_ConfigPin(pSpiInstance->miso, mode_alternate, outtype_pushpull, pushpull_no, speed_high);
		GPIO_SetAFpin(pSpiInstance->miso, 5);
	}
	if (pSpiInstance->mosi != 0)
	{
		GPIO_ConfigPin(pSpiInstance->mosi, mode_alternate, outtype_pushpull, pushpull_no, speed_high);
		GPIO_SetAFpin(pSpiInstance->mosi, 5);
	}

	for (uint8_t ndxTable = 0; ndxTable < (sizeof(tableClock) / sizeof(busReferenceT)); ndxTable++)
	{
		if(tableClock[ndxTable].spi == pSpiInstance->spi)
		{
			LL_APB2_GRP1_EnableClock(tableClock[ndxTable].clocks);
			break;
		}
	}

	LL_SPI_SetTransferDirection(pSpiInstance->spi, LL_SPI_FULL_DUPLEX);
	LL_SPI_SetMode(pSpiInstance->spi, LL_SPI_MODE_MASTER);
	LL_SPI_SetNSSMode(pSpiInstance->spi, LL_SPI_NSS_SOFT);
	LL_SPI_SetBaudRatePrescaler(pSpiInstance->spi, baudRate);
	LL_SPI_SetTransferBitOrder(pSpiInstance->spi, bitOrder);
	LL_SPI_Enable(pSpiInstance->spi);

//	NVIC_EnableIRQ(SPI1_IRQn);
//	NVIC_SetPriority(SPI1_IRQn, 2);
//	LL_I2S_EnableIT_RXNE(pSpiInstance->spi);
}

void Spi_InitChipSel(gpio_pins_e cs)
{
	GPIO_ConfigPin(cs, mode_output, outtype_pushpull, pushpull_no, speed_high);
	GPIO_SETPIN(cs);
}

void Spi_Transmit2B(uint16_t* data, uint16_t lenght, const SpisInstanceT* const pSpiInstance)
{
	LL_SPI_SetDataWidth(pSpiInstance->spi, LL_SPI_DATAWIDTH_16BIT);

	while(lenght-- != 0)
	{
		while (LL_SPI_IsActiveFlag_TXE(pSpiInstance->spi) == 0);

		LL_SPI_TransmitData16(pSpiInstance->spi, *data);
		data++;
	}

	while (LL_SPI_IsActiveFlag_BSY(pSpiInstance->spi) == 1);

}

void Spi_Transmit1B(uint8_t* data,  uint8_t startRegisterAddress, uint8_t lenght, const SpisInstanceT* const pSpiInstance)
{
	if (pSpiInstance == NULL) return;
	if ((lenght != 0) && (data == NULL)) return;

	LL_SPI_SetDataWidth(pSpiInstance->spi, LL_SPI_DATAWIDTH_8BIT);

	/* Transmit start register/address */
	while (LL_SPI_IsActiveFlag_TXE(pSpiInstance->spi) == 0);
	LL_SPI_TransmitData8(pSpiInstance->spi, startRegisterAddress);
	/* Clear received byte to avoid RX overrun */
	while (LL_SPI_IsActiveFlag_RXNE(pSpiInstance->spi) == 0);
	(void)LL_SPI_ReceiveData8(pSpiInstance->spi);

	while (lenght-- != 0)
	{
		while (LL_SPI_IsActiveFlag_TXE(pSpiInstance->spi) == 0);
		LL_SPI_TransmitData8(pSpiInstance->spi, *data);
		data++;
		/* Read and discard received byte to keep RX FIFO empty */
		while (LL_SPI_IsActiveFlag_RXNE(pSpiInstance->spi) == 0);
		(void)LL_SPI_ReceiveData8(pSpiInstance->spi);
	}

	while (LL_SPI_IsActiveFlag_BSY(pSpiInstance->spi) == 1);
}

void Spi_BeginComunition(gpio_pins_e cs)
{
	GPIO_RESETPIN(cs);
}

void Spi_ReadSynchronous(uint8_t* data, uint8_t startRegisterAddress, uint8_t lenght, const SpisInstanceT* const pSpiInstance)
{
	LL_SPI_SetDataWidth(pSpiInstance->spi, LL_SPI_DATAWIDTH_8BIT);

	/* send register address */
	LL_SPI_TransmitData8(pSpiInstance->spi, startRegisterAddress);
	while (!LL_SPI_IsActiveFlag_TXE(pSpiInstance->spi));

	/* read the first (garbage) byte produced by sending the address */
	while (!LL_SPI_IsActiveFlag_RXNE(pSpiInstance->spi));
	(void)LL_SPI_ReceiveData8(pSpiInstance->spi);

	/* read requested bytes */
	while (lenght-- != 0)
	{
		LL_SPI_TransmitData8(pSpiInstance->spi, 0xFF);
		while (!LL_SPI_IsActiveFlag_TXE(pSpiInstance->spi));
		while (!LL_SPI_IsActiveFlag_RXNE(pSpiInstance->spi));
		*data++ = LL_SPI_ReceiveData8(pSpiInstance->spi);
	}

	/* ensure transfer fully finished */
	while (LL_SPI_IsActiveFlag_BSY(pSpiInstance->spi) == 1);
}

void Spi_StopComunication(gpio_pins_e cs)
{
	GPIO_SETPIN(cs);
}

void Spi_ChangeBaudRate(uint32_t baudRate, const SpisInstanceT* const pSpiInstance)
{
	LL_SPI_SetBaudRatePrescaler(pSpiInstance->spi, baudRate);
}

void SPI1_IRQHandler(void)
{
	if (LL_SPI_IsActiveFlag_RXNE(SPI1) == true)
	{
//		Flash_DataReceivedCallback(LL_SPI_ReceiveData8(SPI1));
	}
}
