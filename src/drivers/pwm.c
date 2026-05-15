// File name: PWM.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU1 UART driver — UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU2 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "PWM.h"
#include "GPIO.h"

unsigned long H, L;
volatile unsigned char pwmColor   = 0;
volatile unsigned char pwmEnabled = 0;

// starts SysTick at 50% duty cycle
void PWM_Output_Init(void){
  H = L = HALF_DUTY;
  NVIC_ST_CTRL_R    = 0;
  NVIC_ST_RELOAD_R  = L - 1;
  NVIC_ST_CURRENT_R = 0;
  NVIC_SYS_PRI3_R   = (NVIC_SYS_PRI3_R & 0x1FFFFFFF) | 0x40000000;  // priority 2
  NVIC_ST_CTRL_R   |= 0x00000007;  // enable with core clock and interrupts
}

// sets H and L tick counts from a 0-100 duty percentage
void PWM_SetDuty(uint32_t duty){
  if(duty > 100) duty = 100;
  H = (PERIOD / 100) * duty;
  if(H < MIN_DUTY) H = MIN_DUTY;
  if(H > MAX_DUTY) H = MAX_DUTY;
  L = PERIOD - H;
}

// toggles the RGB LED on/off each tick to produce the PWM waveform
void SysTick_Handler(void){
  NVIC_ST_CTRL_R &= ~0x00000001;    // stop SysTick to safely update reload
  if(pwmEnabled){
    if(GPIO_PORTF_DATA_R & 0x0E){   // LED is on, switch it off
      GPIO_PORTF_DATA_R &= ~0x0E;
      NVIC_ST_RELOAD_R = L - 1;
    } else {                         // LED is off, switch it on
      GPIO_PORTF_DATA_R |= pwmColor;
      NVIC_ST_RELOAD_R = H - 1;
    }
  }
  NVIC_ST_CURRENT_R = 0;
  NVIC_ST_CTRL_R   |= 0x00000001;   // restart SysTick
}
