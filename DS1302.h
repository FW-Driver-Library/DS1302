#ifndef __DS1302_H__
#define __DS1302_H__

#include	"SYSCFG.h"
#define 	uint8_t		unsigned char 
#define 	uint16_t	unsigned int
#define  	uint32_t	unsigned long
#define     DS1302_CE   PF2
#define     IIC_SCL  PF1
#define     IIC_SDA  PF0
#define     SDA_OUT  TRISF0 = 0
#define     SDA_IN   TRISF0 = 1


#define DS1302_WP    0x8E   //写保护位，wp=1，禁止给其他寄存器或者那31个字节的RAM写数据。因此在写数据前wp必须清零


    

uint8_t DS1302_read_add[7];  
uint8_t DS1302_write_add[7];  

extern uint8_t readsec,readmin,readhour;

void I2C_INITIAL (void);
void IIC_WRITE(uint8_t address,uint8_t data);
uint8_t IIC_READ(uint8_t address);
void DS1302_readtime(void);
void DS1302_settime(void);




#endif