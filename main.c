#include <p30f2010.h>
#define FCY     24576000
#include <libpic30.h> 


_FOSC(CSW_ON_FSCM_OFF & XT_PLL16);
_FWDT(WDT_OFF);
_FBORPOR(MCLR_EN & PBOR_ON & BORV_27 & RST_PWMPIN & PWMxH_ACT_HI & PWMxL_ACT_HI);
_FGS (CODE_PROT_ON)



#include "DataEEPROM.h"
#include "definisions.h" 
#include "globalram.h"

extern void delay_ms (unsigned int delay);
extern signed int slaveread(int x);
extern void feed_buzz(int a,int b,int c);
extern void printmes(unsigned int start);
extern void print_num(signed int numb);
extern void mem_write(signed int *setups);
extern void invon(unsigned int volt);
extern void invoff();
extern void mem_read();
extern void init_PWM();
extern void InitADC1();
extern void lcd_init(); 
extern void comInit();
extern void charger_on();
extern void charger_off();
extern void functionset();
extern void key_scan();
extern void printstring(char*str);
int refresh;

extern signed int errorState;
extern signed int mainsState;
extern signed int chargerstate;
extern signed int switchstate;
extern unsigned int solarswitch;
extern signed int chargemode;
extern signed int mainsVoltage;
extern signed int acresume,achigh;
extern unsigned int msg;
extern int restart_dly;
extern int restart_counter;
extern int mainsPresentCount;
extern signed int vcorrect;
extern signed int    control_ac;
unsigned char slave_error=0;
extern signed int pwon;

extern int  fault_delay;
extern unsigned int lcdledtmr,chrondly;
int CHR_STOP_AT; 
extern unsigned int  solarstarted;

