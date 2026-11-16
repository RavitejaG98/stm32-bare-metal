# STM32 Bare-Metal

Bare-metal firmware for STM32 microcontrollers, written in C with direct register access. It uses no HAL and no CubeMX-generated code. Peripheral registers are accessed through raw memory addresses taken from the reference manual.

## Target

| Item        | Value                                              |
|-------------|----------------------------------------------------|
| MCU         | STM32F401RBTx (ARM Cortex-M4F)                     |
| Memory      | 128 KB Flash @ `0x08000000`, 64 KB RAM @ `0x20000000` |
| Clock       | 16 MHz internal HSI (reset default, no PLL setup)  |
| IDE         | Keil µVision 5 (MDK-ARM)                           |
| Device pack | Keil.STM32F4xx_DFP 2.17.1                          |
| Debugger    | ST-Link (STSW-LINK009 driver)                      |

## Repository layout

```
stm32-bare-metal/
├── f401-custom/
│   └── systick/                 # SysTick-timed LED blink
│       ├── main.c               # Application source
│       ├── systickTest.uvprojx  # Keil project
│       ├── RTE/Device/...       # Startup file + system_stm32f4xx.c (from Keil RTE)
│       └── DebugConfig/         # Debugger settings
└── README.md
```

## Projects

### `f401-custom/systick` — SysTick LED blink

Blinks a red LED on **PB13**, using the Cortex-M4 SysTick timer as a polled delay. Interrupts are not used.

**Registers used**

| Register      | Address      | Purpose                                         |
|---------------|--------------|-------------------------------------------------|
| `RCC_AHB1ENR` | `0x40023830` | Bit 1 enables the GPIOB clock                   |
| `GPIOB_MODER` | `0x40020400` | Bits 27:26 = `01` set PB13 as an output         |
| `GPIOB_ODR`   | `0x40020414` | Bit 13 toggles the LED                          |
| `STK_CTRL`    | `0xE000E010` | `0x5` = enable, processor clock, no interrupt   |
| `STK_LOAD`    | `0xE000E014` | Reload value `0xFFFFFF` (24-bit maximum)        |
| `STK_VAL`     | `0xE000E018` | Cleared to restart the count                    |

**How it works**

1. `red_LED_init()` turns on the GPIOB clock and sets PB13 as a general-purpose output.
2. `init_systick()` loads `0xFFFFFF` and starts SysTick on the 16 MHz core clock.
3. The main loop polls `COUNTFLAG` (bit 16 of `STK_CTRL`). Reading the register clears the flag, so each time the counter reaches zero the LED toggles once.

**Timing:** 16,777,216 ticks / 16 MHz ≈ **1.05 s** per toggle, so one full on-off blink takes about 2.1 s.

**Build result:** 0 errors, 0 warnings. Code = 456 B, RO-data = 420 B, ZI-data = 1632 B.

To change the blink rate, change `STK_LOAD`. For example, `16000000 - 1` gives exactly 1 s per toggle and `8000000 - 1` gives 0.5 s. The value must fit in 24 bits, so the maximum is `0xFFFFFF`.

## Building and flashing

1. **Install the toolchain**
   - Keil MDK-ARM v5
   - The `Keil.STM32F4xx_DFP` pack (Pack Installer → File → Import)
   - The ST-Link USB driver (STSW-LINK009)
2. Open the project's `.uvprojx` file (for example `f401-custom/systick/systickTest.uvprojx`) in µVision.
3. **Build** with `F7`.
4. **Flash**: under *Options for Target → Debug*, select **ST-Link Debugger**, then press `F8` to download.

## Adding a new project

1. Create a folder under `f401-custom/`.
2. In µVision, choose *Project → New µVision Project* and select **STM32F401RBTx**.
3. In *Manage Run-Time Environment*, enable **CMSIS → CORE** and **Device → Startup**.
4. Add `main.c` and write to the registers directly, as in the `systick` project.

## Peripherals covered

- [x] GPIO (output, PB13)
- [x] SysTick (polled delay)
- [ ] PWM (timers)
- [ ] ADC (single conversion + interrupt)
- [ ] UART
- [ ] LCD
- [ ] Wi-Fi module (AT commands over UART)

## References

- RM0368: STM32F401xB/C/D/E Reference Manual (RCC and GPIO registers)
- PM0214: Cortex-M4 Programming Manual (SysTick registers, section 4.5)
- STM32F401 datasheet
