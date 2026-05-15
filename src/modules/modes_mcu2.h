// File name: Modes.h
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 mode state machine — declares states, shared globals,
//                      and handler prototypes for Waiting, Mode 2, and Mode 3
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#ifndef MODES_H
#define MODES_H

#include <stdint.h>
#include <stdbool.h>
#include "GPIO.h"

typedef enum {
  STATE_WAITING,
  STATE_MODE2,
  STATE_MODE3
} State_t;

extern State_t currentState;

void HandleWaiting(void);
void HandleMode2(void);
void HandleMode3(void);

#endif // MODES_H
