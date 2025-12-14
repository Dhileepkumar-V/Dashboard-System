#include<lpc21xx.h>
#define lcd 0xf
#define rs 1<<18
#define e 1<<19
#define sw1  1<<5
#define sw2  1<<6
#define ir   1<<12
#define master 1<<5
#define mode  1<<3|1<<4


//data frame format
typedef struct 
{
	unsigned int id;
	unsigned int rtr;
	unsigned int dlc;
	unsigned int byteA;
	unsigned int byteB;
}frame;



//main node
void maincan_init(void);
void main_rx(frame*);
//node 1 function declaration
void node1_init(void);//can initial
void node1_tx(frame );// can transmit
void spi_init(void);
float read(char); 
unsigned char spio(unsigned char s);

//node 2 function declaration
void node2_init(void);//can iniit
void node2_tx(frame txbyte);// can transmit

//lcd
void lcd_init(void);
void lcd_cmd(unsigned int);
void lcd_data(unsigned char);
void lcd_string(unsigned char*);
void lcd_int(int n);
void float_lcd(float f); 


//delay fun
void delay(int a)
{
   T0PR=60000-1;
   T0TCR=0x00;
   T0TCR=0x01;
   while(T0TC<a);
   T0TCR=0X03;
   T0TCR=0X00;

}
/*void uart0_init(unsigned int baud)

{

	PINSEL0|=0x5;

	U0LCR=0x83;

	switch(baud){	

		case 115200:U0DLL=32;	break;//PCLK=60MHz

		case 921600:U0DLL=4;	break;

		default:	U0DLL=32	;	

	}

	U0LCR=0x03;

}
void uart0_tx(unsigned char data){

	U0THR=data;

	while((U0LSR&(1<<5))==0);

}

#include <stdio.h>
void uart0_tx_string(char *ptr){

	while(*ptr!=0){

		U0THR=*ptr;

		while((U0LSR&(1<<5))==0);

		ptr++;

	}

}

void uart0_tx_integer(int num){

	char buf[10];

	sprintf(buf,"%d",num);

	uart0_tx_string(buf);

} */


