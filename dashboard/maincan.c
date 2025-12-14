#include"header.c"
#include"4bitlcd.c"

int main()
{ 
  frame m1;
  float d1;
  int d2;
  maincan_init();
  lcd_init();
  lcd_string("VEHICLE DASHBOAR");
  lcd_cmd(0xc0);
  lcd_string("D USING CAN");
  delay(1000);
  lcd_cmd(0x01);
  lcd_cmd(0x80);
  lcd_string("   DASHBOARD   ");
  
  while(1)
  {
  delay(500);
 main_rx(&m1);

      if((m1.rtr==0)&&(m1.id==0x01))
	  {
	       d1=m1.byteA;
		   
		  /* lcd_cmd(0x01);
		   lcd_string("   DASHBOARD   ");
		   lcd_cmd(0xc0);
		   lcd_string("Temp ");
		   float_lcd(d1);
		   delay(100);*/
	}
	  if((m1.rtr==0)&&(m1.id==0x02))
	  {
	      d2=m1.byteA;
		  
		  /*lcd_cmd(0x01);
		  lcd_string("   DASHBOARD   ");
		  lcd_cmd(0xc0);
		  lcd_string(" motion ");
		  lcd_data((d2/10)+48);
          lcd_data((d2%10)+48);
		  delay(100); */
		  
	  }
	   
     if(((IOPIN0)&sw1)==0)
		{   
		   lcd_cmd(0x01);
		   lcd_string("   DASHBOARD   ");
		   lcd_cmd(0xc0);
		   lcd_string("Temp ");
		   float_lcd(d1);
		   //delay(500);
		}
		 
		  if(((IOPIN0)&sw2)==0)
	  { 
		  lcd_cmd(0x01);
		  lcd_string("   DASHBOARD   ");
		  lcd_cmd(0xc0);
		  lcd_string(" motion ");
		  lcd_data((d2/10)+48);
          lcd_data((d2%10)+48);
		   //delay(500);
		} 
	}

  }
  
  

void maincan_init(void)
{
  PINSEL1|=0x00014000;
	VPBDIV=1; 
	C2MOD=0x1; //CAN2 into Reset  Mode 
	AFMR=0x02; //accept all receiving messages(data/remote)
	C2BTR=0x001C001D; //B125Kbps @ PLCK=60MHz
 	//C2BTR=0x001C0011; //B100Kbps @ PLCK=60MHz
	C2MOD=0x0; //CAN2 into Normal Mode

} 



void main_rx(frame *m1){
    lcd_cmd(0xc0);
    
    while((C2GSR&0x1)==0);
	
	m1->id=C2RID;
	m1->dlc=(C2RFS>>16)&0xF;
	m1->rtr=(C2RFS>>30)&0x1;
	if(m1->rtr==0){ //if data frame
		m1->byteA=C2RDA;
		m1->byteB=C2RDB;
		}
	C2CMR=(1<<2);//free receiver buffer(imp)

} 

