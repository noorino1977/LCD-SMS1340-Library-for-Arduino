#include "SMS1340.h"

SMS1340::SMS1340(uint8_t addr) {
    _addr = addr;
}

bool SMS1340::begin() {
    Wire.begin();
    writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
    return true;
}


void SMS1340::writeLCD(uint8_t addr, uint8_t value){
  Wire.beginTransmission(_addr);
  Wire.write(addr);
  Wire.write(value);
  Wire.endTransmission();
}
uint8_t  SMS1340::angka2segment(uint8_t in){
  uint8_t result;
  if (in ==0)  result = 0b11111010;
  else if (in ==1)  result = 0b00001010; 
  else if (in ==2)  result = 0b11010110;  
  else if (in ==3)  result = 0b10011110;  
  else if (in ==4)  result = 0b00101110;  
  else if (in ==5)  result = 0b10111100;  
  else if (in ==6)  result = 0b11111100;  
  else if (in ==7)  result = 0b00011010;  
  else if (in ==8)  result = 0b11111110;  
  else if (in ==9)  result = 0b10111110;  
  return result;
}

void SMS1340::showfreq( unsigned long datas){
  uint8_t temp; writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
  freq10MHz = (datas/10000000)%10;  segment26 = angka2segment(freq10MHz); writeLCD(26, segment26);
  freq1MHz = (datas/1000000)%10;    segment28 = angka2segment(freq1MHz);  writeLCD(28, segment28);
  freq100kHz= (datas/100000)%10;    segment30 = angka2segment(freq100kHz);writeLCD(30, segment30);
  freq10kHz =(datas/10000)%10;      segment32 = angka2segment(freq10kHz); writeLCD(32, segment32);
  freq1kHz  =(datas/1000)%10;       segment34 = angka2segment(freq1kHz);  writeLCD(34, segment34);
  freq100Hz =(datas/100)%10;        segment36 = angka2segment(freq100Hz); writeLCD(36, segment36);
  freq10Hz =(datas/10)%10;          segment38 = angka2segment(freq10Hz);  writeLCD(38, segment38);
} 

void SMS1340::showvolt( float data){
  uint8_t temp1, temp2, temp3; writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
  int convert;
    convert = data * 10;
    temp1 =(convert/100)%10;  temp1 = angka2segment(temp1);  writeLCD(14, temp1);
    temp2 =(convert/10)%10;   temp2 = angka2segment(temp2); temp2 |= (1 << 0); writeLCD(16, temp2);
    temp3 =(convert/1)%10;    temp3 = angka2segment(temp3); temp3 |= (1 << 0); writeLCD(18, temp3);
} 

void SMS1340::showmodessb(uint8_t mod){
  uint8_t temp; 
  writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
  segment28 |= (0 << 0);  writeLCD(28, segment28);
  segment30 |= (0 << 0);  writeLCD(30, segment30);
  segment32 |= (0 << 0);  writeLCD(32, segment32);
  segment34 |= (0 << 0);  writeLCD(34, segment34);
  segment36 |= (0 << 0);  writeLCD(36, segment36);
  segment38 |= (0 << 0);  writeLCD(38, segment38);
  writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
       if  (mod==1) {segment28 |= (1 << 0);  writeLCD(28, segment28);}
  else if  (mod==2) {segment30 |= (1 << 0);  writeLCD(30, segment30);}
  else if  (mod==3) {segment32 |= (1 << 0);  writeLCD(32, segment32);}
  else if  (mod==4) {segment34 |= (1 << 0);  writeLCD(34, segment34);}
  else if  (mod==5) {segment36 |= (1 << 0);  writeLCD(36, segment36);}
  else if  (mod==6) {segment38 |= (1 << 0);  writeLCD(38, segment38);}
} 

void SMS1340::showlockonoff(bool in){
  uint8_t temp; writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
       if (in ==false) {segment26 |= (0 << 0);  writeLCD(26, segment26);}
  else if (in ==true)  {segment26 |= (1 << 0);  writeLCD(26, segment26);}
}

