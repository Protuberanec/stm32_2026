/*
 * global.h
 *
 *  Created on: Apr 11, 2026
 *      Author: protuberanec
 */

#ifndef GLOBAL_H_
#define GLOBAL_H_

#define	LED0	//PC6
#define	LED1	//pc9
#define	LED2	//pc7
#define	LED3	//pc8
#define	LED4	//pa9
#define	LED5	//pa8
#define	LED6	//pa11
#define	LED7	//pa10

#define	BTN_0	//pa15
#define	BTN_1	//pb3
#define	BTN_2	//pd2
#define	BTN_3	//pc12

#define SET_AF(num_pin, num_af)	(num_af << ((num_pin & 0x07) *4))
#define	SET_AF1(num_pin, num_af) (num_af << ((num_pin > 7 ? num_pin - 8 : num_pin) * 4))

#endif /* GLOBAL_H_ */
