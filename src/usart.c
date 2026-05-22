/*
 * usart.c
 *
 *  Created on: May 22, 2026
 *      Author: protuberanec
 */

#include "usart.h"

static struct RingBuffer RxBuffer;
static char rx_data[RX_SIZE];

static struct RingBuffer TxBuffer;
static char tx_data[RX_SIZE];

static uint8_t tx_data_dma[256];

static int status_usart3 = 0;


void USART3_IRQHandler() {
	if ((USART3->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) {
		char temp = USART3->RDR;
		buffer_putToEnd(&RxBuffer, temp);
	}
	if ((USART3->ISR & USART_ISR_TXE) == USART_ISR_TXE) {
		if (status_usart3 & dma_tx_work) {
			USART3->CR1 &= ~USART_CR1_TXEIE;
			return;
		}
		uint8_t temp_tx_data = 0;
		if (buffer_getFromBegin(&TxBuffer, &temp_tx_data) == 0) {
			status_usart3 &= ~ring_buf_tx_work;	//< put to inerruption function
			USART3->CR1 &= ~USART_CR1_TXEIE;
			return;
		}
		USART3->TDR = temp_tx_data;
	}
}

void DMA1_Channel2_IRQHandler() {
	if ((DMA1->ISR & DMA_ISR_TCIF2) == DMA_ISR_TCIF2) {
		DMA1->IFCR |= DMA_IFCR_CTCIF2;
		status_usart3 &= ~(dma_tx_work);
		status_usart3 &= ~(dma_tx_ready);
	}
}


static void usart3_pinInit() {
	RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
	GPIOC->MODER |= GPIO_MODER_MODER10_1 | GPIO_MODER_MODER11_1;
	GPIOC->AFR[1] |= SET_AF(10, 7) | SET_AF(11, 7);	//	GPIOC->AFR[1] |= (7 << 8) | (7 << 12);
}

void usart3_init() {
	status_usart3 = 0;
	usart3_pinInit();
	buffer_init(&RxBuffer, RX_SIZE, &rx_data[0]);

	RCC->APB1ENR |= RCC_APB1ENR_USART3EN;

	USART3->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_TXEIE | USART_CR1_RXNEIE;
	USART3->CR3 |= USART_CR3_OVRDIS;

	USART3->BRR = SystemCoreClock / 9600;

	NVIC_EnableIRQ(USART3_IRQn);

	RCC->AHBENR |= RCC_AHBENR_DMA1EN;

	for (int i = 0; i < 256; i++) {
		tx_data_dma[i] = i;
	}

	USART3->CR3 |= USART_CR3_DMAT;

	DMA1_Channel2->CNDTR = 256;
	DMA1_Channel2->CMAR = (uint32_t)&tx_data_dma[0];
	DMA1_Channel2->CPAR = (uint32_t)&USART3->TDR;
	DMA1_Channel2->CCR |= DMA_CCR_DIR | DMA_CCR_TCIE | DMA_CCR_MINC/* | DMA_CCR_CIRC*/;

	NVIC_EnableIRQ(DMA1_Channel2_IRQn);


	USART3->CR1 |= USART_CR1_UE;
//	DMA1_Channel2->CCR |= DMA_CCR_EN;
}

void usart3_sendViaDMA(uint8_t* data, int size) {
	if ((status_usart3 & ring_buf_tx_work) == ring_buf_tx_work) {
		return;
	}
	status_usart3 |= dma_tx_work;
	USART3->CR1 &= ~USART_CR1_TXEIE;
	DMA1_Channel2->CCR &= ~DMA_CCR_EN;
	DMA1_Channel2->CNDTR = 256;
	DMA1_Channel2->CCR |= DMA_CCR_EN;
}

void usart3_send(uint8_t byte) {
	if ((status_usart3 & dma_tx_work) == dma_tx_work) {
		return;
	}

	buffer_putToEnd(&TxBuffer, byte);
	USART3->CR1 |= USART_CR1_TXEIE;
	status_usart3 |= ring_buf_tx_work;
}

int usart3_getStatus() {
	return status_usart3;
}
}
