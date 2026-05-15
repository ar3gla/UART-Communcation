
// File name: UART.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 UART driver — UART0 handles PC2 terminal communication
//                      at 14400 baud, UART5 handles MCU1 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "UART.h"
#include "GPIO.h"
#include <stdint.h>
#include <stdbool.h>


volatile char    UART5_rxBuffer[UART5_BUF_SIZE];
volatile uint8_t UART5_rxIndex = 0;
volatile uint8_t UART5_rxReady = 0;
volatile bool exitMode2 = false;


// initializes UART5 for MCU1 communication at ~12000 baud
void UART5_Init(bool RxInt, bool TxInt){
  UART5_rxIndex = 0;
  UART5_rxReady = 0;

  SYSCTL_RCGCUART_R |= 0x20;
  SYSCTL_RCGCGPIO_R |= 0x10;
  while((SYSCTL_RCGCGPIO_R & 0x10) == 0){}

  UART5_CTL_R  = 0;
  UART5_IBRD_R = 325;
  UART5_FBRD_R = 33;
  UART5_LCRH_R = UART_LCRH_WLEN_8;

  GPIO_PORTE_AFSEL_R |=  0x30;
  GPIO_PORTE_DEN_R   |=  0x30;
  GPIO_PORTE_PCTL_R   = (GPIO_PORTE_PCTL_R & 0xFF00FFFF) | 0x00110000;
  GPIO_PORTE_AMSEL_R &= ~0x30;

  if(RxInt || TxInt){
    NVIC_PRI15_R = (NVIC_PRI15_R & 0xFF0FFFFF) | 0x00A00000;
    NVIC_EN1_R  |= 0x20000000;
    if(RxInt) UART5_IM_R |= UART_IM_RXIM;
    if(TxInt) UART5_IM_R |= UART_IM_TXIM;
  }

  UART5_CTL_R |= UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
}

// enables the UART5 receive interrupt
void UART5_EnableRxInt(void){
  UART5_IM_R |= UART_IM_RXIM;
  NVIC_EN1_R |= 0x20000000;
}

// disables the UART5 receive interrupt
void UART5_DisableRxInt(void){
  UART5_IM_R &= ~UART_IM_RXIM;
}

// waits until a character is available in the UART5 hardware FIFO and returns it
unsigned char UART5_InChar(void){
  while((UART5_FR_R & UART_FR_RXFE) != 0);
  return (unsigned char)(UART5_DR_R & 0xFF);
}

// waits until UART5 TX FIFO has room, then sends one character
void UART5_OutChar(unsigned char data){
  while((UART5_FR_R & UART_FR_TXFF) != 0);
  UART5_DR_R = data;
}

// sends a null-terminated string over UART5
void UART5_OutString(unsigned char *pt){
  while(*pt){
    UART5_OutChar(*pt);
    pt++;
  }
}

// reads characters from UART5 into a string until CR or max length
void UART5_InString(unsigned char *bufPt, unsigned short max){
  int length = 0;
  char character;
  character = UART5_InChar();
  while(character != CR){
    if(character == BS){
      if(length){
        bufPt--;
        length--;
      }
    } else if(length < max){
      *bufPt = character;
      bufPt++;
      length++;
    }
    character = UART5_InChar();
  }
  *bufPt = 0;
}

// UART5 RX interrupt handler — builds a message in rxBuffer, sets exitMode2 on '^'
void UART5_Handler(void){
  if(UART5_RIS_R & UART_RIS_RXRIS){
    while((UART5_FR_R & UART_FR_RXFE) == 0){
      char c = (char)(UART5_DR_R & 0xFF);
      if(c == '^'){
        exitMode2 = true;
        UART5_rxReady = 1;
      } else if(c == CR || c == LF){
        UART5_rxBuffer[UART5_rxIndex] = '\0';
        UART5_rxReady  = 1;
        UART5_rxIndex  = 0;
      } else {
        if(UART5_rxIndex < UART5_BUF_SIZE - 1){
          UART5_rxBuffer[UART5_rxIndex++] = c;
        }
      }
    }
    UART5_ICR_R = UART_ICR_RXIC;
  }
}