//////////////////////////////////////////////////////////////////////////////////////////
int main (void)
{
__asm("CLR TRISF"); 
TRISE=0X0100;
__asm("CLR TRISD"); 
__asm("CLR TRISC"); 
TRISB=0XFFFF;
__asm("CLR OVDCON"); 

PORTFbits.RF2 = 1;
PORTFbits.RF3 = 1;
__asm("CLR PWMCON1");
PTCONbits.PTEN = 0;
delay_ms(20); 
pwon=0;
mem_read();
init_PWM();
InitADC1();
mainsState=MAINS_NOT_OK;
switchstate=UNKNOWNSW;
lcd_init();
comInit();
delay_ms(3000); 
feed_buzz(200,700,3);
pwon=1;
CHR_STOP_AT=(((long)setbatful*100)/108); 

solarstarted=0;
solarswitch=0; 

while (1)              
{
refresh++;
if(refresh==100)
{
solarvolt=slaveread(0); // to work around this read values (not clarified by client side,
solaramps=slaveread(2); // now this values are used to display in lcd only.
if(solaramps<5)
{
solchled_off
}
else
{
solchled_on
}
solarkwh=slaveread(4); // only used to display in lcd.

fan0
TRISEbits.TRISE4 = 1;
__delay32(10);
if(solarsw==0)
{
if(solarswitch==0)
{
solarswitch=1; 
printdly=0;
lcd_selector=8;
}
ledsol1
if(chargerstate==AC_CHARGER)
{
charger_off();
setbatful=settings[7];
}
}
else
{
if(solarswitch==1)
{
solarswitch=0; 
printdly=0;
lcd_selector=8;
} 
ledsol0
solarstarted=0;
}
TRISEbits.TRISE4 = 0;

batdischr=slaveread(8);
batchr=slaveread(10);
refresh=0;


if(solarvolt<120)
{
solarvolt=0;
batchr=0;
solaramps=0;
solchled_off
}


}
printdly++;
if(printdly>60)
{
printdly=0;
lcd_selector++;
if(lcd_selector>15) 
{
lcd_selector=0;
lcd_init();
PORTFbits.RF2 = 1;
PORTFbits.RF3 = 1;
comInit();
}
}

printmes(msg);

if(heat<673)
{
fan1
if(heat<135)
{
errorState=HEATOVER_TRIP;
{
invoff();
charger_off();
}
}
}
if(heat>720)
fan0





switch(lcd_selector)
{
case 0:
msg=0;//"SOLAR SINE U.P.S";
break;


case 1:
dec=1;
msg=64; //"BATTERY:        ";
print_num(battvolts);
break;


case 2:
msg=56;//"GRID VOLT:      ";
dec=0;
print_num(mainsvolt);
break;

case 3:
dec=0;
msg=352;//TITLE NAME
break;



case 4:
if(switchstate==UPSSWITCH)
msg=40;//" U.P.S  MODE ON "; //40
if(switchstate==INVSWITCH)
msg=32; //"INVERTER MODE ON"; //32
if(switchstate==NOSWITCH)
msg=8;//"   SYSTEM OFF   ";
break;


case 5:
if(mainsState==MAINS_OK)
{  
if(switchstate==UPSSWITCH)
msg=16;//" U.P.S  STANDBY "; // 16
if(switchstate==INVSWITCH)
msg=24;//"INVERTER STANDBY"; //24 
}
else
{
lcd_selector++;
}
break;



case 6:
if(onflag==1)
{
msg=48;//"INVERTER V:     " //48
dec=0;
print_num(acout); 
}
else
{
lcd_selector++;
}
break;


case 7:
if(onflag==1)
{
msg=72;//"LOAD LEVEL %:     "; //72
dec=0;
print_num(loaddisp);  
}
else
{
lcd_selector++;
}
break;

case 8:
if(solarswitch==0)
{
msg=336;//" MAINS PRIORITY "; //336
ledsol0
}
else if(solarswitch==1)
{
msg=344;//" SOLAR PRIORITY "; //344
ledsol1
}
break;

case 9:
if(solarswitch==1)
{
dec=1;
msg=96;//"SOLAR VOLT:     "; //96
print_num(solarvolt); 
}
else
{
lcd_selector++;
}
break;

case 10:
if(solarswitch==1)
{
dec=1;
msg=104;//"SOLAR AMPS:     "; //104
print_num(solaramps);
} 
else
{
lcd_selector++;
}
break;

case 11:
if(solarswitch==1)
{
dec=0;
msg=112;//"SOLAR KWH:      "; //112
print_num(solarkwh);
}
else
{
lcd_selector++;
} 
break;

case 12:

if(chargerstate==AC_CHARGER)
{
dec=0;
msg=80;//GRID CHRGR:       "; //80
print_num(chdisp); 
}
else
{
lcd_selector++;
}
break;


case 13:
if((solarswitch==0)&&(mainsState==MAINS_OK))
msg=144;//LOAD ON GRID"; //80
else if(solarstarted==1)
msg=136;//" LOAD ON SOLAR "; //344
break;



case 14:
if((solarswitch==1)&&(onflag==1))
{
if(batdischr>1)
{
dec=0;
msg=152;//"DISCHARG AMP: "; 
print_num(batdischr);
}
else
{
lcd_selector++;
}
}
else
{
lcd_selector++;
}
break;

case 15:
if(solarswitch==1)
{
dec=1;
msg=88;//"BAT CH AMP: "; 
print_num(batchr);
}
else
{
lcd_selector++;
}
break;

}








if(keytemp>750)
invoff();
exit:
if(setupdly>200)
{
lcdledtmr=0;
setupdly=0;
noset:
printmes(120); //printmes("ENTER SETUP  N  "); 
while(key!=NOKEY)
delay_ms(100);
while(key==NOKEY)
delay_ms(100);
if(key==SETKEY)
goto exit;
if(key==UPKEY)
{
printmes(128);//printmes("ENTER SETUP  Y  ");
while(key!=NOKEY)
delay_ms(100);
while(key==NOKEY)
delay_ms(100);
if(key==SETKEY)
functionset();
}
if(key==DNKEY)
goto noset;
}


while(errorState!=FAULT_CLEARED)
{
lcdledtmr=0;
if(errorState>9)
{
if(mainsState==MAINS_OK)
{
if((errorState==LOWBATT_WARN)||(errorState==LOWBAT_TRIP))
{
chargerstate=CHARGER_OFF;
chargemode=MODE1ON;
charger_on();
}
errorState=FAULT_CLEARED;
olled_off
lbled_off 
break;
}
}

if(keytemp>750)
invoff();


if(errorState==HEATOVER_TRIP)
msg=304;//printstring("TRIP: OVERHEAT  ");

if(errorState==OVERLOAD_WARN)
msg=272;//"WARN: OVERLOAD  "; //272

if(errorState==OVERLOAD_TRIP)
msg=288;//"TRIP: OVERLOAD  "; //336

if(errorState==LOWBATT_WARN)
msg=280;//"WARN: LO BATTERY"; //328

if(errorState==LOWBAT_TRIP)
{
msg=296;//"TRIP: LO BATTERY"; //344
if(battvolts>CHR_STOP_AT)
{
errorState=FAULT_CLEARED;
lbled_off 
break;
}
}

if(errorState==SHORT_TRIP)
msg=328;//"TRIP: O/P SHORT "; //376

if(errorState==NOFEED_TRIP)
msg=312;//"TRIP:NO FEEDBACK"; //360

if(errorState==SYNCFAIL_TRIP)
msg=320;//"TRIP:SYNCH FAULT"; //368

if(errorState==NTCFAIL_TRIP)
msg=304;//"TRIP: NTC FAULT "; //352

printmes(msg);

if(restart_counter<3)
{
if(errorState==OVERLOAD_TRIP)
{
restart_dly++;
delay_ms(20);
if(restart_dly>100)
{
restart_dly=0;
errorState=FAULT_CLEARED;
restart_counter++;
invon(0);
}
}
}
else
{
if(fault_delay>1500)
{
errorState=OVERLOAD_TRIP;
invoff();
change0
}
}
}
}
























}
///////////////////////////////////////////////////////////////////////////	  

