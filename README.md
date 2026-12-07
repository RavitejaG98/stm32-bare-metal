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
│   ├── lcd/                     # 16x2 LCD driver + demo
│   │   ├── lcd.h / lcd.c        # HD44780 4-bit driver
│   │   ├── main.c               # Demo: prints two lines
│   │   └── lcd.uvprojx          # Keil project (uses ../systick/systick.c)
│   ├── adc/                     # ADC1 driver + LM35 demo
│   │   ├── adc.h / adc.c        # Reusable ADC1 driver (any channel)
│   │   ├── main.c               # Demo: LM35 on PC0 -> temperature on the LCD
│   │   └── adc.uvprojx          # Keil project (uses ../lcd and ../systick)
│   ├── uart/                    # USART driver + echo demo
│   │   ├── uart.h / uart.c      # Reusable driver (USART1/2/6, interrupt RX)
│   │   ├── main.c               # Demo: line echo on USART2, 115200 8N1
│   │   └── uart.uvprojx         # Keil project
│   ├── esp8266/                 # ESP8266 AT-command driver (no demo; see swms)
│   │   └── esp8266.h / esp8266.c
│   └── swms/                    # Smart Weather Monitoring System
│       ├── main.c               # LM35 -> LCD + server every 5 s
│       ├── swms_config.h        # Wi-Fi, server and KM ID settings
│       └── swms.uvprojx         # Keil project (uses all the shared drivers)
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

### `f401-custom/adc` — ADC1 driver

A reusable ADC1 driver (`adc.h` / `adc.c`) for single, software-started, 12-bit conversions on any channel, polled with no interrupts. The demo reads an **LM35 on PC0** and shows the temperature on the LCD every 500 ms.

**API**

```c
void     adc_init(void);                                    /* ADC1 on, PCLK2/4, 12-bit, right-aligned */
void     adc_channel_init(uint8_t channel, uint8_t sample_time); /* pin -> analog + sample time   */
uint16_t adc_read(uint8_t channel);                         /* one conversion, 0..4095                 */
uint16_t adc_read_avg(uint8_t channel, uint8_t count);      /* average of 'count' conversions          */
uint32_t adc_to_mv(uint16_t raw);                           /* raw -> millivolts (ADC_VREF_MV)         */
void     adc_stop(void);                                    /* ADON = 0                                */
```

`adc.h` also names every channel and sample time, so code reads clearly: `adc_channel_init(ADC_CH10_PC0, ADC_SMP_480)`.

| Channels | Pins | Notes |
|----------|------|-------|
| 0–7      | PA0–PA7 | `adc_channel_init` turns on the GPIO clock and sets analog mode |
| 8–9      | PB0–PB1 | PB0/PB1 are also LCD data lines on this board, so don't use both |
| 10–15    | PC0–PC5 | LM35 demo uses PC0 (channel 10) |
| 16       | —       | Internal temperature sensor (`ADC_CH_TEMP`) |
| 17       | —       | Internal reference VREFINT (`ADC_CH_VREFINT`) |
| 18       | —       | VBAT / 4 (`ADC_CH_VBAT`) |

Things to know:
- Use a long sample time (`ADC_SMP_480`) for slow, high-impedance sources such as pots, the LM35 and NTCs. Use short ones only for fast, low-impedance signals.
- `adc_to_mv()` assumes VDDA = 3.3 V. If yours is different, define `ADC_VREF_MV`, e.g. `ADC_VREF_MV=3000`.
- LM35: 10 mV per °C, so °C = mV / 10. The demo averages 16 readings to steady the value.
- The driver writes registers directly and needs no other files, so any project can use it.

**Using the driver in another project** (same as SysTick):

1. Add `..\adc\adc.c` to the Keil source group.
2. Add `..\adc` under *Options for Target → C/C++ → Include Paths*.
3. `#include "adc.h"`, then call `adc_init()` and `adc_channel_init()` once before `adc_read()`.

**Registers used**

