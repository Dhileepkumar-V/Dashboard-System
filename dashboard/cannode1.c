#include"header.c"

int main()
{ 
   frame d1;
   int temp;
   
   node1_init();
   spi_init();
  //DATA FRAME SETING
  d1.id=0x01;
  d1.rtr=0;
  d1.dlc=4;
  d1.byteB=0;

while(1)
  {
    temp=read(0);
	d1.byteA=temp;
	  node1_tx(d1);
	  delay(1000);
	}

  }

//CAN Controller initiallize
void node1_init(void)
{
  PINSEL1|=0x00014000;
	VPBDIV=1; 
	C2MOD=0x1; //CAN2 into Reset  Mode 
	AFMR=0x2; //accept all receiving messages(data/remote)
	C2BTR=0x001C001D; //B125Kbps @ PLCK=60MHz
	//C2BTR=0x001C0011; //B100Kbps @ PLCK=60MHz
	C2MOD=0x0; //CAN2 into Normal Mode

}
// CAN Controller transmiterr
void node1_tx(frame txbyte)
{
   C2TID1=txbyte.id;
   C2TFI1=(txbyte.dlc<<16);
	if((txbyte.rtr)==0)
	{
    C2TFI1&=~(1<<30);
		C2TDA1=txbyte.byteA;
		C2TDB1=txbyte.byteB;
	}
	else
		C2TFI1|=(1<<30);
	C2CMR=(1<<0)|(1<<5);//Start Xmission & select Tx Buf1
	while((C2GSR&(1<<3))==0);//wait for data Xmission
}

 // SPI Controller initiallization
 void spi_init(void)

{

   PINSEL0=0X00001500; //SELECTING CHIPSELSCT ,MOSI,MISO FUNCTIONALITY
   IODIR0|=1<<7; // CLK PIN
   S0SPCCR=150;//TO CONTRO CLK FREQ
   S0SPCR =master|mode;//to set as master and 
   IOSET0=1<<7;                   //clk low and start transmission from 2 clk
}

// to read data	 and convert to analog value

float read(char ch)

{

  unsigned char sense1;
  unsigned  char sense2;
  int temp;

  IOCLR0=1<<7;
  spio(0x06);
  sense1=spio(ch<<6);
  sense2=spio(0x00);
  IOSET0=1<<7;
  temp =((((sense1&0x0f)<<8))|sense2);
 return ((temp*3.3)/4096)*100;   
}		 

// to send channel adders and recive data

unsigned char spio(unsigned char s)

{

int stat;
stat=S0SPSR;                     

  S0SPDR=s;
  while(((S0SPSR>>7)&1)==0);
  return S0SPDR;

}
