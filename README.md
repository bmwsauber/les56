🧠 STM32 Bare-Metal Learning Project
====================================

This repository contains my hands-on learning project in **Embedded C (bare-metal)** using an STM32 microcontroller (STM32C0 series).

The goal of this project was to deeply understand low-level programming without using HAL/LL libraries, focusing on direct register manipulation and system-level concepts.

🚀 Features & What I Learned
----------------------------

### ⚙️ Low-Level Hardware Work

*   Direct work with memory-mapped registers
*   Using CMSIS (`stm32c0xx.h`) without HAL
*   Manual peripheral clock enabling (RCC)

    ATOMIC_SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN);

### 🔌 GPIO Configuration (from scratch)

*   Custom GPIO initialization (Mode, Pull, Speed)
*   Multi-pin configuration using bitmasks
*   Per-pin setup logic

    GPIO_InitParams.Pins = RED_LED_PIN | USER_GREEN_LED_PIN | BLUE_LED_PIN | GREEN_LED_PIN;

### 🧱 Custom Driver Architecture

*   Own lightweight GPIO driver
*   `GPIO_InitParams_t` struct
*   `GPIOPort_Init()` and `GPIOPin_Init()`
*   Reusable and scalable API design

### ⚡ Bit Manipulation & Register Safety

*   Bitwise operations (`<<`, `&`, `|`, `^`)
*   Masking techniques
*   Safe register updates using `ATOMIC_MODIFY_REG`

### ⏱ SysTick Timer & Interrupts

*   Manual SysTick configuration
*   1-second interrupt generation
*   Interrupt handler implementation

    void SysTick_Handler(void) {
    ToggleLed();
    }

### 🔁 Interrupt-Driven Design

*   No polling in main loop
*   Fully interrupt-based logic
*   Understanding ISR execution flow

### 💤 Low Power Concepts

*   Using `__WFI()` (Wait For Interrupt)
*   CPU sleep between interrupts
*   Basic power-efficient design

    __WFI();

### 🧩 Code Structure & Embedded Practices

*   Separation into `main.c` / `main.h`
*   Use of `typedef enum`
*   Struct-based configuration
*   Reusable embedded patterns

### 🧪 Debugging & Hardware Thinking

*   Understanding register-level behavior
*   Debugging bitmask and timing issues
*   Working with clock and interrupt systems

📦 What This Project Does
-------------------------

*   Initializes multiple GPIO pins
*   Configures SysTick (1 second interval)
*   Toggles LED inside interrupt
*   Uses sleep mode between interrupts

🛠 Tech Stack
-------------

*   **Language:** C (Embedded)
*   **Platform:** STM32C0
*   **Approach:** Bare-metal
*   **Toolchain:** GCC / GDB / OpenOCD

🎯 Key Takeaway
---------------

This project demonstrates the ability to work close to hardware, write structured embedded code, and understand MCU internals such as registers, interrupts, and clocks.

📌 Future Improvements
----------------------

*   EXTI (external interrupts)
*   UART driver (bare-metal)
*   Timers (TIMx)
*   Simple scheduler / RTOS concepts