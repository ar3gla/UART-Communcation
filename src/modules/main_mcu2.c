// File name: main.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 — UART0 handles PC2 terminal at 14400 baud,
//                      UART5 handles MCU1 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "PLL.h"
#include "GPIO.h"
#include "UART.h"
#include "Modes.h"

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);

int main(void){
  DisableInterrupts();
  PLL_Init();
  GPIO_Init();
  UART0_Init(true, false);
  UART5_Init(true, false);
  EnableInterrupts();

  LEDs = DARK;

  while(1){
    switch(currentState){
      case STATE_WAITING: HandleWaiting(); break;
      case STATE_MODE2:   HandleMode2();   break;
      case STATE_MODE3:   HandleMode3();   break;
      default:            currentState = STATE_WAITING; break;
    }
  }
}
