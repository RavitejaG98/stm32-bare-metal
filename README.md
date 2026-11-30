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
│   ├── systick/                 # SysTick driver + LED demo
│   │   ├── systick.h            # Driver API (other projects include this)
│   │   ├── systick.c            # Driver implementation + SysTick_Handler
│   │   ├── main.c               # Demo: blinks PB13 using any of the 4 modes
│   │   ├── systickTest.uvprojx  # Keil project
│   │   ├── RTE/Device/...       # Startup file + system_stm32f4xx.c (from Keil RTE)
│   │   └── DebugConfig/         # Debugger settings
│   └── lcd/                     # 16x2 LCD driver + demo
│       ├── lcd.h / lcd.c        # HD44780 4-bit driver
│       ├── main.c               # Demo: prints two lines
│       └── lcd.uvprojx          # Keil project (uses ../systick/systick.c)
└── README.md
```

## Projects

### `f401-custom/systick` — SysTick driver

A reusable SysTick timer driver (`systick.h` / `systick.c`) and a demo that blinks a red LED on **PB13** every 500 ms.

**API**

```c
void     systick_delay_us(uint32_t us);                            /* 1 polling one-shot    */
void     systick_oneshot_us(uint32_t us, void (*cb)(void));        /* 2 interrupt one-shot  */
void     systick_poll_start(uint32_t period_ms);                   /* 3 polling periodic    */
int      systick_poll_expired(void);                               /*   returns 1 per period */
void     systick_tick_start(uint32_t period_ms, void (*cb)(void)); /* 4 interrupt periodic  */
uint32_t systick_millis(void);
void     systick_stop(void);
```

| Mode | Function | Blocks? | How it works |
|------|----------|---------|--------------|
| 1 Polling one-shot | `systick_delay_us` | Yes | Busy-waits on `COUNTFLAG`. Delays over 1.05 s are split into 24-bit chunks. |
| 2 Interrupt one-shot | `systick_oneshot_us` | No | Calls `cb` once from `SysTick_Handler`. Long waits are chained in chunks. |
| 3 Polling periodic | `systick_poll_start` + `systick_poll_expired` | No | Free-running counter. `systick_poll_expired()` returns 1 once per period. |
| 4 Interrupt periodic | `systick_tick_start` | No | 1 ms interrupt that counts up to `period_ms`, then calls `cb`. |

Things to know:
- SysTick is one timer, so **only one mode runs at a time**. Starting a mode, including `systick_delay_us`, stops the previous one.
- Callbacks run **inside the interrupt**, so keep them short. A one-shot callback may start a new one-shot to re-arm itself.
- `systick_millis()` counts ms since `systick_tick_start()` (1 ms resolution) or `systick_poll_start()` (advances only when `systick_poll_expired()` is called).
- In poll mode, call `systick_poll_expired()` more often than once per period. If two periods pass between calls, only one is reported.
- At 16 MHz, one counter wrap is at most 2²⁴ ticks ≈ 1.05 s. The driver handles longer times for you.

**Demo:** set `DEMO` at the top of `main.c` to `1`–`4` to choose the mode that blinks the LED. It can also be set as a define in *Options for Target → C/C++*, e.g. `DEMO=2`.

**Build result (DEMO 4):** 0 errors, 0 warnings. Code = 808 B, RO-data = 436 B, RW-data = 48 B, ZI-data = 1632 B. Modes 1–3 also compile with no warnings.

**Using the driver in another project**

Reference the files in `f401-custom/systick/` instead of copying them, so every project uses the same driver and a fix only has to be made once. The `lcd` project does this.

1. In µVision, right-click the source group → *Add Existing Files* → `..\systick\systick.c` (and `systick.h` if you want it in the file tree).
2. Under *Options for Target → C/C++ → Include Paths*, add `..\systick`.
3. `#include "systick.h"` in your code.
4. If the core clock is not the 16 MHz HSI default, add a define under *Options for Target → C/C++ → Define*, e.g. `SYSTICK_CLK_HZ=84000000`. It must be a multiple of 1 MHz.
5. Don't define your own `SysTick_Handler()`, because `systick.c` provides it.

**Registers used**

| Register      | Address      | Purpose                                              |
|---------------|--------------|------------------------------------------------------|
| `STK_CTRL`    | `0xE000E010` | Enable (bit 0), interrupt (bit 1), CPU clock (bit 2), `COUNTFLAG` (bit 16) |
| `STK_LOAD`    | `0xE000E014` | Reload value, 24 bits                                |
| `STK_VAL`     | `0xE000E018` | Current count. Writing it clears the count and `COUNTFLAG` |
| `SCB_ICSR`    | `0xE000ED04` | Bit 25 `PENDSTCLR` clears a pending SysTick interrupt in `systick_stop()` |
| `RCC_AHB1ENR` | `0x40023830` | Bit 1 enables the GPIOB clock (demo)                 |
| `GPIOB_MODER` | `0x40020400` | Bits 27:26 = `01` set PB13 as an output (demo)       |
| `GPIOB_ODR`   | `0x40020414` | Bit 13 toggles the LED (demo)                        |

### `f401-custom/lcd` — 16x2 LCD

An HD44780 16x2 LCD driver in 4-bit mode (`lcd.h` / `lcd.c`) and a demo that prints `Hello,` on line 1 and a name on line 2.

| LCD pin | MCU pin  |
|---------|----------|
| D4–D7   | PB0–PB3  |
| RS      | PB4      |
| RW      | PB5 (held low, write-only) |
| EN      | PB8      |

The driver's delays use `systick_millis()` from the shared SysTick driver in `../systick`. It isn't a copy: the Keil project builds `..\systick\systick.c` and has `..\systick` on its include path. Call `systick_tick_start()` before `lcd_init()` so the 1 ms tick is running.

API: `lcd_gpio_init`, `lcd_init`, `lcd_cmd`, `lcd_data`, `lcd_print`, `lcd_goto(line, pos)`, `lcd_clear`.

**Build result:** 0 errors, 0 warnings. Code = 1164 B, RO-data = 436 B, RW-data = 48 B, ZI-data = 1632 B.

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
4. Add `main.c` and write to the registers directly, as in the `systick` project. To use SysTick, reference `..\systick\systick.c` as described above.

## Peripherals covered

- [x] GPIO (output, PB13)
- [x] SysTick (polled + interrupt, one-shot + periodic)
- [ ] PWM (timers)
- [ ] ADC (single conversion + interrupt)
- [ ] UART
- [x] LCD (HD44780 16x2, 4-bit)
- [ ] Wi-Fi module (AT commands over UART)

## References

- RM0368: STM32F401xB/C/D/E Reference Manual (RCC and GPIO registers)
- PM0214: Cortex-M4 Programming Manual (SysTick registers, section 4.5)
- STM32F401 datasheet