void SMS1340::showvalmem(int data){
  writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
  segment20 =(data/100)%10;  segment20 = angka2segment(segment20); segment20 |= (1 << 0); writeLCD(20, segment20);
  segment22 =(data/10)%10;   segment22 = angka2segment(segment22); segment22 |= (1 << 0); writeLCD(22, segment22);
  segment24 =(data/1)%10;    segment24 = angka2segment(segment24); segment24 |= (0 << 0); writeLCD(24, segment24);
} 

void SMS1340::showstep(uint8_t stepp){
    writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
    segment0 |= (0 << 2); segment0 |= (0 << 3); writeLCD(0, segment0);
    writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
    segment2 |= (0 << 0); segment0 |= (0 << 2); segment0 |= (0 << 5);  segment0 |= (0 << 7);  writeLCD(2, segment2);
   
         if (stepp == 1) { segment0 |= (1 << 2); writeLCD(0, segment0);}
    else if (stepp == 2) { segment0 |= (1 << 3); writeLCD(0, segment0);}
    else if (stepp == 3) { segment2 |= (1 << 7); writeLCD(2, segment2);}
    else if (stepp == 4) { segment2 |= (1 << 5); writeLCD(2, segment2);}
    else if (stepp == 5) { segment2 |= (1 << 0); writeLCD(2, segment2);}
    else if (stepp == 6) { segment2 |= (1 << 2); writeLCD(2, segment2);}
}
void SMS1340::showBFO(uint8_t onoffchng){
    writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
    segment2 |= (0 << 1); segment0 |= (0 << 4); segment0 |= (0 << 6);  writeLCD(2, segment2);  
    writeLCD(0xE0, 0x70);  delay(10);  writeLCD(0xE0, 0x48);  delay(10); 
         if (onoffchng == 1) { segment2 |= (1 << 1); writeLCD(2, segment2);}
    else if (onoffchng == 2) { segment2 |= (1 << 4); writeLCD(2, segment2);}
    else if (onoffchng == 3) { segment2 |= (1 << 6); writeLCD(2, segment2);}
}

void SMS1340::showsignalbar(int data){
      //SEGMENT 4 = IF- , IF+, BARMERAH 9, BARMERAH 8, BARMERAH 4,  BARMERAH 5, BARMERAH 6,  BARMERAH 7.
      //SEGMENT 6 =  BARMERAH 3,  BARMERAH 2,  BARMERAH 1,  BARKUNING 8, BARKUNING 4, BARKUNING 5, BARKUNING 6, BARKUNING 7. 
      //SEGMENT 8 =  BARKUNING 3, BARKUNING 2, BARKUNING 1,   BARBIRU 12,   BARBIRU 8,   BARBIRU 9,   BARBIRU 10,   BARBIRU 11. 
      //SEGMENT 10 = BARBIRU 7,  BARBIRU 6,  BARBIRU 5,  BARBIRU 4,  BARBIRU 0,  BARBIRU 1,  BARBIRU 2,  BARBIRU 3.
          int signal = data;
          writeLCD(0xE0, 0x70);  delay(5);  writeLCD(0xE0, 0x48);  delay(5); 
                if (signal == 1) segment10 = 0b00001000;
          else if (signal == 2) segment10 = 0b00001100;
          else if (signal == 3) segment10 = 0b00001110;
          else if (signal == 4) segment10 = 0b00001111;
          else if (signal == 5) segment10 = 0b00011111;
          else if (signal == 6) segment10 = 0b00111111;
          else if (signal == 7) segment10 = 0b01111111;
          else if (signal >= 8) segment10 = 0b11111111;
          writeLCD(10, segment10);
               if (signal < 9 )   segment8 = 0b00000000;
          else if (signal == 9)   segment8 = 0b00001000;
          else if (signal == 10)  segment8 = 0b00001100;
          else if (signal == 11)  segment8 = 0b00001110;
          else if (signal == 12)  segment8 = 0b00001111;
          else if (signal == 13)  segment8 = 0b00011111;
          else if (signal == 14)  segment8 = 0b00111111;
          else if (signal == 15)  segment8 = 0b01111111;
          else if (signal >= 16)  segment8 = 0b11111111;
          writeLCD(8, segment8);
               if (signal < 17 )  segment6 = 0b00000000;
          else if (signal == 17)  segment6 = 0b00001000;
          else if (signal == 18)  segment6 = 0b00001100;
          else if (signal == 19)  segment6 = 0b00001110;
          else if (signal == 20)  segment6 = 0b00001111;
          else if (signal == 21)  segment6 = 0b00011111;
          else if (signal == 22)  segment6 = 0b00111111;
          else if (signal == 23)  segment6 = 0b01111111;
          else if (signal >= 24)  segment6 = 0b11111111;
          writeLCD(6, segment6);
               if (signal < 25 )  segment4 = 0b00000000;
          else if (signal == 25)  segment4 = 0b00001000;
          else if (signal == 26)  segment4 = 0b00001100;
          else if (signal == 27)  segment4 = 0b00001110;
          else if (signal == 28)  segment4 = 0b00001111;
          else if (signal == 29)  segment4 = 0b00011111;
          else if (signal >= 30)  segment4 = 0b00111111;

          if (ifplusstat==true) segment4 |= (1 << 6);
          if (ifminstat==true) segment4 |= (1 << 7);
          writeLCD(4, segment4);
} 
void SMS1340::showTX() {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
    segment12 |= (0 << 4); segment12 |= (1 << 6); writeLCD(12, segment12);
}
void SMS1340::showRX() {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
    segment12 |= (1 << 4); segment12 |= (0 << 6); writeLCD(12, segment12);
}

