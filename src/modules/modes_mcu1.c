// File name: Modes.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU1 UART driver — UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU2 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "Modes.h"
#include "UART.h"
#include "GPIO.h"
#include "PWM.h"
#include <stdint.h>
#include <stdbool.h>

#define MAX_STR_LEN  31

volatile SystemState currentState = STATE_MAIN_MENU;

// Mode 1: lets the user pick an LED color and adjust brightness from the PC terminal
void Mode1(void){
  currentMode = 1;
  UART0_ClearRxBuf();
  unsigned char choice;
  unsigned char color = DARK;

  pwmColor   = DARK;
  pwmEnabled = 1;

  while(1){
    UART0_OutString((unsigned char *)"\r\nMode 1 Menu");
    UART0_OutString((unsigned char *)"\r\nPlease select an option from the following list (enter 1 or 2 or 3):");
    UART0_OutString((unsigned char *)"\r\n1. Choose an LED color.");
    UART0_OutString((unsigned char *)"\r\n2. Change the brightness of current LED(s).");
    UART0_OutString((unsigned char *)"\r\n3. Exit.");
    UART0_OutString((unsigned char *)"\r\n: ");

    choice = UART0_InChar();
    UART0_OutChar(choice);
    UART0_OutCRLF();

    if(choice == '1'){
      // prompt user to pick a color and update pwmColor
      UART0_OutString((unsigned char *)"\r\nPlease select a color from the following list:");
      UART0_OutString((unsigned char *)"\r\nd(dark), r(red), g(green), b(blue), y(yellow), c(cyan), p(purple), w(white): ");
      choice = UART0_InChar();
      UART0_OutChar(choice);
      UART0_OutCRLF();

      switch(choice){
        case 'd': color = DARK;   UART0_OutString((unsigned char *)"\r\nDark.");             break;
        case 'r': color = RED;    UART0_OutString((unsigned char *)"\r\nRed LED is on.");    break;
        case 'g': color = GREEN;  UART0_OutString((unsigned char *)"\r\nGreen LED is on.");  break;
        case 'b': color = BLUE;   UART0_OutString((unsigned char *)"\r\nBlue LED is on.");   break;
        case 'y': color = YELLOW; UART0_OutString((unsigned char *)"\r\nYellow LED is on."); break;
        case 'c': color = CRAN;   UART0_OutString((unsigned char *)"\r\nCyan LED is on.");   break;
        case 'p': color = PURPLE; UART0_OutString((unsigned char *)"\r\nPurple LED is on."); break;
        case 'w': color = WHITE;  UART0_OutString((unsigned char *)"\r\nWhite LED is on.");  break;
        default:  UART0_OutString((unsigned char *)"\r\nInvalid input."); continue;
      }
      pwmColor = color;

    } else if(choice == '2'){
      // read a 0-100 duty cycle value and apply it to the PWM
      unsigned char buf[MAX_STR_LEN];
      uint32_t duty = 0;

      UART0_ClearRxBuf();
      UART0_OutString((unsigned char *)"\r\nPlease enter a decimal number from 0 to 100 followed by a return: ");
      UART0_InString(buf, MAX_STR_LEN);
      UART0_OutCRLF();

      uint8_t i = 0;
      while(buf[i] >= '0' && buf[i] <= '9'){
        duty = duty * 10 + (buf[i] - '0');
        i++;
      }
      if(duty > 100) duty = 100;

      PWM_SetDuty(duty);

      switch(color){
        case RED:    UART0_OutString((unsigned char *)"\r\nRed");    break;
        case GREEN:  UART0_OutString((unsigned char *)"\r\nGreen");  break;
        case BLUE:   UART0_OutString((unsigned char *)"\r\nBlue");   break;
        case YELLOW: UART0_OutString((unsigned char *)"\r\nYellow"); break;
        case CRAN:   UART0_OutString((unsigned char *)"\r\nCyan");   break;
        case PURPLE: UART0_OutString((unsigned char *)"\r\nPurple"); break;
        case WHITE:  UART0_OutString((unsigned char *)"\r\nWhite");  break;
        default:     UART0_OutString((unsigned char *)"\r\nDark");   break;
      }
      UART0_OutString((unsigned char *)" LED is displayed at ");

      if(duty == 100){
        UART0_OutChar('1'); UART0_OutChar('0'); UART0_OutChar('0');
      } else if(duty >= 10){
        UART0_OutChar((duty / 10) + '0');
        UART0_OutChar((duty % 10) + '0');
      } else {
        UART0_OutChar(duty + '0');
      }
      UART0_OutString((unsigned char *)"% brightness.");

    } else if(choice == '3'){
      // exit Mode 1 and turn off LEDs
      pwmEnabled = 0;
      LEDs = DARK;
      colorIndex = 0;
      currentMode = 0;
      return;

    } else {
      UART0_OutString((unsigned char *)"\r\nInvalid input. Please enter 1, 2, or 3.");
    }
  }
}

