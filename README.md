# 🚗 AUTOSAR MCAL – STM32F103C8T6

<p align="center">
  <img src="https://img.shields.io/badge/MCU-STM32F103C8T6-blue?style=for-the-badge&logo=stmicroelectronics" />
  <img src="https://img.shields.io/badge/Standard-AUTOSAR%20MCAL-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Toolchain-arm--none--eabi--gcc-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Build-Makefile-red?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Simulator-Renode-purple?style=for-the-badge" />
</p>

---

## 📖 Overview

This project implements the **AUTOSAR MCAL (Microcontroller Abstraction Layer)** on the **STM32F103C8T6 (Cortex-M3)** microcontroller, focusing on the following low-level drivers:

| Module | Description |
|--------|-------------|
| **PORT Driver** | Initializes and configures GPIO pins following the AUTOSAR standard |
| **DIO Driver** | Reads and writes digital I/O channels following the AUTOSAR standard |
| **ADC Driver** | *(In development)* Reads analog input values |
| **PWM Driver** | *(In development)* Controls PWM duty cycle |

---

## 🗂️ Project Structure

```
Autosar_source/
├── src/
│   ├── main.c              # Application entry point
│   ├── PORT/
│   │   ├── Port.c          # PORT Driver implementation
│   │   └── Port.h          # PORT Driver interface
│   ├── DIO/
│   │   ├── Dio.c           # DIO Driver implementation
│   │   └── Dio.h           # DIO Driver interface
│   └── Config/
│       ├── Port_cfg.c      # PORT static configuration
│       └── Port_cfg.h      # PORT configuration header
├── platform/
│   ├── include/            # AUTOSAR standard types (Std_Types.h, ...)
│   ├── bsp/
│   │   ├── cmsis/          # CMSIS core files
│   │   ├── linker/         # Linker script (stm32f103.ld)
│   │   └── startup_stm32f10x_md.s  # Startup assembly code
│   ├── spl/
│   │   ├── inc/            # STM32 Standard Peripheral Library headers
│   │   └── src/            # STM32 SPL source files
│   └── debug/              # Semihosting & Renode simulation support
├── build/                  # Output directory (auto-generated)
├── Makefile                # Build system
└── README.md
```

---

## ⚙️ Requirements

### Toolchain
- **arm-none-eabi-gcc** ≥ 10.2 (GNU Arm Embedded Toolchain)
  - Download: https://developer.arm.com/downloads/-/gnu-rm
  - Default path: `C:/Program Files (x86)/GNU Arm Embedded Toolchain/`

### Flash Tool
- **OpenOCD** (via MSYS2/MinGW)
  ```
  C:\msys64\mingw64\bin\openocd.EXE
  ```
- **ST-Link** debugger + USB cable

### Simulator *(optional)*
- **Renode** – run and debug firmware without real hardware

---

## 🔌 Hardware Pin Mapping

| Pin | Direction | Description |
|-----|-----------|-------------|
| **PA0** | Output | LED indicator (toggled by button) |
| **PC13** | Input | Push button (active LOW, pull-down) |
| **PC0** | Analog In | ADC input – Channel 10 |
| **PA8** | PWM Out | LED brightness control via TIM1 CH1 |

---

## 🚀 Build & Flash

### Build firmware

```bash
# Standard build
make

# Build with Renode simulator support
make TARGET_ENV=renode

# Show firmware size info
make size
```

### Flash to STM32 (requires ST-Link)

```bash
make flash
```

### Generate disassembly listing

```bash
make list
```

### Clean build artifacts

```bash
# Remove current target artifacts
make clean

# Remove entire build directory
make clean-all
```

### Show available targets

```bash
make help
```

---

## 🖥️ Running on Renode Simulator

Renode allows you to run and debug the firmware on your PC without real hardware.

```bash
# Step 1: Build with Renode support
make TARGET_ENV=renode

# Step 2: Open Renode and load the platform description file
# Platform file: platform/debug/stm32f103_full.repl
```

---

## 📐 AUTOSAR MCAL Architecture

```
┌─────────────────────────────────────────┐
│            Application Layer            │
│   (main.c – LED toggle, button input)   │
├─────────────────────────────────────────┤
│           AUTOSAR MCAL Layer            │
│  ┌────────────┐  ┌────────────────────┐ │
│  │    PORT    │  │        DIO         │ │
│  │   Driver   │  │       Driver       │ │
│  └────────────┘  └────────────────────┘ │
├─────────────────────────────────────────┤
│     STM32 Standard Peripheral Library   │
│                  (SPL)                  │
├─────────────────────────────────────────┤
│        STM32F103C8T6 Hardware (MCU)     │
└─────────────────────────────────────────┘
```

---

## 📝 Notes

- This project follows the **AUTOSAR Classic Platform** specification for the MCAL layer
- ADC and PWM drivers are still under development
- Button debounce is handled in software via a counter (`BUTTON_DEBOUNCE_DELAY = 5000`)
- Compiler flags used: `-O2 -g3 -Wall -Wextra -ffreestanding -fno-builtin`

---

## 👤 Author

**DuongVu312** – Embedded / AUTOSAR Developer

---

## 📄 License

This project is intended for educational and learning purposes. Feel free to use and modify.
