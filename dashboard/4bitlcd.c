//#include"header.c"

void lcd_init(void)

{

	IODIR0|=lcd|rs|e;
	lcd_cmd(0x01);
    lcd_cmd(0x02);
    lcd_cmd(0x0c);
    lcd_cmd(0x28);
    lcd_cmd(0x80);

}

void lcd_cmd(unsigned int cmd)

{

	IOCLR0=lcd;
    IOSET0=(cmd&0xf0)>>4;
    IOCLR0=rs;
    IOSET0=e;
    delay(2);
    IOCLR0=e;
    
	IOCLR0=lcd;
    IOSET0=(cmd&0x0f)<<0;
	IOCLR0=rs;
    IOSET0=e;
    delay(2);
	IOCLR0=e;	

}




void lcd_data(unsigned char d)

{

	IOCLR0=lcd;
    IOSET0=(d&0xf0)>>4;
    IOSET0=rs;
    IOSET0=e;
    delay(2);
    IOCLR0=e;


	IOCLR0=lcd;
    IOSET0=(d&0x0f)<<0;
    IOSET0=rs;
    IOSET0=e;
    delay(2);
    IOCLR0=e;  

}

void lcd_string(unsigned char*p)

{
  while(*p)  
  {
     lcd_data(*p++);
}
}

void float_lcd(float f)

 {
	 float d=f;
    int temp;
    temp=d;
    lcd_int(temp);
    lcd_data('.');
    temp=(d-temp)*100;
    lcd_int(temp); 

}


void lcd_int(int n)

{ 
  signed char i;
  unsigned char a[5];

if(n==0)
   lcd_data('0');

else
  {
    if(n<0){
      lcd_data('-');
        n=-n;
	}

for(i=0;i<5;i++)
{
    a[i]=n%10;
        n=n/10;
}
for(--i;i>=0;i--)
     lcd_data(a[i]+48);

}

}

