// File name: Modes.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 mode handlers — Waiting (idle), Mode 2 (color wheel
//                      sync with MCU1), Mode 3 (chat room with MCU1)
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "Modes.h"
#include "UART.h"

State_t currentState = STATE_WAITING;

// resets UART5 receive state before waiting for a fresh message
static void UART5_ResetRx(void){
  UART5_DisableRxInt();
  UART5_rxReady     = 0;
  UART5_rxBuffer[0] = 0;
  UART5_rxIndex     = 0;
  UART5_EnableRxInt();
}

// prints the color name for a given LED bit pattern
static void PrintColor(unsigned char color){
  switch(color){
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

// prints the startup / idle banner to the PC terminal
static void MCU2_PrintWaiting(void){
  UART0_OutString((unsigned char *)"\r\nWelcome to CECS 447 Project 2 - UART");
  UART0_OutString((unsigned char *)"\r\nMCU2");
  UART0_OutString((unsigned char *)"\r\nWaiting for command from MCU1 ...");
}

// waits for a mode command from MCU1 over UART5 and transitions state
void HandleWaiting(void){
  exitMode2 = false;

  UART5_ResetRx();

  MCU2_PrintWaiting();

  // block until MCU1 sends a command byte
  while(!UART5_rxReady){}
  unsigned char signal = (unsigned char)UART5_rxBuffer[0];

  UART5_ResetRx();

  // ignore stray exit characters while idle
  if(signal == '^') return;

  if(signal == '2'){
    currentState = STATE_MODE2;
  } else if(signal == '3'){
    currentState = STATE_MODE3;
  }
}

// color wheel synchronization — receives color from MCU1, lets user pick and send one back
void HandleMode2(void){
  UART0_ClearRxBuf();
  UART0_OutString((unsigned char *)"\r\nMode 2 MCU2");
  UART0_OutString((unsigned char *)"\r\nWaiting for color code from MCU1 ...");

  while(1){
    UART5_ResetRx();

    // wait for a color from MCU1 or a local exit request
    while(!UART5_rxReady && !exitMode2){}

    // terminal '^' exits mode 2
    if(exitMode2){
      UART0_OutString((unsigned char *)"\r\nMode 2 exited.");
      break;
    }

    // MCU1 can also exit mode 2 by sending '^'
    if((unsigned char)UART5_rxBuffer[0] == '^'){
      UART5_ResetRx();
      UART0_OutString((unsigned char *)"\r\nMode 2 exited.");
      break;
    }

    // convert received ASCII digit to LED bit pattern
    unsigned char receivedColor = ((unsigned char)UART5_rxBuffer[0] - '0') & 0x0E;

    UART5_ResetRx();

    // update LEDs to match MCU1's color
    LEDs = (LEDs & ~0x0E) | receivedColor;

    // sync colorIndex so sw2 can continue cycling from this color
    for(int i = 0; i < 8; i++){
      if(colorWheel[i] == receivedColor){
        colorIndex = i;
        break;
      }
    }

    // report received color to terminal
    UART0_OutString((unsigned char *)"\r\nMCU1 color: ");
    PrintColor(receivedColor);

    // print mode 2 instructions
    UART0_OutString((unsigned char *)"\r\nIn color Wheel State.");
    UART0_OutString((unsigned char *)"\r\nPlease press sw2 to go through the colors in the following color wheel:");
    UART0_OutString((unsigned char *)"\r\nDark, Red, Green, Blue, Yellow, Cran, Purple, White.");
    UART0_OutString((unsigned char *)"\r\nOnce a color is selected, press sw1 to send the color to MCU1.");
    UART0_OutString((unsigned char *)"\r\nCurrent color: ");
    PrintColor(receivedColor);

    // wait for user to cycle with sw2 and confirm with sw1
    sw1Pressed = false;
    unsigned char lastColor = receivedColor & 0x0E;

    while(!sw1Pressed && !exitMode2){
      unsigned char currentColor = LEDs & 0x0E;
      // print new color whenever sw2 advances the wheel
      if(currentColor != lastColor){
        lastColor = currentColor;
        UART0_OutString((unsigned char *)"\r\nCurrent color: ");
        PrintColor(lastColor);
      }
    }

    // terminal exit while user was selecting
    if(exitMode2){
      UART0_OutString((unsigned char *)"\r\nMode 2 exited.");
      break;
    }

    // send chosen color back to MCU1
    unsigned char colorToSend = LEDs & 0x0E;
    UART5_OutChar(colorToSend + '0');
    UART5_OutChar(CR);

    UART0_OutString((unsigned char *)"\r\nColor sent to MCU1. Waiting for next color...");
    UART0_OutString((unsigned char *)"\r\nWaiting for color code from MCU1 ...");
  }

  // restore default state after leaving mode 2
  LEDs       = DARK;
  colorIndex = 0;
  sw1Pressed = false;

  currentState = STATE_WAITING;
}

// simple chat room — receives messages from MCU1 and sends replies typed on the terminal
void HandleMode3(void){
  UART0_ClearRxBuf();

  unsigned char inBuf[31];
  unsigned char outBuf[31];

  UART0_OutString((unsigned char *)"\r\nMode 3 MCU2: Chat Room");
  UART0_OutString((unsigned char *)"\r\nPress sw1 at any time to exit the chat room.");
  UART0_OutString((unsigned char *)"\r\nWaiting for a message from MCU1 ...");

  sw1Pressed = false;

  while(1){
    // sw1 exits and notifies MCU1
    if(sw1Pressed){
      sw1Pressed = false;
      UART5_OutChar('^');
      UART5_OutChar(CR);
      break;
    }

    if(exitMode2) break;

    UART5_ResetRx();

    // wait for MCU1 message, button exit, or terminal exit
    while(!UART5_rxReady && !sw1Pressed && !exitMode2){}

    if(sw1Pressed){
      sw1Pressed = false;
      UART5_OutChar('^');
      UART5_OutChar(CR);
      break;
    }

    if(exitMode2) break;

    // copy received message into local buffer
    uint8_t i = 0;
    while(i < 30 && UART5_rxBuffer[i] != '\0'){
      inBuf[i] = UART5_rxBuffer[i];
      i++;
    }
    inBuf[i] = '\0';

    UART5_DisableRxInt();
    UART5_rxReady = 0;
    UART5_EnableRxInt();

    // '^' from MCU1 means the other side left the chat
    if(inBuf[0] == '^') break;

    // display MCU1's message on the terminal
    UART0_OutString((unsigned char *)"\r\n ");
    UART0_OutString(inBuf);
    UART0_OutString((unsigned char *)"\r\n ");

    UART5_ResetRx();

    // read the user's reply from the terminal
    UART0_InString(outBuf, 31);

    if(sw1Pressed){
      sw1Pressed = false;
      UART5_OutChar('^');
      UART5_OutChar(CR);
      break;
    }

    if(exitMode2) break;

    // if MCU1 sent '^' while the user was typing, exit without replying
    if(UART5_rxReady){
      if((unsigned char)UART5_rxBuffer[0] == '^'){
        UART5_DisableRxInt();
        UART5_rxReady = 0;
        UART5_EnableRxInt();
        break;
      }
      UART5_DisableRxInt();
      UART5_rxReady = 0;
      UART5_EnableRxInt();
    }

    // send reply to MCU1
    UART5_OutString(outBuf);
    UART5_OutChar(CR);
  }

  // restore default state after leaving mode 3
  LEDs       = DARK;
  colorIndex = 0;
  sw1Pressed = false;

  UART5_ResetRx();

  currentState = STATE_WAITING;
}
