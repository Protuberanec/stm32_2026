#ifndef _ring_buffer_h_
#define _ring_buffer_h_

#include <stm32f3xx.h>


struct RingBuffer {
	char* array;
	int size;
	int pBegin;
	int pEnd;
	int datalen;
};

/*комментарии.... функции возвращают ошибки, кроме последней... она возвращает dataLen*/
void buffer_init(struct RingBuffer* buf, int size, char* array);

int buffer_putToEnd(struct RingBuffer* buf, char element);
int buffer_getFromBegin(struct RingBuffer* buf, char* element);

void buffer_flush(struct RingBuffer* buf);

int buffer_getSizeData(struct RingBuffer* buf);


#endif
