// File name: UART.c
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU1 UART driver � UART0 handles PC terminal communication
//                      at 230400 baud, UART4 handles MCU2 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#include "tm4c123gh6pm.h"
#include "GPIO.h"
#include "UART.h"
#include <stdint.h>
#include <stdbool.h>


volatile char    UART4_rxBuffer[UART4_BUF_SIZE];
volatile uint8_t UART4_rxIndex = 0;
volatile uint8_t UART4_rxReady = 0;


// initializes UART4 for MCU2 communication at ~12000 baud
void UART4_Init(bool RxInt, bool TxInt){
  UART4_rxIndex = 0;
  UART4_rxReady = 0;

  SYSCTL_RCGCUART_R |= 0x10;
  SYSCTL_RCGCGPIO_R |= 0x04;
  while((SYSCTL_RCGCGPIO_R & 0x04) == 0){}

  UART4_CTL_R  = 0;
  UART4_IBRD_R = 325;
  UART4_FBRD_R = 33;
  UART4_LCRH_R = UART_LCRH_WLEN_8;

  GPIO_PORTC_AFSEL_R |=  0x30;
  GPIO_PORTC_DEN_R   |=  0x30;
  GPIO_PORTC_PCTL_R   = (GPIO_PORTC_PCTL_R & 0xFF00FFFF) | 0x00110000;
  GPIO_PORTC_AMSEL_R &= ~0x30;

  if(RxInt || TxInt){
    NVIC_PRI15_R = (NVIC_PRI15_R & 0xFF0FFFFF) | 0x00A00000;
    NVIC_EN1_R  |= 0x10000000;
    if(RxInt) UART4_IM_R |= UART_IM_RXIM;
    if(TxInt) UART4_IM_R |= UART_IM_TXIM;
  }

  UART4_CTL_R |= UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
}

// enables the UART4 receive interrupt
void UART4_EnableRxInt(void){
  UART4_IM_R |= UART_IM_RXIM;
  NVIC_EN1_R |= 0x10000000;
}

// disables the UART4 receive interrupt
void UART4_DisableRxInt(void){
  UART4_IM_R &= ~UART_IM_RXIM;
}

// waits until a character is available in the UART4 hardware FIFO and returns it
unsigned char UART4_InChar(void){
  while((UART4_FR_R & UART_FR_RXFE) != 0);
  return (unsigned char)(UART4_DR_R & 0xFF);
}

// waits until UART4 TX FIFO has room, then sends one character
void UART4_OutChar(unsigned char data){
  while((UART4_FR_R & UART_FR_TXFF) != 0);
  UART4_DR_R = data;
}

// sends a null-terminated string over UART4
void UART4_OutString(unsigned char *pt){
  while(*pt){
    UART4_OutChar(*pt);
    pt++;
  }
}

// reads characters from UART4 into a string until CR or max length
void UART4_InString(unsigned char *bufPt, unsigned short max){
  int length = 0;
  char character;
  character = UART4_InChar();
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
    character = UART4_InChar();
  }
  *bufPt = 0;
}

// UART4 RX interrupt handler � builds a message in rxBuffer, sets exitMode2 on '^'
void UART4_Handler(void){
  if(UART4_RIS_R & UART_RIS_RXRIS){
    while((UART4_FR_R & UART_FR_RXFE) == 0){
      char c = (char)(UART4_DR_R & 0xFF);
      if(c == '^'){
        exitMode2 = true;
        UART4_rxReady = 1;
      } else if(c == CR || c == LF){
        UART4_rxBuffer[UART4_rxIndex] = '\0';
        UART4_rxReady  = 1;
        UART4_rxIndex  = 0;
      } else {
        if(UART4_rxIndex < UART4_BUF_SIZE - 1){
          UART4_rxBuffer[UART4_rxIndex++] = c;
        }
      }
    }
    UART4_ICR_R = UART_ICR_RXIC;
  }
}