// Mode 2: color wheel game between MCU1 and MCU2 using sw1/sw2 buttons
void Mode2(void){
  currentMode = 2;
  UART0_ClearRxBuf();

  exitMode2      = false;
  UART4_rxReady  = 0;
  UART4_rxBuffer[0] = 0;
  UART4_rxIndex  = 0;

  pwmEnabled = 0;
  UART4_OutChar('2');
  UART4_OutChar(CR);

  UART0_OutString((unsigned char *)"\r\nMode 2 MCU1: press ^ to exit this mode");
  UART0_OutString((unsigned char *)"\r\nIn color Wheel State.");
  UART0_OutString((unsigned char *)"\r\nPlease press sw2 to go through the colors in the following color wheel:");
  UART0_OutString((unsigned char *)"\r\nDark, Red, Green, Blue, Yellow, Cran, Purple, White.");
  UART0_OutString((unsigned char *)"\r\nOnce a color is selected, press sw1 to send the color to MCU2.");
  UART0_OutString((unsigned char *)"\r\nCurrent color: Dark");

  while(!exitMode2){
    sw1Pressed = false;
    unsigned char lastColor = LEDs & 0x0E;

    // wait for sw1 press or exit signal, print color name if it changes
    while(!sw1Pressed && !exitMode2){
      if((LEDs & 0x0E) != lastColor){
        lastColor = LEDs & 0x0E;
        UART0_OutString((unsigned char *)"\r\nCurrent color: ");
        switch(lastColor){
          case RED:    UART0_OutString((unsigned char *)"Red");    break;
          case GREEN:  UART0_OutString((unsigned char *)"Green");  break;
          case BLUE:   UART0_OutString((unsigned char *)"Blue");   break;
          case YELLOW: UART0_OutString((unsigned char *)"Yellow"); break;
          case CRAN:   UART0_OutString((unsigned char *)"Cran");   break;
          case PURPLE: UART0_OutString((unsigned char *)"Purple"); break;
          case WHITE:  UART0_OutString((unsigned char *)"White");  break;
          default:     UART0_OutString((unsigned char *)"Dark");   break;
        }
      }
    }

    if(exitMode2){
      UART4_OutChar('^');
      UART4_OutChar(CR);
      break;
    }

    // send selected color to MCU2 and wait for its reply
    unsigned char colorToSend = LEDs & 0x0E;
    UART4_OutChar(colorToSend + '0');
    UART4_OutChar(CR);

    UART0_OutString((unsigned char *)"\r\nColor sent. Waiting for color from MCU2...");

    UART4_rxReady     = 0;
    UART4_rxBuffer[0] = 0;
    UART4_rxIndex     = 0;

    while(!UART4_rxReady && !exitMode2){}

    if(exitMode2){
      UART4_OutChar('^');
      UART4_OutChar(CR);
      break;
    }

    // decode and display the color received from MCU2
    unsigned char receivedColor = ((unsigned char)UART4_rxBuffer[0] - '0') & 0x0E;
    UART4_rxReady = 0;

    LEDs = (LEDs & ~0x0E) | receivedColor;

    UART0_OutString((unsigned char *)"\r\nMCU2 color: ");
    switch(receivedColor){
      case RED:    UART0_OutString((unsigned char *)"Red");    break;
      case GREEN:  UART0_OutString((unsigned char *)"Green");  break;
      case BLUE:   UART0_OutString((unsigned char *)"Blue");   break;
      case YELLOW: UART0_OutString((unsigned char *)"Yellow"); break;
      case CRAN:   UART0_OutString((unsigned char *)"Cran");   break;
      case PURPLE: UART0_OutString((unsigned char *)"Purple"); break;
      case WHITE:  UART0_OutString((unsigned char *)"White");  break;
      default:     UART0_OutString((unsigned char *)"Dark");   break;
    }
    UART0_OutString((unsigned char *)"\r\nYour turn. Press sw2 to cycle, sw1 to send.");
  }

  LEDs       = DARK;
  colorIndex = 0;
  exitMode2  = false;
  currentMode = 0;
}

