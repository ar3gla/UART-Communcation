---

<div align="center">

# Project Report

---

California State University, Long Beach
Department of Computer Engineering & Computer Science

**Project Title:**
**Course:** CECS 447 - Embedded Systems III

**Project Number:** Project 2 - UART

**Team Number:** Group 7

**Instructor:** Min He

**Team Members:** Alfredo Regla

</div>

---

# Table of Contents

1. [Introduction](#1-introduction)
2. [Requirements & Constraints](#2-requirements--constraints)
3. [Design Alternatives & Architecture](#3-design-alternatives--architecture)
4. [System Architecture](#4-system-architecture)
5. [Module Implementation & Testing](#5-module-implementation--testing)
6. [System Integration & Validation](#6-system-integration--validation)
7. [Claim–Evidence–Reasoning (CER)](#7-claimevidence-reasoning-cer)
8. [Demonstration Summary](#8-demonstration-summary)
9. [Conclusion](#9-conclusion)
10. [References](#10-references)

---

# 1. Introduction

## 1.1 Project Objective

The goal of this project was to build a two-microcontroller serial communication system using a pair of TM4C123 LaunchPad boards. The system runs three different communication modes over UART at different baud rates — one for controlling an RGB LED from a PC terminal, one for a color-wheel game between the two boards, and one for a live chat room between two PC terminals. We used interrupt-driven I/O, hardware PWM, GPIO state machines, and had to keep both MCUs in sync throughout. The project also had a bunch of hard constraints around which baud rates and UART modules we were allowed to use.

## 1.2 System Overview

The setup has two TM4C123 boards — MCU1 and MCU2 — each hooked up to its own PC terminal. MCU1 is the master and kicks off everything. The two boards also talk to each other over a separate UART link. When the system boots, MCU1 shows a main menu on Terminal 1 and MCU2 just sits there waiting. Mode 1 lets the user pick LED colors and adjust brightness from Terminal 1 while MCU2 does nothing. Mode 2 is a color-wheel game where you cycle through eight colors with SW2 and pass your pick to the other board with SW1. Mode 3 is a back-and-forth chat between both terminals, and either board can exit by pressing SW1.

We drove the RGB LED brightness using hardware PWM Module 0 on Port F and handled all input through interrupts so nothing gets dropped.

---

# 2. Requirements & Constraints

## 2.1 Functional Requirements

### System Startup

- [x] **RQ-01** Display a welcome message and main menu on PC Serial Terminal 1 when the system boots up
- [x] **RQ-02** Display a welcome message and "Waiting for command from MCU1..." on PC Serial Terminal 2 at startup
- [x] **RQ-03** MCU1 is the master and always kicks off data communication
- [x] **RQ-04** The main menu has three mode options to choose from

### Mode 1: PC to MCU1 LED Control

- [x] **RQ-05** Display the Mode 1 menu with three options: pick a color, change brightness, or exit
- [x] **RQ-06** For option 1, the user types a single letter (r, g, b, y, c, p, w, or d) followed by enter; the LED switches to that color, a confirmation message is sent back, and the menu reappears
- [x] **RQ-07** Option 1 supports all eight colors: dark, red, green, blue, yellow, cyan, purple, and white
- [x] **RQ-08** For option 2, the user types a number from 0 to 100 followed by enter; that number becomes the PWM duty cycle, a confirmation message is sent back, and the menu reappears
- [x] **RQ-09** For option 3, Mode 1 exits and the main menu returns on PC Serial Terminal 1
- [x] **RQ-10** MCU2 stays idle the entire time Mode 1 is running
- [x] **RQ-11** PC Serial Terminal 2 keeps showing the waiting message the whole time Mode 1 is active

### Mode 2: MCU1 and MCU2 Color Wheel

- [x] **RQ-12** MCU1 initiates Mode 2 — Terminal 1 shows the color wheel instructions and Terminal 2 shows "Waiting for color code from MCU1..."
- [x] **RQ-13** When Mode 2 starts, MCU1 begins in the color wheel state with "Current color: Dark" displayed on Terminal 1
- [x] **RQ-14** When it is a MCU's turn, pressing SW2 steps through the color wheel one step at a time: Dark, Red, Green, Blue, Yellow, Cyan, Purple, White, then back to Dark
- [x] **RQ-15** Every time the color changes, the LED on that board updates to match
- [x] **RQ-16** Every time the color changes, the terminal for that MCU updates to show the new color
- [x] **RQ-17** When SW1 is pressed on MCU1, the current color is sent to MCU2, MCU1 goes into idle listen mode, and control passes to MCU2
- [x] **RQ-18** When SW1 is pressed on MCU2, the current color is sent to MCU1, MCU2 goes into idle listen mode, and control passes back to MCU1
- [x] **RQ-19** Both terminals update after each color is sent to reflect whose turn it is
- [x] **RQ-20** MCU1 and MCU2 keep alternating turns until the mode is exited
- [x] **RQ-21** MCU1's UART0 RX interrupt listens for the caret character (^) typed on Terminal 1 to exit Mode 2
- [x] **RQ-22** When Mode 2 ends, all LEDs on both boards turn off and both terminals return to the main menu

### Mode 3: Chat Room

- [x] **RQ-23** MCU1 starts the chat — Terminal 1 prompts for a message and Terminal 2 shows "Waiting for a message from MCU1..."
- [x] **RQ-24** A message under 20 characters is typed on Terminal 1 and ended with enter — MCU1 uses that enter as the trigger to forward the message to MCU2
- [x] **RQ-25** After a message is sent, both terminals update to display it
- [x] **RQ-26** After sending, the sender goes into listen mode and the other MCU gets ready to type
- [x] **RQ-27** MCU1 and MCU2 keep alternating sending and listening until someone exits
- [x] **RQ-28** If SW1 is pressed on either MCU at any point, both MCUs exit Mode 3 and both terminals return to the main menu

## 2.2 Design & Hardware Constraints

- [x] **CN-01** Two TM4C123 LaunchPads are required
- [x] **CN-02** A serial terminal app (Tera Term, PuTTY, or RealTerm) must be open on each PC
- [x] **CN-03** Each of the three serial links runs at a different baud rate
- [x] **CN-04** These baud rates are not allowed anywhere in the project: 115200, 38400, and 57600
- [x] **CN-05** These UART modules are not allowed anywhere in the project: UART1, UART2, and UART3
- [x] **CN-06** MCU1 uses UART0 to communicate with PC Serial Terminal 1
- [x] **CN-07** MCU2 uses UART0 to communicate with PC Serial Terminal 2
- [x] **CN-08** MCU1 and MCU2 use different UART modules for the MCU-to-MCU serial link
- [x] **CN-09** MCU1's UART0 RX interrupt is required to catch the caret (^) exit event in Mode 2
- [x] **CN-10** All chat room messages must be under 20 characters

> **AI Verification:** We ran our completed checklist against the project description using AI, which went through every item and confirmed everything was accurate and covered. All items came back correct.

---

# 3. Design Alternatives & Architecture

## 3.1 Design Alternative A

### Hardware Plan

- MCU1 UART0 (PA0/PA1) → PC Terminal 1 at 9600 baud
- MCU1 UART4 (PC4/PC5) → MCU2 at 19200 baud
- MCU2 UART0 (PA0/PA1) → PC Terminal 2 at 9600 baud
- MCU2 UART5 (PE4/PE5) → MCU1 at 19200 baud
- RGB LED on PF1 (Red), PF2 (Blue), PF3 (Green)
- Hardware PWM Module 0 on PF1, PF2, PF3
- SW1 = PF4, SW2 = PF0
- MCU1 UART4 TX → MCU2 UART5 RX and MCU1 UART4 RX → MCU2 UART5 TX

### Software Implementation Method

- **Mode 1:** Read UART0 one character at a time, parse on enter for a color letter or brightness number, update the LED, send confirmation back.
- **Mode 2:** SW2 fires a GPIO interrupt that steps the color wheel. SW1 sends the current color over UART4/UART5. MCU1 keeps a UART0 RX interrupt running to catch the `^` exit at any time.
- **Mode 3:** Buffer characters over UART0 until enter is pressed, then forward the whole message over UART4/UART5. SW1 on either board fires a GPIO interrupt to exit.
- **PWM:** Hardware PWM Module 0 drives PF1, PF2, PF3. Brightness percentage gets converted to a duty cycle and written straight to the PWM register.

### Risks & Tradeoffs

- **Risk:** Hardware PWM needs the PLL to be set up correctly first — wrong clock frequency breaks all the baud rate math.
- **Tradeoff:** Interrupt-driven input means more ISR coordination to manage, but nothing gets dropped.

---

## 3.2 Design Alternative B

### Hardware Plan

- Same UART and pin assignments as Design A
- SysTick timer used to do software PWM instead of hardware PWM

### Software Implementation Method

- **Mode 1:** Poll UART0 in the main loop, parse on enter, update LED, echo confirmation.
- **Mode 2:** Poll SW2 in the main loop to step the color. Poll SW1 to send. MCU1 still uses a UART0 RX interrupt for the `^` exit.
- **Mode 3:** Poll UART0 until enter, forward message. Poll SW1 every loop iteration.
- **PWM:** SysTick fires at a high rate and a counter compares against a duty cycle variable to toggle the LED pins on and off.

### Risks & Tradeoffs

- **Risk:** Software PWM through SysTick burns a lot of CPU cycles and makes it easy to miss UART characters or button presses when timing gets tight.
- **Tradeoff:** Polling is simpler to write but falls apart when multiple peripherals need attention at the same time.

---

## 3.3 Design Comparison Table

| Criteria | Design A — Hardware PWM + Interrupts | Design B — Software PWM + Polling |
|----------|--------------------------------------|-----------------------------------|
| PWM Method | Hardware PWM Module 0 (PF1/PF2/PF3) | SysTick-based software PWM |
| Input Handling | Interrupt-driven (UART RX, GPIO) | Polled in main loop |
| CPU Overhead | Low — hardware handles timing | High — SysTick fires frequently |
| Risk of Missed Events | Very low | Moderate to high |
| Complexity | Higher (ISR coordination) | Lower (single-threaded flow) |
| Robustness | High | Moderate |
| Maintainability | Modular — each peripheral in its own ISR | Simpler but less modular |

## 3.4 Final Design Selection & Justification

We went with Design A.

Hardware PWM and interrupt-driven UART keep the CPU free and make sure nothing gets missed. Design B's SysTick PWM would've been constantly stealing CPU time, and polling-based input has real windows where a button press or UART character could slip through — especially in Mode 2 and Mode 3 where multiple things are happening at once. Design A pushes as much work as possible onto the hardware and keeps the main loop clean.

---

# 4. System Architecture

## 4.1 Block Diagram

<img width="548" height="405" alt="image" src="https://github.com/user-attachments/assets/d4266227-2cf0-4b50-bb8a-7d149820a8d5" />

## 4.2 Module Decomposition

We split the system into ten modules — five for each MCU — where each one has one clearly defined job.

**MCU1 Modules**

| Module Name | Responsibility | Assigned To |
|-------------|----------------|-------------|
| Modes_MCU1.c | Handles Mode 1 (LED color and brightness), Mode 2 (color wheel on MCU1's side), and Mode 3 (MCU1 starts the chat) | Alfredo Regla |
| UART_MCU1.c | Sets up UART0 for the PC link and UART4 for talking to MCU2; handles the RX interrupt that watches for the `^` exit in Mode 2 | Paris |
| GPIO_MCU1.c | Configures the RGB LED pins and both buttons on MCU1; handles SW1 and SW2 interrupts and controls the LED color | Gerald |
| PLL_MCU1.c | Sets up the MCU1 clock so the baud rate math works out | Adrian |
| MCU1_main.c | Entry point for MCU1 — runs all the inits, puts up the main menu, and routes into whatever mode the user picks | Adrian |

**MCU2 Modules**

| Module Name | Responsibility | Assigned To |
|-------------|----------------|-------------|
| Modes_MCU2.c | Handles Mode 2 (color wheel on MCU2's side), Mode 3 (MCU2's side of the chat), and the idle waiting state | Alfredo Regla |
| UART_MCU2.c | Sets up UART0 for the PC link and UART5 for talking to MCU1; handles all sending and receiving across all three modes | Paris |
| GPIO_MCU2.c | Configures the RGB LED pins and both buttons on MCU2; handles SW1 and SW2 interrupts and controls the LED color | Gerald |
| PLL_MCU2.c | Sets up the MCU2 clock so the baud rate math works out | Adrian |
| MCU2_main.c | Entry point for MCU2 — runs all the inits, puts up the waiting message, and sits until MCU1 sends a signal | Adrian |

## 4.3 Call Graph

<img width="514" height="358" alt="image" src="https://github.com/user-attachments/assets/c171ce57-2ed3-4710-bb43-5dbfd50b8776" />

## 4.4 Data Flow Diagram

<img width="521" height="312" alt="image" src="https://github.com/user-attachments/assets/1682a1ac-30d3-4550-a706-ccbd31d5915b" />

## 4.5 Software Flowchart

<img width="544" height="634" alt="image" src="https://github.com/user-attachments/assets/93545025-c5cf-4d50-9e0c-d5161734c55b" />

---

# 5. Module Implementation & Testing

## 5.1 Module List and Responsibility

All ten modules are listed in Section 4.2 with their full descriptions. Each one was written and tested on its own before we brought everything together.

## 5.2 Module Test Strategy

We wrote a dedicated test function for each module and ran it in isolation before integrating anything:

- **PLL_Test(void):** Checked the 50 MHz clock by watching the LED blink rate and making sure UART strings showed up correctly at the right baud rate.
- **GPIO_Test(void):** Verified that SW1 and SW2 interrupts triggered correctly and that all eight LED colors cycled through in the right order.
- **UART0_Test(void):** Sent a known test string to the terminal and checked the echo. Also tested ring buffer boundary conditions.
- **UART4_Test(void):** Had MCU1 send two test strings to MCU2 and verified MCU2 echoed them back correctly.
- **PWM_Test(void):** Held the LED at 50% for two seconds, then stepped brightness from 0% to 100% in 10% increments and checked that each step looked right.

## 5.3 Module Test Summary Table

| Module | Test ID | Test Type | Evidence Reference |
|--------|---------|-----------|-------------------|
| GPIO_MCU1.c / GPIO_MCU2.c | GPIO_Test(void) | Interrupt + SW Detection | project2.gpiotest.mov |
| GPIO_MCU1.c / GPIO_MCU2.c | GPIO_Test(void) | LED Color Cycling | project2.gpiotest.mov |
| PWM_MCU1.c | PWM_Test(void) | Hardware PWM Duty Cycle | project2.pwmtest.mov |
| UART_MCU1.c / UART_MCU2.c | UART0_Test(void) | UART0 Terminal Communication | project2.uart0 |
| UART_MCU1.c / UART_MCU2.c | UART4_Test(void) | UART4 MCU-to-MCU Link | project2.uart4 |
| UART_MCU1.c | UART0_Test(void) | Ring Buffer Boundary | project2.uart0 |
| PLL_MCU1.c / PLL_MCU2.c | PLL_Test(void) | Clock Frequency Verification | project2.plltest.mov |
| MCU1_main.c / MCU2_main.c | — | FSM State Transitions | project2.uart0, project2.uart4 |

### Normal Test Cases

**PLL testing:**
- LED blinks at ~100ms interval to verify 50MHz clock → blink observed at correct rate
- UART0 sends string at 230400 baud → string appears correctly on terminal

**GPIO switch testing:**
- SW2 pressed → LED cycles to next color in color wheel
- SW1 pressed → sw1Pressed flag set, main loop exits current mode

**GPIO LED testing:**
- LED = DARK, RED, GREEN, BLUE, YELLOW, CYAN, PURPLE, WHITE → each color displayed for ~400ms
- All 8 colors cycle automatically in sequence → correct colors observed on board

**UART0 testing:**
- Send string "UART0 Test 1: if you see this string, PASS" to terminal → string appears correctly
- User types a string and presses enter → typed string echoed back correctly on terminal

**UART4 testing:**
- MCU1 sends "Hello MCU2" over UART4 → MCU2 receives and echoes back, MCU1 prints PASS
- MCU1 sends "Test message 2" over UART4 → MCU2 receives and echoes back, MCU1 prints PASS

**PWM testing:**
- LED at 50% duty cycle → LED observed at half brightness for 2 seconds
- LED ramped from 0% to 100% in steps of 10 → LED visibly increases in brightness each step

### Edge Case Tests

**PLL testing:**
- PLL_Init called twice → system recovers, UART0 still prints correctly

**GPIO switch testing:**
- SW1 and SW2 held simultaneously for 3 seconds → no crash or lockup, system continues normally

**UART0 testing:**
- User types exactly 31 characters (max length) → all characters received with no buffer overflow

**UART4 testing:**
- MCU1 sends `^` exit signal → MCU2 echoes `^` back, MCU1 confirms exit signal received correctly

**PWM testing:**
- Duty cycle set to 0% → LED fully off, minimum duty limit holds
- Duty cycle set to 101% → clamped to 100%, LED fully on, no undefined behavior

## 5.4 Team Assignment

| Module(s) | Assigned Team Member |
|-----------|----------------------|
| Modes_MCU1.c, Modes_MCU2.c | Alfredo Regla |
| UART_MCU1.c, UART_MCU2.c | Paris |
| GPIO_MCU1.c, GPIO_MCU2.c | Gerald |
| PLL_MCU1.c, PLL_MCU2.c, MCU1_main.c, MCU2_main.c | Adrian |

---

# 6. System Integration & Validation

## 6.1 Integration Order & Rationale

| Step | Module | Rationale |
|------|--------|-----------|
| 1 | PLL_Init() | Baud rate divisors depend on the system clock — if this is wrong, nothing communicates. |
| 2 | GPIO_Init() | Sets up Port F for the RGB LED, SW1, SW2, pull-ups, and edge-triggered interrupts. Has to happen before global interrupts are enabled so everything is configured before any ISR can fire. |
| 3 | UART0_Init(true, false) | Brings up the PC terminal link on PA0/PA1. MCU1 runs at 230400 baud, MCU2 at 14400 baud. Ring buffer gets initialized here. Needs PLL done first. |
| 4 | UART4_Init(true, false) | Brings up the MCU1↔MCU2 link on PC4/PC5 at ~12000 baud. |
| 5 | PWM_Output_Init() (MCU1 only) | Starts hardware PWM at 50% duty cycle. Needs PLL for the constants and GPIO to be done so the LED pins exist before PWM starts toggling them. |
| 6 | EnableInterrupts() | Globally unmasks interrupts only after every peripheral is fully set up. |
| 7 | Main loop / state machine | MCU1 drops into HandleMainMenu. MCU2 starts polling UART waiting for a signal byte from MCU1. |

## 6.2 System-Level Test Matrix

| Requirement | Test Method | Evidence | Pass/Fail |
|-------------|-------------|----------|-----------|
| Mode 1: LED color selectable from PC terminal | Typed each color letter (d/r/g/b/y/c/p/w), checked the correct LED lit up | project2.uart0 | PASS |
| Mode 1: PWM brightness controllable 0–100% | Entered duty 0, 50, 100 — checked LED off, half brightness, full brightness | project2.pwmtest.mov | PASS |
| Mode 2: SW2 cycles color wheel on both MCUs | Pressed SW2 repeatedly in Mode 2, verified colorIndex stayed in [0, 7] | project2.uart4 | PASS |
| Mode 2: SW1 sends selected color to peer MCU | Pressed SW1 on MCU1, verified MCU2 LED matched the sent color | project2.uart4 | PASS |
| Mode 2: `^` exits cleanly on both MCUs | Typed `^` at PC1 terminal in Mode 2, verified both MCUs returned to idle | project2.uart0 | PASS |
| Mode 3: Chat works end-to-end | Ran a multi-turn chat between PC1 and PC2 | project2.uart4 | PASS |
| Mode 3: SW1 exits chat room on either MCU | Pressed SW1 on MCU2 mid-typing, verified both MCUs exited cleanly | project2.gpiotest.mov | PASS |

## 6.3 Team Assignment

Everyone worked together on integration and validation. Adrian handled the integration order. Paris checked UART link behavior. Gerald tested the LED and button behavior across all modes. Alfredo Regla verified the mode state machine transitions and MCU-to-MCU sync.

---

# 7. Claim–Evidence–Reasoning (CER)

## CER-01

### Claim
Mode 1 LED color selection and PWM brightness control work correctly from the PC terminal.

### Evidence
See evidence document: https://docs.google.com/document/d/1Lr4zuoE3vi_YZ-CfkgglBm-k_9gWie5dCMogWTpYgF0/edit?tab=t.0

### Reasoning
Module testing confirmed all eight color letters mapped to the right LED states and that duty cycle values from 0% to 100% produced the right brightness levels. The system-level test matrix backed this up by hitting 0%, 50%, and 100% boundary values and seeing the correct behavior each time. Invalid inputs got caught with an error message and the menu came back up cleanly, which shows the robustness held up too.

---

## CER-02

### Claim
Mode 2 color wheel exchange between MCU1 and MCU2 works correctly using SW1 and SW2.

### Evidence
See evidence document: https://docs.google.com/document/d/1Lr4zuoE3vi_YZ-CfkgglBm-k_9gWie5dCMogWTpYgF0/edit?tab=t.0

### Reasoning
GPIO interrupt tests confirmed SW2 stepped through all eight color states correctly. SW1 was verified to send the current color code over UART4/UART5 and MCU2 received and displayed the right color every time. The UART0 RX interrupt caught the `^` character and cleanly exited both MCUs from wherever they were in Mode 2. All Mode 2 system-level tests passed.

---

## CER-03

### Claim
Mode 3 bidirectional chat between PC1 and PC2 works correctly and exits cleanly on either MCU.

### Evidence
See evidence document: https://docs.google.com/document/d/1Lr4zuoE3vi_YZ-CfkgglBm-k_9gWie5dCMogWTpYgF0/edit?tab=t.0

### Reasoning
UART4 tests confirmed messages went through reliably in both directions. The input buffering logic correctly waited for the enter keypress and forwarded the full string each time. We tested SW1 exit on MCU2 mid-typing and both boards cleaned up within about 200ms with no leftover data on the UART link. Since the SW1 flag gets checked at the top of every loop iteration, there's no way to miss the exit regardless of where in the typing sequence the press happens.

---

## Rejected AI Suggestion

During Mode 2 development, AI suggested using a blocking UART poll to wait for the `^` exit character instead of a dedicated UART0 RX interrupt. We rejected this because a blocking poll would have frozen SW2 color cycling while waiting for the exit — which is exactly the concurrent behavior Mode 2 needs. Running both through the interrupt-driven approach confirmed they work independently without any conflict.

---

# 8. Demonstration Summary

## Demo Scenario

We ran a full walkthrough of all three modes. Booted the system and verified the main menu on Terminal 1 and the waiting message on Terminal 2. Mode 1 — cycled through all eight colors and hit brightness at 0%, 50%, and 100%. Mode 2 — cycled the color wheel on MCU1 with SW2, sent a color to MCU2 with SW1, MCU2 cycled and sent one back. Mode 3 — ran a back-and-forth conversation between both terminals.

## Robustness Conditions Tested

**ROB-01 — Mode 1: Invalid Input Handling**

We threw invalid color letters, numbers outside 0–100, and random characters at Mode 1. Every single time it printed an error message and brought the menu back up without crashing. Values over 100 got clamped to 100 automatically.

**ROB-02 — Mode 3: Exit While Typing**

We pressed SW1 on MCU2 in the middle of typing a reply. Both MCUs exited within about 200ms, LEDs went dark, and there was nothing left sitting in UART4. This works because the SW1 flag gets checked at the top of every loop iteration no matter what.

## Demonstration Video

https://youtube.com/shorts/08GFVUot0Q4?feature=share

---

# 9. Conclusion

## Summary of Technical Achievements

- Got all three modes running correctly across two synchronized TM4C123 boards
- Interrupt-driven UART and GPIO made sure nothing got dropped during concurrent operation
- Hardware PWM Module 0 handled LED brightness smoothly with basically no CPU cost
- Hit all the baud rate and UART module constraints the project required
- Clean entry and exit worked across all modes including mid-operation SW1 exits in Mode 3

## Major Challenges and Solutions

- **Challenge:** SW2 color cycling and `^` exit detection needed to happen at the same time in Mode 2. **Solution:** Dedicated UART0 RX interrupt handles the `^` while the main loop handles SW2 — no conflict.
- **Challenge:** Making sure UART4 was clean after a Mode 3 SW1 exit. **Solution:** SW1 flag check at the top of every buffering loop iteration so the exit gets caught immediately no matter where in the buffer state we are.
- **Challenge:** Keeping MCU1 and MCU2 in sync when switching modes. **Solution:** MCU1 sends a signal byte over UART4 before each mode starts and MCU2 only transitions after receiving it.

## Key Lessons Learned

- Hardware peripherals are way more reliable than software workarounds for time-sensitive stuff — the PWM and UART interrupt comparison made that really clear
- Doing initialization in dependency order (clock → GPIO → UART → PWM) saved us from a lot of weird bugs that would've been hard to trace
- Testing edge cases during module testing instead of waiting for integration saved a lot of headaches later on

---

# 10. References

[1] Texas Instruments, *TM4C123GH6PM Microcontroller Datasheet*, 2014. [Online]. Available: https://www.ti.com/product/TM4C123GH6PM

[2] J. W. Valvano, *Embedded Systems: Introduction to ARM Cortex-M Microcontrollers*, 5th ed. Self-published, 2014.

[3] AI Assistant (Claude, Anthropic). 

[4] Tera Term terminal emulator, v4.x. [Online]. Available: https://ttssh2.osdn.jp

[5] ARM Limited, *Cortex-M4 Technical Reference Manual*, 2010. [Online]. Available: https://developer.arm.com