| Register      | Address      | Purpose                                              |
|---------------|--------------|------------------------------------------------------|
| `RCC_APB2ENR` | `0x40023844` | Bit 8 enables the ADC1 clock                         |
| `RCC_AHB1ENR` | `0x40023830` | Bits 0–2 enable the GPIOA/B/C clocks                 |
| `GPIOx_MODER` | `0x40020000` / `0400` / `0800` | `11` = analog mode for the channel's pin |
| `ADC_CCR`     | `0x40012304` | `ADCPRE` = /4, `TSVREFE` / `VBATE` for internal channels |
| `ADC1_CR1`    | `0x40012004` | `RES` = 00, 12-bit                                   |
| `ADC1_CR2`    | `0x40012008` | `ADON`, `SWSTART`, single conversion, right-aligned  |
| `ADC1_SMPR1/2`| `0x4001200C` / `0x40012010` | Sample time per channel (3 bits each) |
| `ADC1_SQR1/3` | `0x4001202C` / `0x40012034` | 1 conversion; `SQ1` = channel to convert |
| `ADC1_SR`     | `0x40012000` | Bit 1 `EOC`, conversion finished                     |
| `ADC1_DR`     | `0x4001204C` | Result; reading it clears `EOC`                      |

**Build result:** 0 errors, 0 warnings. Code = 2348 B, RO-data = 436 B, RW-data = 48 B, ZI-data = 1632 B.

### `f401-custom/uart` — USART driver

A reusable USART driver (`uart.h` / `uart.c`) for USART1, USART2 and USART6, and a demo that echoes typed lines back on USART2 at 115200 8N1. Transmit is polled; receive is interrupt-driven into a ring buffer per port. It has no other dependencies, so it needs no SysTick.

| Port     | Peripheral | TX  | RX   | AF  | Bus  | Typical use |
|----------|------------|-----|------|-----|------|-------------|
| `UART_1` | USART1     | PA9 | PA10 | AF7 | APB2 | Spare |
| `UART_2` | USART2     | PA2 | PA3  | AF7 | APB1 | PC terminal (ST-Link VCP / USB-TTL) |
| `UART_6` | USART6     | PC6 | PC7  | AF8 | APB2 | ESP8266 Wi-Fi module |

**API**

```c
void     uart_init(uint8_t port, uint32_t baud);
void     uart_deinit(uint8_t port);
void     uart_putc(uint8_t port, char c);
void     uart_puts(uint8_t port, const char *s);
void     uart_write(uint8_t port, const uint8_t *buf, uint32_t len);
void     uart_flush(uint8_t port);                 /* wait for TC */
int      uart_available(uint8_t port);             /* 1 if the RX buffer has a byte */
char     uart_getc(uint8_t port);                  /* blocking                      */
void     uart_rx_clear(uint8_t port);              /* drop buffered bytes           */
int      uart_rx_overflow(uint8_t port);           /* 1 if bytes were dropped       */
uint32_t uart_readline(uint8_t port, char *buf, uint32_t size, int echo);
```

Things to know:
- Every function takes the port number, so one driver serves all three USARTs at once, e.g. a terminal on `UART_2` and an ESP8266 on `UART_6`.
- The baud rate is computed as `BRR = (pclk + baud/2) / baud`. At 16 MHz and 115200 that gives `0x8B`. If you set up the PLL, define `UART_APB1_HZ` / `UART_APB2_HZ` under *Options for Target → C/C++ → Define*.
- `uart_readline` ends a line on `\r` or `\n`, handles `\r\n`, supports backspace, and never writes past `size - 1` characters.
- Received bytes are stored by `USARTx_IRQHandler` in a `UART_RX_SIZE` (default 256, power of 2) ring buffer, so nothing is lost while `main()` is busy. `uart.c` defines `USART1/2/6_IRQHandler`, so don't define your own.
- Transmit is still polled and blocking.

To use it in another project, add `..\uart\uart.c` and put `..\uart` on the include path, the same way as the SysTick driver.

**Registers used**

