# STM32F4xx LL library

Low-layer (LL) knihovna pro STM32F401, převzatá z oficiálních ST repozitářů
(STM32CubeF4). Slouží k přímému ovládání periferií přes registry s tenkou
inline vrstvou – bez HAL.

## Obsah

```
LL_LIBRARY/
├── CMSIS/
│   ├── Include/                                  # CMSIS Core (core_cm4.h, cmsis_gcc.h, ...)
│   └── Device/ST/STM32F4xx/
│       ├── Include/                              # stm32f4xx.h, stm32f401xc.h, system_stm32f4xx.h
│       └── Source/Templates/system_stm32f4xx.c   # SystemInit, SystemCoreClock
├── STM32F4xx_HAL_Driver/
│   ├── Inc/                                      # stm32f4xx_ll_*.h
│   └── Src/                                      # stm32f4xx_ll_*.c
└── LICENSE.md
```

## Zdroj a verze

| Část | Repozitář | Commit |
|------|-----------|--------|
| CMSIS Core | `STMicroelectronics/STM32CubeF4` (`Drivers/CMSIS/Include`) | `94895b5f5f42` |
| CMSIS Device F4 | `STMicroelectronics/cmsis_device_f4` | `8c79dcf2f1d8` |
| LL / HAL Driver | `STMicroelectronics/stm32f4xx_hal_driver` | `6ef30cf0ef6c` |

## Zapojení do projektu

Knihovna je zaregistrovaná v `Code/Base/CMakeLists.txt`:

- **Include cesty**
  - `LL_LIBRARY/CMSIS/Include`
  - `LL_LIBRARY/CMSIS/Device/ST/STM32F4xx/Include`
  - `LL_LIBRARY/STM32F4xx_HAL_Driver/Inc`
- **Definované symboly**
  - `STM32F401xC` – výběr zařízení (STM32F401RC, 256 KB Flash / 64 KB RAM)
  - `USE_FULL_LL_DRIVER` – aktivuje LL `.c` soubory
- **Zdroje**
  - `system_stm32f4xx.c`
  - `stm32f4xx_ll_*.c` pro periferie dostupné na STM32F401 (ADC, CRC, DMA,
    EXTI, GPIO, I2C, PWR, RCC, RTC, SPI, TIM, USART, UTILS)
  - hlavičky všech LL modulů jsou k dispozici bez ohledu na to, zda má daný
    model danou periferii

## Použití

```c
#include "stm32f4xx.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_rcc.h"
#include "stm32f4xx_ll_utils.h"

/* Příklad: PA5 jako výstup */
LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_5, LL_GPIO_MODE_OUTPUT);
LL_GPIO_SetPinOutputType(GPIOA, LL_GPIO_PIN_5, LL_GPIO_OUTPUT_PUSHPULL);
LL_GPIO_SetPinSpeed(GPIOA, LL_GPIO_PIN_5, LL_GPIO_SPEED_FREQ_LOW);
```

Pro použití `assert_param` (volitelné) definujte `USE_FULL_ASSERT` a doplňte
`stm32_assert.h` do složky `Code/Base/Inc`.

## Poznámky

- `SystemInit()` z CMSIS šablony nastaví pouze FPU a tabulku vektorů. Takt
  procesoru je potřeba nakonfigurovat pomocí `LL_RCC_*` (výchozí
  `SystemCoreClock` je 16 MHz z HSI).
- LL ovladače pro **USB, SDMMC, FMC a FSMC** nejsou zahrnuté – v oficiálním
  balíčku závisí na HAL (`stm32f4xx_hal_def.h`) a pro čisté LL je nelze
  zkompilovat samostatně. Pro USB tak použijte HAL PCD, nebo si je doplňte
  včetně potřebných HAL souborů.
- Pro jiný model STM32F4 (např. F401xE, F411) je potřeba doplnit odpovídající
  device header a změnit `STM32F401xC` v `CMakeLists.txt`.
