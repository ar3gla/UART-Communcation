// Author: Alfredo Regla
// Course: CECS 447 - Embedded Systems

// Modes.h
// Runs on TM4C123
// Mode 1: PC1 -> MCU1 LED color and brightness control
// Mode 2: MCU1 <-> MCU2 color wheel, ^ exits
// Mode 3: PC1 <-> MCU1 <-> MCU2 <-> PC2 chat room
// By Team 7
#ifndef MODES_H
#define MODES_H

typedef enum {
  STATE_MAIN_MENU,
  STATE_MODE1,
  STATE_MODE2,
  STATE_MODE3
} SystemState;

extern volatile SystemState currentState;

void Mode1(void);
void Mode2(void);
void Mode3(void);
void HandleMainMenu(void);
void HandleMode1(void);
void HandleMode2(void);
void HandleMode3(void);
void Menu_Print(void);

#endif
