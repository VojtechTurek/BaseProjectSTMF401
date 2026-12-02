/*
 * timer.c
 *
 *  Created on: 12. 10. 2018
 *      Author: Priesol Vladimir
 */

#include "timer.h"
#include "stm32f4xx.h"

static volatile uint32_t nDelayTimer;
static volatile uint32_t g_nTicks = 0;
static volatile uint32_t g_nTicks_s = 0;

PtrSysTickCallback pSysTickCallback = 0;

void Timer_Init()
{
	SystemCoreClockUpdate();
	if (SysTick_Config(SystemCoreClock / 1000))
	{
	/* Capture error */
	while (1);
	}
}

void Timer_Delay_ms(uint32_t delay_ms)
{
	nDelayTimer = delay_ms;
	while (nDelayTimer)
	{
	__WFI();
	}
}

uint32_t Timer_GetTicks_ms() 
{
	return g_nTicks;
}

uint32_t Timer_GetTicks_s()
{
	return g_nTicks_s;
}

void Timer_SetSysTickCallback(PtrSysTickCallback pFunction)
{
	pSysTickCallback = pFunction;
}

void SysTick_Handler(void)
{
	g_nTicks++;

	if ((g_nTicks % 1000) == 0)
	{
		g_nTicks_s++;
	}

	if (nDelayTimer)
	{
		nDelayTimer--;
	}

	if (pSysTickCallback)
	{
		pSysTickCallback();
	}
}
