
// File name: GPIO.h
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 UART driver — UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU1 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include <stdbool.h>
#include <stdint.h>
#include "tm4c123gh6pm.h"

#ifndef GPIO_H
#define GPIO_H

#define LEDs  (*((volatile unsigned long *)0x40025038))

#define DARK    0x00
#define RED     0x02
#define BLUE    0x04
#define GREEN   0x08
#define YELLOW  0x0A
#define CRAN    0x0C
#define WHITE   0x0E
#define PURPLE  0x06

#define SW1  0x10
#define SW2  0x01

#define NVIC_EN0_PORTF  0x40000000

extern volatile bool sw1Pressed;
extern volatile unsigned char colorIndex;
extern volatile uint8_t currentMode;
extern const unsigned char colorWheel[8];

void GPIO_Init(void);
void GPIOPortF_Handler(void);

#endif