// Mode 3: chat room — PC1 types a message, MCU1 forwards it to MCU2, then displays the reply
void Mode3(void){
  currentMode = 3;
  UART0_ClearRxBuf();

  exitMode2         = false;
  UART4_rxReady     = 0;
  UART4_rxBuffer[0] = 0;
  UART4_rxIndex     = 0;
  sw1Pressed        = false;

  pwmEnabled = 0;
  UART4_OutChar('3');
  UART4_OutChar(CR);

  unsigned char outBuf[MAX_STR_LEN];
  unsigned char inBuf[MAX_STR_LEN];

  UART0_OutString((unsigned char *)"\r\nMode 3 MCU1: Chat Room");
  UART0_OutString((unsigned char *)"\r\nPress sw1 at any time to exit the chat room.");
  UART0_OutString((unsigned char *)"\r\nPlease type a message end with a return (less than 30 characters):");
  UART0_OutString((unsigned char *)"\r\n ");

  while(1){
    // check for exit before reading input
    if(sw1Pressed){
      sw1Pressed = false;
      UART4_OutChar('^');
      UART4_OutChar(CR);
      break;
    }

    if(exitMode2){
      break;
    }

    UART4_rxReady     = 0;
    UART4_rxBuffer[0] = 0;
    UART4_rxIndex     = 0;

    // read message typed on PC terminal
    UART0_InString(outBuf, MAX_STR_LEN - 1);

    if(sw1Pressed){
      sw1Pressed = false;
      UART4_OutChar('^');
      UART4_OutChar(CR);
      break;
    }

    if(exitMode2){
      break;
    }

    // forward the message to MCU2
    UART4_OutString(outBuf);
    UART4_OutChar(CR);

    UART4_rxReady     = 0;
    UART4_rxBuffer[0] = 0;
    UART4_rxIndex     = 0;

    // wait for MCU2's reply
    while(!UART4_rxReady && !sw1Pressed && !exitMode2){}

    if(sw1Pressed){
      sw1Pressed = false;
      UART4_OutChar('^');
      UART4_OutChar(CR);
      break;
    }

    if(exitMode2){
      break;
    }

    // copy received message into local buffer and print it
    uint8_t i = 0;
    while(i < MAX_STR_LEN - 1 && UART4_rxBuffer[i] != '\0'){
      inBuf[i] = UART4_rxBuffer[i];
      i++;
    }
    inBuf[i] = '\0';
    UART4_rxReady = 0;

    if(inBuf[0] == '^'){
      break;
    }

    UART0_OutString((unsigned char *)"\r\n ");
    UART0_OutString(inBuf);
    UART0_OutString((unsigned char *)"\r\n ");
  }

  LEDs        = DARK;
  exitMode2   = false;
  sw1Pressed  = false;
  colorIndex  = 0;
  currentMode = 0;
}

// reads a menu choice from the terminal and sets the next state
void HandleMainMenu(void){
  Menu_Print();
  unsigned char choice = UART0_InChar();
  UART0_OutChar(choice);
  UART0_OutCRLF();
  if(choice == '1')      currentState = STATE_MODE1;
  else if(choice == '2') currentState = STATE_MODE2;
  else if(choice == '3') currentState = STATE_MODE3;
  else {
    UART0_OutString((unsigned char *)"\r\nInvalid input. Please enter 1, 2, or 3.");
    currentState = STATE_MAIN_MENU;
  }
}

// runs Mode 1 then returns to the main menu
void HandleMode1(void){
  Mode1();
  LEDs = DARK;
  currentState = STATE_MAIN_MENU;
}

// runs Mode 2, cleans up UART4 state, then returns to the main menu
void HandleMode2(void){
  exitMode2 = false;
  Mode2();
  UART4_DisableRxInt();
  exitMode2         = false;
  UART4_rxReady     = 0;
  UART4_rxBuffer[0] = 0;
  UART4_rxIndex     = 0;
  LEDs              = DARK;
  colorIndex        = 0;
  UART4_EnableRxInt();
  currentState = STATE_MAIN_MENU;
}

// runs Mode 3, cleans up UART4 state, then returns to the main menu
void HandleMode3(void){
  exitMode2 = false;
  Mode3();
  UART4_DisableRxInt();
  exitMode2         = false;
  UART4_rxReady     = 0;
  UART4_rxBuffer[0] = 0;
  UART4_rxIndex     = 0;
  LEDs              = DARK;
  colorIndex        = 0;
  UART4_EnableRxInt();
  currentState = STATE_MAIN_MENU;
}

// prints the main menu options to the PC terminal
void Menu_Print(void){
  UART0_OutCRLF();
  UART0_OutString((unsigned char *)"Welcome to CECS 447 Project 2 - UART\r\n");
  UART0_OutString((unsigned char *)"MCU1\r\n");
  UART0_OutString((unsigned char *)"Main Menu\r\n");
  UART0_OutString((unsigned char *)"1. PC->MCU1 LED Control.\r\n");
  UART0_OutString((unsigned char *)"2. MCU1<->MCU2 Color Wheel.\r\n");
  UART0_OutString((unsigned char *)"3. PC1<->MCU1<->MCU2<->PC2 Chat Room\r\n");
  UART0_OutString((unsigned char *)"Please choose a communication mode (enter 1 or 2 or 3): ");
}
