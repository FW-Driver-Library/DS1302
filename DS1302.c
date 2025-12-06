
#include	"SYSCFG.h"
#include    "delay.h"

#define 	uint8_t		unsigned char 
#define 	uint16_t	unsigned int
#define  	uint32_t	unsigned long

#define     IIC_SCL  PF1
#define     IIC_SDA  PF0
#define     DS1302_CE PF2
#define     SDA_OUT  TRISF0 = 0
#define     SDA_IN   TRISF0 = 1

#define DS1302_WP    0x8E   //写保护位，wp=1，禁止给其他寄存器或者那31个字节的RAM写数据。因此在写数据前wp必须清零

uint8_t DS1302_read_add[7]= {0x81,0x83,0x85,0x87,0x89,0x8b,0x8d};  //读
uint8_t DS1302_write_add[7]={0x80,0x82,0x84,0x86,0x88,0x8a,0x8c};  //写
 //////////////////////////// 秒   分   时   日   月   年  星期


/*-------------------------------------------------
 *  函数名：IIC_WRITE
 *	功能：  IIC把数据data写入制定的位置address
 *  输入：  address，data
 *  输出：  无
 --------------------------------------------------*/
void IIC_WRITE(uint8_t address, uint8_t data)
{
     uint8_t i;
     SDA_OUT;
     DS1302_CE = 0;
     IIC_SCL = 0;
     DelayUs(10);
     DS1302_CE = 1;
     DelayUs(10);
     
     for(i = 0;i < 8;i++)
     {
         IIC_SCL = 0;
         DelayUs(10);
         if(address & 0x01)IIC_SDA = 1;
         else IIC_SDA = 0;
         address >>= 1;
         IIC_SCL = 1;
         DelayUs(10);
     }
     
     for(i=0;i<8;i++)
     {
          IIC_SCL = 0;
          DelayUs(10);
          if(data & 0x01)IIC_SDA = 1;
          else IIC_SDA = 0;
          data >> = 1;
          IIC_SCL = 1;
          DelayUs(10);
     }
     
     IIC_SCL = 0;
     DelayUs(10);
     DS1302_CE = 0;
     DelayUs(10);
}
/*-------------------------------------------------
 *  函数名：IIC_READ
 *	功能：  IIC读出制定位置的数据
 *  输入：  address
 *  输出：  读出address存储器里面的数据iicdata
 --------------------------------------------------*/ 
uint8_t IIC_READ(uint8_t address)
{
    uint8_t i =0,dat = 0,temp = 0;
    
    DS1302_CE = 0;
    DelayUs(5);
    IIC_SCL = 0;
    DelayUs(5);
    DS1302_CE = 1;
    DelayUs(5);
    
    for(i=0;i<8;i++)
    {
        IIC_SCL = 0;
        DelayUs(5);
        if(address & 0x01)IIC_SDA = 1;
        else IIC_SDA = 0;
        address >>= 1;
        IIC_SCL = 1;
        DelayUs(5);
    }
    SDA_IN;
    DelayUs(5);
    
    for(i=0;i<8;i++)
    {
        IIC_SCL = 1;
        DelayUs(5);
        IIC_SCL = 0;
        DelayUs(5);
        temp >>= 1;
		if (IIC_SDA)temp = temp | 0x80; 
    }
    SDA_OUT;
    DS1302_CE = 0;
    IIC_SCL = 0;
    IIC_SDA = 0;
    DelayUs(5);
    return temp;
}


void DS1302_settime(void)
{
    IIC_WRITE(DS1302_WP, 0x00);
    IIC_WRITE(DS1302_write_add[0], 0x00);  //30秒
    IIC_WRITE(DS1302_write_add[1], 0x30);  //30分
    IIC_WRITE(DS1302_write_add[2], 0x15);  //12时
    IIC_WRITE(DS1302_WP, 0x80);
}
volatile uint16_t readsec,readmin,readhour;
void DS1302_readtime(void)
{    
    readsec = IIC_READ(0x81);
    readsec = ((readsec >> 4)*10+(readsec & 0x0f));
    readmin = IIC_READ(0x83);
    readmin = ((readmin >> 4)*10+(readmin & 0x0f));
    readhour = IIC_READ(0x85);
    readhour = ((readhour >> 4)*10+(readhour & 0x0f));
}