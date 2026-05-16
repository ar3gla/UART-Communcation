# CECS 447 – Project 2: UART Serial Communication

**Course:** CECS 447 - Embedded Systems III  
**Project:** Project 2 – Two-MCU UART Communication System  
**Instructor:** Min He  
**Author:** Alfredo Regla  
**Institution:** California State University, Long Beach

---

## Overview

A two-microcontroller serial communication system built on a pair of TM4C123 LaunchPad boards. The system implements three UART-based communication modes using interrupt-driven I/O, hardware PWM, and GPIO state machines.

**MCU1** acts as master; **MCU2** listens and responds. Both boards communicate with separate PC terminals and with each other over a dedicated UART link.

### Modes

| Mode | Description |
|------|-------------|
| Mode 1 | Control RGB LED color and brightness from PC Terminal 1 |
| Mode 2 | Color-wheel game — cycle colors with SW2, send to MCU2 with SW1 |
| Mode 3 | Live back-and-forth chat between both PC terminals |

---

## Repository Structure

```
├── src/
│   ├── module_test.c         # Module-level test harness
│   ├── startup.s             # TM4C123 startup assembly
│   ├── tm4c123gh6pm.h        # TM4C123 register definitions
│   ├── drivers/
│   │   ├── gpio.c / gpio.h
│   │   ├── pll.c / pll.h
│   │   ├── pwm.c / pwm.h
│   │   ├── uart0_mcu1.c      # UART0 driver for MCU1
│   │   ├── uart0_mcu2.c      # UART0 driver for MCU2
│   │   ├── uart4_mcu1.c      # MCU1-to-MCU2 UART link
│   │   ├── uart5_mcu2.c      # MCU2-to-MCU1 UART link
│   │   ├── uart_mcu1.h
│   │   └── uart_mcu2.h
│   └── modules/
│       ├── main_mcu1.c / main_mcu2.c
│       ├── modes_mcu1.c / modes_mcu2.c
│       └── modes_mcu1.h / modes_mcu2.h
├── keil/
│   ├── Project.uvprojx       # Keil MDK project file
│   └── Project.uvoptx        # Keil options file
├── docs/
│   ├── step1_requirements.md
│   ├── step2_system_design.md
│   ├── step3_module_test_report.md
│   ├── step4_integration_report.md
│   └── ai_log.md
├── evidence/
│   ├── Step3_ModuleTests/
│   ├── Step4_Robustness/
│   └── Step5_Final_Demo/
│       └── evidence.md
└── report/
    └── project_report.md
```

---

## Hardware

- 2× TM4C123GH6PM LaunchPad boards
- 2× PC terminals (Tera Term or similar)
- UART connections: MCU1 UART4 TX → MCU2 UART5 RX (and reverse)
