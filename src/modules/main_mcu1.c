// File name: main.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU1 — UART0 handles PC1 terminal at 230400 baud,
//                      UART4 handles MCU2 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "PLL.h"
#include "GPIO.h"
#include "UART.h"
#include "Modes.h"
#include "PWM.h"

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);

int main(void){
  DisableInterrupts();
  PLL_Init();
  GPIO_Init();
  UART0_Init(true, false);
  UART4_Init(true, false);
  PWM_Output_Init();
  EnableInterrupts();

  LEDs = DARK;

  while(1){
    switch(currentState){
      case STATE_MAIN_MENU: HandleMainMenu(); break;
      case STATE_MODE1:     HandleMode1();    break;
      case STATE_MODE2:     HandleMode2();    break;
      case STATE_MODE3:     HandleMode3();    break;
      default:              currentState = STATE_MAIN_MENU; break;
    }
  }
}
