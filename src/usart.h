/*
 * usart.h
 *
 *  Created on: May 22, 2026
 *      Author: protuberanec
 */

#ifndef USART_H_
#define USART_H_

#include <stm32f3xx.h>

#include "ring_buffer.h"
#include "global.h"

#define	RX_SIZE	128
#define	TX_SIZE	128

enum Status {
	dma_tx_work = 1 << 0,
	ring_buf_tx_work = 1 << 1,
	dma_tx_ready = 1 << 2,
};

static void usart3_pinInit();

void usart3_init();
void usart3_send(uint8_t byte);
void usart3_sendViaDMA(uint8_t* data, int size);

int usart3_getByte(uint8_t* byte);
int usart3_getStatus();

//uint8_t usart3_getByte(uint8_t* ok);
//uint8_t usart3_getByte();



#endif /* USART_H_ */
