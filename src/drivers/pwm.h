// File name: PWM.h
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU1 UART driver — UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU2 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#ifndef PWM_H
#define PWM_H
#include <stdint.h>

#define PERIOD     800000   // 10ms at 80MHz
#define MIN_DUTY    80000   // 10%
#define MAX_DUTY   720000   // 90%
#define HALF_DUTY  400000   // 50%

extern unsigned long H, L;
extern volatile unsigned char pwmColor;
extern volatile unsigned char pwmEnabled;

void PWM_Output_Init(void);
void PWM_SetDuty(uint32_t duty);  // duty: 0-100

#endif
