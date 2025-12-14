#include"header.c"

int main()
{
  int count=0 ;
  frame d2;
  
  node2_init();
  //uart0_init(115200);
  d2.id=0x02;
  d2.rtr=0;
  d2.dlc=4;
  d2.byteA=0;
  d2.byteB=0;
 										
 while(1)
  {
    if((IOPIN0&ir)==0){
	  d2.byteA=++count;
	  //uart0_tx_integer(count);
	  
	  }
	   
	   node2_tx(d2);
	   delay(500);

  }
	
}
void node2_init()
{
  PINSEL1|=0x00014000;
	VPBDIV=1; 
	C2MOD=0x1; //CAN2 into Reset  Mode 
	AFMR=0x2; //accept all receiving messages(data/remote)
	C2BTR=0x001C001D; //B125Kbps @ PLCK=60MHz
	//C2BTR=0x001C0011; //B100Kbps @ PLCK=60MHz
	C2MOD=0x0; //CAN2 into Normal Mode

}
void node2_tx(frame txbyte)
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

