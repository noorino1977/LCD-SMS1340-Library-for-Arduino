#ifndef SMS1340_H_
#define SMS1340_H_

#include <Wire.h>
 

class SMS1340 {
public:

    uint8_t segment0;
    uint8_t segment2;
    uint8_t segment4;
    uint8_t segment6;
    uint8_t segment8;
    uint8_t segment10;
    uint8_t segment12;
    uint8_t segment14;
    uint8_t segment16;
    uint8_t segment18;
    uint8_t segment20;
    uint8_t segment22;
    uint8_t segment24;
    uint8_t segment26;
    uint8_t segment28;
    uint8_t segment30;
    uint8_t segment32;
    uint8_t segment34;
    uint8_t segment36;
    uint8_t segment38;
    unsigned int  freq10MHz;  
    unsigned int  freq1MHz;   
    unsigned int  freq100kHz;
    unsigned int  freq10kHz;  
    unsigned int  freq1kHz;  
    unsigned int  freq100Hz;  
    unsigned int  freq10Hz;   
    unsigned int  freq1Hz;  
    bool ifplusstat, ifminstat;


    SMS1340(uint8_t addr = 0x38);

    bool begin();
    void writeLCD(uint8_t addr, uint8_t value);
    void showfreq( unsigned long datas);
    void showvolt( float data);
    void showmodessb(uint8_t mod);
    void showlockonoff(bool in);
    void showvalmem(int data);
    void showstep(uint8_t stepp);
    void showBFO(uint8_t onoffchng);
    void showsignalbar(int data);
    void showRX();
    void showdotfreq();
    void showTX();
    void showoff(bool val);
    void showsplit(bool val);
    void showVFOAB(bool val);
    void show1MHz(bool val);
    void showRIT(bool val);
    void showSET(bool val);
    void show1F(bool val);
    void showGEN(bool val);
    void showMODEL(bool val);
    void showSAVE(bool val);
    void showIFplus(bool val);
    void showIFmin(bool val);


    void clear();

private:
    uint8_t _addr;
    uint8_t  angka2segment(uint8_t in);
};

#endif


/*
ALAMAT LCD
SEGMENT 0 = RIT , SET, 1 IF, GEN,  GRS BWH MERAH, GRS BWH MERAH, MODEL , TITIK KUNING. 
SEGMENT 2 = GRS BWH MERAH, BFO CHG , GRS BWH MERAH, BFO OFF, TITIK KUNING, GRS BWH MERAH, BFO ON, GRS BWH MERAH.
SEGMENT 4 = IF- , IF+, BARMERAH 9, BARMERAH 8, BARMERAH 4,  BARMERAH 5, BARMERAH 6,  BARMERAH 7.
SEGMENT 6 =  BARMERAH 3,  BARMERAH 2,  BARMERAH 1,  BARKUNING 8, BARKUNING 4, BARKUNING 5, BARKUNING 6, BARKUNING 7. 
SEGMENT 8 =  BARKUNING 3, BARKUNING 2, BARKUNING 1,   BARBIRU 11,   BARBIRU 7,   BARBIRU 8,   BARBIRU 9,   BARBIRU 10. 
SEGMENT 10 = BARBIRU 6,  BARBIRU 5,  BARBIRU 4,  BARBIRU 2,  BARBIRU 0,  BARBIRU 1,  BARBIRU 2,  BARBIRU 3.
SEGMENT 12 = GRS BWH MERAH, TX, OFF , RX, SPILT, VFO B, VFO A, DIGIT ANGKA 1 MHZ
SEGMENT 14 = Digit 1 Volt, ADIBA
SEGMENT 16 = Digit 2 Volt, TITIK
SEGMENT 18 = Digit 3 Volt, VOLT
SEGMENT 20 = Digit 1 MEM, MHZ
SEGMENT 22 = Digit 2 MEM, MEM
SEGMENT 24 = Digit 2 MEM, SAVE
SEGMENT 26 = DIGIT 1, LOCK
SEGMENT 28 = DIGIT 2, LSB
SEGMENT 30 = DIGIT 3, USB
SEGMENT 32 = DIGIT 4, AM
SEGMENT 34 = DIGIT 5, CW
SEGMENT 36 = DIGIT 6, FM
SEGMENT 38 = DIGIT 7, SDR
*/ 