| Register      | Offset / address | Purpose |
|---------------|------------------|---------|
| `RCC_APB1ENR` | `0x40023840` | Bit 17 USART2 clock |
| `RCC_APB2ENR` | `0x40023844` | Bit 4 USART1, bit 5 USART6 clock |
| `GPIOx_MODER` / `AFRL` / `AFRH` / `PUPDR` | `0x00` / `0x20` / `0x24` / `0x0C` | Alternate function + pull-up on TX/RX |
| `USART_SR`    | `+0x00` | `RXNE` (5), `TC` (6), `TXE` (7) |
| `USART_DR`    | `+0x04` | Data in / out |
| `USART_BRR`   | `+0x08` | Baud rate: mantissa (15:4) + fraction (3:0) |
| `USART_CR1`   | `+0x0C` | `RE` (2), `TE` (3), `RXNEIE` (5), `UE` (13) |
| `NVIC_ISERn` / `ICERn` | `0xE000E100` / `0xE000E180` | Enable / disable IRQ 37 (USART1), 38 (USART2), 71 (USART6) |

**Build result:** 0 errors, 0 warnings. Code = 1368 B, RO-data = 420 B, RW-data = 0 B, ZI-data = 2424 B.

### `f401-custom/esp8266` — ESP8266 Wi-Fi driver

An AT-command driver (`esp8266.h` / `esp8266.c`) for an ESP8266 in station mode with one TCP connection. It uses `..\uart` for the serial link and `systick_millis()` from `..\systick` for timeouts. It has no demo of its own; `swms` is the example.

```c
void        esp_init(uint8_t port, uint32_t baud, uint8_t debug_port);
int         esp_start(void);                              /* AT x3, ATE0, CWMODE=1, CIPMUX=0 */
int         esp_join(const char *ssid, const char *pass); /* AT+CWJAP                      */
int         esp_tcp_send(const char *host, uint16_t port, const char *data, uint32_t len);
int         esp_cmd(const char *cmd, const char *expected, uint32_t timeout_ms);
int         esp_wait(const char *expected, uint32_t timeout_ms);
const char *esp_reply(void);
```

- Every call has a timeout and returns `ESP_OK` or an `ESP_ERR_...` code, so a missing module or wrong password never hangs the program.
- `esp_cmd` stops early on `ERROR` or `FAIL`, and clears old bytes first so a stale `OK` can't match.
- `esp_tcp_send` does `CIPSTART` → `CIPSEND=len` → waits for `>` → sends the data → waits for `SEND OK` → `CIPCLOSE`.
- Pass a `UART_x` port as `debug_port` to copy every ESP reply to a PC terminal.

### `f401-custom/swms` — Smart Weather Monitoring System

Reads the LM35 every 5 s, shows the temperature on the LCD and sends it to the Kernel Masters server through the ESP8266. It is built only from the shared drivers: `..\adc`, `..\lcd`, `..\uart`, `..\systick` and `..\esp8266`. Only `main.c` and `swms_config.h` live in the folder.

| Part     | Pins                      | Driver |
|----------|---------------------------|--------|
| LM35     | PC0 (ADC1 channel 10)     | `adc`  |
| LCD      | PB0–PB5, PB8              | `lcd`  |
| ESP8266  | USART6: PC6 TX, PC7 RX    | `esp8266` + `uart` |
| Debug    | USART2: PA2 TX, PA3 RX, 115200 | `uart` |

Set your Wi-Fi name, password and Kernel Masters ID in `swms_config.h` before flashing, and **don't commit your real Wi-Fi details**. The request sent is `GET /page.php?temp=<whole deg C>&hum=0&dev=<KM_ID>`.

**Build result:** 0 errors, 0 warnings. Code = 5574 B, RO-data = 454 B, RW-data = 56 B, ZI-data = 2680 B.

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
- [x] ADC (single conversion, polled; LM35 on PC0)
- [x] UART (USART1/2/6, interrupt-driven receive)
- [x] LCD (HD44780 16x2, 4-bit)
- [x] Wi-Fi module (ESP8266, AT commands over UART)
- [x] SWMS application (LM35 + LCD + ESP8266 upload)

## References

- RM0368: STM32F401xB/C/D/E Reference Manual (RCC and GPIO registers)
- PM0214: Cortex-M4 Programming Manual (SysTick registers, section 4.5)
- STM32F401 datasheet
