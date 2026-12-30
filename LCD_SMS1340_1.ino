#include <Wire.h>
#include "SMS1340.h"

SMS1340 lcd(0x38);
 
unsigned char model = 1;
unsigned char  bandz = 3;
static unsigned char  freq_str[16];
static unsigned char  freq_str2[6];
static unsigned char  freq_str3[3];
unsigned char  buf[16];
unsigned char  buf1[16];
unsigned char  wdata[4];
unsigned char  rdata[4];
unsigned long  freqA = 7052002UL;
unsigned long  freqB = 14077000UL;
unsigned long  freqBFOLSB  = 9000000UL;
unsigned long  freqBFOUSB  = 9000000UL;
unsigned long  xtalcalb    = 25000000UL;
unsigned long  tempFreq = 7052002UL;
 
unsigned int    counteeprom = 0;
unsigned char   stepz = 4;
unsigned long   step = 1;
signed char     d;
signed char     counterSet = 1;
unsigned int    adc_value = 0;  // Variabel untuk menyimpan hasil ADC 
unsigned int    lastADC = 0;
unsigned int    tempADC = 0; 
unsigned int    adjustSmeter = 600;
signed char     adcmapped;
unsigned char   tempp = 0;
float voltase = 9.8;
 
bool vfoAB = 0;
bool lastPTT = 0;
bool onoffBFO = 1;
bool muuter = 1;
  
#define EE_FREQ_ADDR   	1   	// Frekuensi  
#define EE_MODE   			9    // AM/USB/LSB 
#define EE_STEPTUNE		  10 
#define EE_VOLUME  			11
#define EE_LASTBAND		  12 
#define EE_PRESET_A   	13 
#define EE_PRESET_B   	23     
#define EE_IFLSB_FREQ   33   
#define EE_ADJ_SMTR	   	43 
#define EE_IFUSB_FREQ	 	48  
#define EE_BFO_ONOFF	 	58  
#define EE_XTALCALB  	 	68 
#define EE_FREQBAND1 	 	68+(9*1) 
#define EE_FREQBAND2 	 	68+(9*2) 
#define EE_FREQBAND3 	 	68+(9*3) 
#define EE_FREQBAND4 	 	68+(9*4) 
#define EE_FREQBAND5 	 	68+(9*5)  
#define EE_FREQBAND6 	 	68+(9*6)  
 
void setup(){
  Serial.begin(115200);
  lcd.begin();
  lcd.clear();
  delay(100);
  awal();
  Serial.println("OK");
}

void loop(){
        delay(100);
        int aa = random(0,1024);//analogRead(36);
        int bb;
        bb =  map(aa, 0, 1024, 0, 30);
        lcd.showsignalbar(bb);  // val 0-30
}

void awal(){
    lcd.showfreq(freqA);  
    lcd.showmodessb(5); //1=LSB 2=USB 3=AM 4=CW 5=FM 6=SDR
    lcd.showstep(5);
    lcd.showlockonoff(true);
    lcd.showvolt(voltase);
    lcd.showvalmem(001);
    lcd.showBFO(2); //1 on  2 off  3 chng
    lcd.showRX();
    //lcd.showTX();
    lcd.showdotfreq();
    lcd.showoff(true);
    lcd.showsplit(true);
    lcd.showVFOAB(true); //true VFO A, false VFO B
    lcd.show1MHz(true);
    lcd.showRIT(true);
    lcd.showSET(true);
    lcd.show1F(true);
    lcd.showGEN(true);
    lcd.showMODEL(true);
    lcd.showSAVE(true);
    lcd.showIFplus(true);
    lcd.showIFmin(true);
}

 

