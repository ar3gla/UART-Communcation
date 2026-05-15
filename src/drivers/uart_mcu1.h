// File name: UART.h
// Course number: CECS 447
// Term: Spring 2026
// Project number: Project 2
// Project description: MCU2 UART driver — UART0 handles PC2 terminal communication
//                      at 14400 baud, UART5 handles MCU1 communication at ~12000 baud
// Team #: 7
// Team members: Adrian Gustilo, Alfredo Regla, Gerald Calero, Paris Talebi

#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

#define CR              0x0D
#define LF              0x0A
#define BS              0x08
#define UART5_BUF_SIZE  32
#define RB_SIZE         64

typedef struct {
  uint8_t  buf[RB_SIZE];
  uint16_t head;
  uint16_t tail;
} RingBuffer;

extern RingBuffer UART0_RxBuf;

void rb_init (RingBuffer *rb);
bool rb_empty(const RingBuffer *rb);
bool rb_full (const RingBuffer *rb);
void rb_push (RingBuffer *rb, uint8_t data);
int  rb_pop  (RingBuffer *rb);

extern volatile char    UART5_rxBuffer[UART5_BUF_SIZE];
extern volatile uint8_t UART5_rxIndex;
extern volatile uint8_t UART5_rxReady;
extern volatile bool    exitMode2;


// UART0
void UART0_Init(bool RxInt, bool TxInt);
void UART0_ClearRxBuf(void);
void UART0_OutCRLF(void);
unsigned char UART0_InChar(void);
void UART0_OutChar(unsigned char data);
void UART0_OutString(unsigned char *pt);
void UART0_InString(unsigned char *bufPt, unsigned short max);

// UART5
void UART5_Init(bool RxInt, bool TxInt);
void UART5_EnableRxInt(void);
void UART5_DisableRxInt(void);
unsigned char UART5_InChar(void);
void UART5_OutChar(unsigned char data);
void UART5_OutString(unsigned char *pt);
void UART5_InString(unsigned char *bufPt, unsigned short max);

#endif // UART_H
