
// File name: GPIO.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 UART driver — UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU1 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "GPIO.h"
#include "UART.h"
#include <stdint.h>
#include <stdbool.h>

const unsigned char colorWheel[8] = {
  DARK, RED, GREEN, BLUE, YELLOW, CRAN, PURPLE, WHITE
};

volatile unsigned char colorIndex  = 0;
volatile bool          sw1Pressed  = false;
volatile uint8_t       currentMode = 0;

void GPIO_Init(void){
  SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOF;
  while((SYSCTL_RCGC2_R & SYSCTL_RCGC2_GPIOF) == 0){}

  GPIO_PORTF_LOCK_R   =  GPIO_LOCK_KEY;
  GPIO_PORTF_CR_R    |=  0x1F;
  GPIO_PORTF_DIR_R   |=  0x0E;    // RGB pins as outputs
  GPIO_PORTF_DIR_R   &= ~0x11;    // SW1 and SW2 as inputs
  GPIO_PORTF_AFSEL_R &= ~0x1F;
  GPIO_PORTF_DEN_R   |=  0x1F;
  GPIO_PORTF_PCTL_R  &= ~0x000FFFFF;
  GPIO_PORTF_AMSEL_R &= ~0x1F;
  GPIO_PORTF_PUR_R   |=  0x11;    // pull-ups on SW1 and SW2

  // falling edge triggered interrupts on both switches
  GPIO_PORTF_IS_R  &= ~0x11;
  GPIO_PORTF_IBE_R &= ~0x11;
  GPIO_PORTF_IEV_R &= ~0x11;
  GPIO_PORTF_ICR_R  =  0x11;
  GPIO_PORTF_IM_R  |=  0x11;

  // priority 6, lower than UART so UART ISRs can preempt
  NVIC_PRI7_R = (NVIC_PRI7_R & 0xFF0FFFFF) | 0x00C00000;
  NVIC_EN0_R |= 0x40000000;
}

// SW2 cycles the RGB LED through the color wheel
// SW1 sets sw1Pressed flag so the main loop can exit cleanly
void GPIOPortF_Handler(void){
  if(GPIO_PORTF_RIS_R & SW2){
    GPIO_PORTF_ICR_R = SW2;
    GPIO_PORTF_IM_R &= ~SW2;   // mask SW2 while debouncing
    volatile uint32_t i;
    for(i = 0; i < 10000; i++){}   // debounce delay
    if((GPIO_PORTF_DATA_R & SW2) == 0){
      colorIndex = (colorIndex + 1) % 8;
      LEDs = (LEDs & ~0x0E) | colorWheel[colorIndex];
    }
    GPIO_PORTF_ICR_R = SW2;
    GPIO_PORTF_IM_R |= SW2;    // re-enable SW2 interrupt
  }
  if(GPIO_PORTF_RIS_R & SW1){
    GPIO_PORTF_ICR_R = SW1;
    sw1Pressed = true;
  }
}
