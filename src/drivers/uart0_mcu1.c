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

RingBuffer UART0_RxBuf;


volatile bool exitMode2 = false;

// initialize a ring buffer by resetting head and tail to 0
void rb_init(RingBuffer *rb){
  rb->head = rb->tail = 0;
}

// returns true if the ring buffer has no data
bool rb_empty(const RingBuffer *rb){
  return rb->head == rb->tail;
}

// returns true if the ring buffer is full
bool rb_full(const RingBuffer *rb){
  return (uint16_t)((rb->head + 1) % RB_SIZE) == rb->tail;
}

// adds one byte to the ring buffer, drops it if full
void rb_push(RingBuffer *rb, uint8_t data){
  uint16_t next = (rb->head + 1) % RB_SIZE;
  if(next != rb->tail){
    rb->buf[rb->head] = data;
    rb->head = next;
  }
}

// removes and returns one byte from the ring buffer, returns -1 if empty
int rb_pop(RingBuffer *rb){
  if(rb->head == rb->tail) return -1;
  uint8_t c = rb->buf[rb->tail];
  rb->tail = (rb->tail + 1) % RB_SIZE;
  return c;
}

// clears the UART0 receive ring buffer
void UART0_ClearRxBuf(void){
  rb_init(&UART0_RxBuf);
}

// initializes UART0 for PC terminal communication at 230400 baud
void UART0_Init(bool RxInt, bool TxInt){
  rb_init(&UART0_RxBuf);

  SYSCTL_RCGCUART_R |= 0x01;
  SYSCTL_RCGCGPIO_R |= 0x01;
  while((SYSCTL_RCGCGPIO_R & 0x01) == 0){}

  UART0_CTL_R  = 0;
  UART0_IBRD_R = 13;
  UART0_FBRD_R = 36;
  UART0_LCRH_R = UART_LCRH_WLEN_8;

  GPIO_PORTA_AFSEL_R |=  0x03;
  GPIO_PORTA_DEN_R   |=  0x03;
  GPIO_PORTA_PCTL_R   = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) | 0x00000011;
  GPIO_PORTA_AMSEL_R &= ~0x03;

  if(RxInt || TxInt){
    NVIC_PRI1_R = (NVIC_PRI1_R & ~0x0000E000) | 0x0000A000;
    NVIC_EN0_R |= 0x20;
    if(RxInt) UART0_IM_R |= UART_IM_RXIM;
    if(TxInt) UART0_IM_R |= UART_IM_TXIM;
  }

  UART0_CTL_R |= UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
}

// sends a carriage return and line feed to UART0
void UART0_OutCRLF(void){
  UART0_OutChar(CR);
  UART0_OutChar(LF);
}

// waits until a character is available in the UART0 hardware FIFO and returns it
unsigned char UART0_InChar(void){
  while((UART0_FR_R & UART_FR_RXFE) != 0);
  return (unsigned char)(UART0_DR_R & 0xFF);
}

// waits until UART0 TX FIFO has room, then sends one character
void UART0_OutChar(unsigned char data){
  while((UART0_FR_R & UART_FR_TXFF) != 0);
  UART0_DR_R = data;
}

// sends a null-terminated string over UART0
void UART0_OutString(unsigned char *pt){
  while(*pt){
    UART0_OutChar(*pt);
    pt++;
  }
}

// reads characters from the ring buffer into a string until CR, backspace, or max length
void UART0_InString(unsigned char *bufPt, unsigned short max){
  int length = 0;

  while(1){
    if(sw1Pressed)    return;
    if(UART4_rxReady) return;

    int c = rb_pop(&UART0_RxBuf);
    if(c == -1) continue;

    unsigned char character = (unsigned char)c;

    if(character == CR){
      break;
    } else if(character == BS){
      if(length){
        bufPt--;
        length--;
        UART0_OutChar(BS);
        UART0_OutChar(' ');
        UART0_OutChar(BS);
      }
    } else if(length < max){
      *bufPt++ = character;
      length++;
      UART0_OutChar(character);
    }
  }
  *bufPt = 0;
}

// UART0 RX interrupt handler � drains the FIFO into the ring buffer, sets exitMode2 on '^'
void UART0_Handler(void){
  if(UART0_RIS_R & UART_RIS_RXRIS){
    while((UART0_FR_R & UART_FR_RXFE) == 0){
      uint8_t c = UART0_DR_R;
      if(c == '^'){
        exitMode2 = true;
      } else {
        rb_push(&UART0_RxBuf, c);
      }
    }
    UART0_ICR_R = UART_ICR_RXIC;
  }
}