void SMS1340::showdotfreq() {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
    segment0 |= (1 << 0); segment2 |= (1 << 3); writeLCD(0, segment0);  delay(1); writeLCD(2, segment2);
}
void SMS1340::showoff(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment12 |= (1 << 5);}
    else if (val==false) {segment12 |= (0 << 5);}  
    writeLCD(12, segment12);  
}
void SMS1340::showsplit(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment12 |= (1 << 3);}
    else if (val==false) {segment12 |= (0 << 3);}  
    writeLCD(12, segment12);  
}
void SMS1340::showVFOAB(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment12 |= (1 << 1);segment12 |= (0 << 2);}
    else if (val==false) {segment12 |= (0 << 1);segment12 |= (1 << 2);}
    writeLCD(12, segment12);  
}
void SMS1340::show1MHz(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment12 |= (1 << 0); }
    else if (val==false) {segment12 |= (0 << 0); }
    writeLCD(12, segment12);  
} 
void SMS1340::showRIT(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment0 |= (1 << 7); }
    else if (val==false) {segment0 |= (0 << 7); }
    writeLCD(0, segment0);  
}  

void SMS1340::showSET(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment0 |= (1 << 6); }
    else if (val==false) {segment0 |= (0 << 6); }
    writeLCD(0, segment0);  
} 
void SMS1340::show1F(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment0 |= (1 << 5); }
    else if (val==false) {segment0 |= (0 << 5); }
    writeLCD(0, segment0);  
} 
void SMS1340::showGEN(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment0 |= (1 << 4); }
    else if (val==false) {segment0 |= (0 << 4); }
    writeLCD(0, segment0);  
} 
void SMS1340::showMODEL(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment0 |= (1 << 1); }
    else if (val==false) {segment0 |= (0 << 1); }
    writeLCD(0, segment0);  
} 
void SMS1340::showSAVE(bool val) {
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment24 |= (1 << 0); }
    else if (val==false) {segment24 |= (0 << 0); }
    writeLCD(24, segment24);  
}
void SMS1340::showIFplus(bool val) {
    ifplusstat=val;
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment4 |= (1 << 6); }
    else if (val==false) {segment4 |= (0 << 6); }
    writeLCD(4, segment4);  
}
void SMS1340::showIFmin(bool val) {
    ifminstat=val;
    writeLCD(0xE0, 0x70);  delay(1);  writeLCD(0xE0, 0x48);  delay(1); 
         if (val==true)  {segment4 |= (1 << 7); }
    else if (val==false) {segment4 |= (0 << 7); }
    writeLCD(4, segment4);  
}
void SMS1340::clear() {
    writeLCD(0xE0, 0x70);  delay(5);  writeLCD(0xE0, 0x48);  delay(5); 
    for (uint8_t i = 0; i < 40; i+=2) {
        writeLCD(i, 0x00);
    }
}

