#include <MIDI.h>
#include <SPI.h>
#include <Arduino.h>
#include <Wire.h>

#include <EEPROM.h>
#include "header.h"
#include "lut.h"
#include "displaystuff.h"
#include <HardwareSerial.h>
#include <usb_serial.h>
#include <Adafruit_SSD1306.h>

#include <Audio.h>

MIDI_CREATE_INSTANCE(HardwareSerial, Serial1, MIDI); 


#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioSynthWaveform       waveform2; //xy=896.5999755859375,893.2000122070312
AudioSynthWaveform       waveform3; //xy=900.6000289916992,931.2000331878662
AudioSynthWaveform       waveform1;      //xy=902.5999755859375,839.2000122070312
AudioSynthWaveform       waveform4; //xy=909.5999755859375,968.2000122070312
AudioSynthNoisePink      pink1;          //xy=1040.600025177002,1045.200050354004
AudioSynthNoiseWhite     noise1;         //xy=1041.600025177002,1002.2000503540039
AudioMixer4              mixer1;         //xy=1048.5999755859375,904.2000122070312
AudioMixer4              mixer2; //xy=1195.5999755859375,927.3999633789062
AudioOutputPT8211        pt8211_output;  //xy=1360.599967956543,895.199987411499
AudioConnection          patchCord1(waveform2, 0, mixer1, 1);
AudioConnection          patchCord2(waveform3, 0, mixer1, 2);
AudioConnection          patchCord3(waveform1, 0, mixer1, 0);
AudioConnection          patchCord4(waveform4, 0, mixer1, 3);
AudioConnection          patchCord5(pink1, 0, mixer2, 2);
AudioConnection          patchCord6(noise1, 0, mixer2, 1);
AudioConnection          patchCord7(mixer1, 0, mixer2, 0);
AudioConnection          patchCord8(mixer2, 0, pt8211_output, 0);
AudioConnection          patchCord9(mixer2, 0, pt8211_output, 1);
AudioControlSGTL5000     sgtl5000_1;     //xy=1032.6000289916992,1129.1999740600586
// GUItool: end automatically generated code

#define DISPLAY_WIDTH    128
#define DISPLAY_HEIGHT   64
Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, -1);
int rotaryAin, rotaryBin;
int rotaryCount = 0;
int lfodestbuff;
int lastbuff= 0;

int lfodestbuff_mill, lfodestbuff_mill1, lfodestbuff_mill2;
 int dacData;
 int dacthing, dacthing2, dacthing3, dacthing4;
int clrdly = 0;
int i = 0;
int note1, note2, note3, note4;
int iprev = 0;
int returndispbuff = 0;
// int jprev = 0;
 uint16_t uartdata[256];
 int eedata[256];
const float sampleRate = 44100.0;    // sample rate 44.1KHz
volatile int phInc, phInc2, phIncLFO;                  // dds phase increment
volatile unsigned long phAcc, phAcc2, phAccLFO;        // dds phase accumulator
unsigned long tuningWord, tuningWord2, tuningWordLFO;            // dds tuning word (M)
float lfoFreq = 0;
float fOut, fOut2, fOut3, fOut4;      
byte tableAddrWidth;
int rec = '0';
uint8_t bigserialbuffer[4096];
uint8_t numBits(uint32_t num) {
 uint8_t width = 32;                // maximum bit width of number being tested
 while (width) {
    width--;
    if (num & (1 << width)) break;  // look for bit position of first "1" from MSB toward LSB
  }                                 // that eliminates leading zeroes and the number bit width is found
 return (width+1);
 }
 void lfo() {
  tableAddrWidth = numBits(256 - 1); 
  tuningWordLFO = pow(2, 32) * lfoFreq / sampleRate;
  phAccLFO += tuningWordLFO;
  phIncLFO = phAccLFO >> (32 - tableAddrWidth);
  dacData = (lfothingy[phIncLFO] >> 1);
}

int vcoDetuneSmooth() {
	int c3avg = 0;
for (int i=0; i<20; i++) {
c3avg = c3avg + muxC3;
}
c3avg = c3avg/20;
return int(100*(float)c3avg/1023);
//return 50;
}

void setup() {
    // Wire.setClock(1000000);
    // Wire.begin();
            Serial.begin(31250);

    Serial3.begin(31250);
    Serial3.addMemoryForRead(&bigserialbuffer, sizeof(bigserialbuffer)); //resizebuffer
        Wire.begin();
    Wire.setClock(400000);
    delay(1000);
    dma.begin(true);

    delay(20);

    // Initialize OLED using DMA
    oledInitDMA();
    oledClearDMA();
    		while (!oledClearDMA())
		{
		}
drawcurrentwave(lu67, lutSaw);
 //dmaPrint("HELLO WORLD", 0, 0);
  AudioMemory(20);
  sgtl5000_1.enable();
  sgtl5000_1.volume(1);
  EEPROM.get(0, lu67);
  waveform1.arbitraryWaveform(lu67, 1000);
  waveform1.begin(WAVEFORM_ARBITRARY);
  waveform2.arbitraryWaveform(lu67, 1000);
  waveform2.begin(WAVEFORM_ARBITRARY);
	  waveform3.arbitraryWaveform(lu67, 1000);
  waveform3.begin(WAVEFORM_ARBITRARY);
  waveform4.arbitraryWaveform(lu67, 1000);
  waveform4.begin(WAVEFORM_ARBITRARY);

  MIDI.setHandleNoteOn(myNoteOn);
  MIDI.setHandleNoteOff(myNoteOff);
  MIDI.begin(MIDI_CHANNEL_OMNI);

    SPI.begin();
    pinMode(1, OUTPUT); //CV_INH
    pinMode(2, OUTPUT); //A
    pinMode(3, OUTPUT); //B
    pinMode(4, OUTPUT); //C
    pinMode(5, OUTPUT); //wavesel A
    pinMode(8, OUTPUT); //wavesel B

    pinMode(6, OUTPUT); //CS1
    pinMode(12, OUTPUT);

    pinMode(22, INPUT); //mux2
    pinMode(17, INPUT); //mux1
    pinMode(16, INPUT); //mux3

    pinMode(9, OUTPUT); //RotaryselA
    pinMode(10, OUTPUT); //RotaryselB
  SPI.setMOSI(11);
  SPI.setSCK(13);

    
//displaystart();
//drawcurrentwave(lu67, lut);

}



void envelopee() {


       CV0=muxA0;
  alpha1=0.999*cos((1023-CV0)/795);
  alpha1=sqrt(alpha1);  

//   alphaA1=0.999*cos((1023-CV0)/795);
//   alphaA1=sqrt(alphaA1);  
 
 // CV1=analogRead(1);      
 CV1 = muxA1;                // get the release pole location
  alpha2=0.999*cos((1023-CV1)/795);
  alpha2=sqrt(alpha2);  
  
//   alphaA2=0.999*cos((1023-CV1)/795);
//   alphaA2=sqrt(alphaA2); 
  
 //CV2=mux2A;                     // get the (integer) sustain level
sustain = round((drive/1023))*muxA2 + 610;
sustain2 = round((drive2/1023))*muxA2 + 610;
sustain3 = round((drive3/1023))*muxA2 + 610;
sustain4 = round((drive4/1023))*muxA2 + 610;
//   sustainA=CV2<<2;



  //CV3=analogRead(3);                     // get the release pole location (potentially closer to 1.0)
  CV3 = muxA3;
  alpha3=0.99999*cos((1023-CV3)/795);
  alpha3=sqrt(alpha3);

//   alphaA3=0.99999*cos((1023-CV3)/795);
//   alphaA3=sqrt(alphaA3);
envelope= ((1.0-alpha)*drive+alpha*envelope);
envelope2= ((1.0-alphaB)*drive2+alphaB*envelope2);
envelope3= ((1.0-alphaC)*drive3+alphaC*envelope3);
envelope4= ((1.0-alphaD)*drive4+alphaD*envelope4);



//dacWrite2(round(2700-envelope));
if (envelope<4.0) {
  envelope = 0.0;
}
if (envelope2<4.0) {
  envelope2 = 0.0;
}
if (envelope3<4.0) {
  envelope3 = 0.0;
}
if (envelope4<4.0) {
  envelope4 = 0.0;
}
if(decay == false && ((envelope>=(drive-3) && drive==21*velocity1))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decay = true;                                         // set decay flag
      drive=sustain;                                  // drive toward sustain level
      alpha=alpha2;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decay2 == false && ((envelope2>=(drive2-3) && drive2==21*velocity2))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decay2 = true;                                         // set decay flag
      drive2=sustain2;                                  // drive toward sustain level
      alphaB=alpha2;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decay3 == false && ((envelope3>=(drive3-3) && drive3==21*velocity3))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decay3 = true;                                         // set decay flag
      drive3=sustain3;                                  // drive toward sustain level
      alphaC=alpha2;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decay4 == false && ((envelope4>=(drive4-3) && drive4==21*velocity4))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decay4 = true;                                         // set decay flag
      drive4=sustain4;                                  // drive toward sustain level
      alphaD=alpha2;                                         // and set 'time constant' alpha2 for decay phase
      }


}

void envelopeeF() {


       CV0F=muxA4;
  alpha1F=0.999*cos((1023-CV0F)/795);
  alpha1F=sqrt(alpha1F);  

//   alphaA1=0.999*cos((1023-CV0)/795);
//   alphaA1=sqrt(alphaA1);  
 
 // CV1=analogRead(1);      
 CV1F = muxA5;                // get the release pole location
  alpha2F=0.999*cos((1023-CV1F)/795);
  alpha2F=sqrt(alpha2F);  
  
//   alphaA2=0.999*cos((1023-CV1)/795);
//   alphaA2=sqrt(alphaA2); 
  
 //CV2=mux2A;                     // get the (integer) sustain level
 sustainF = round((driveF/1023))*muxA6 + 610;
 sustainF2 =  round((driveF2/1023))*muxA6 + 610;
 sustainF3 =  round((driveF3/1023))*muxA6 + 610;
 sustainF4 =  round((driveF4/1023))*muxA6 + 610;
  //CV3=analogRead(3);                     // get the release pole location (potentially closer to 1.0)
  CV3F = muxA7;
  alpha3F=0.99999*cos((1023-CV3F)/795);
  alpha3F=sqrt(alpha3F);

//   alphaA3=0.99999*cos((1023-CV3)/795);
//   alphaA3=sqrt(alphaA3);
envelopeF= ((1.0-alphaF)*driveF+alphaF*envelopeF);
envelopeF2= ((1.0-alphaFB)*driveF2+alphaFB*envelopeF2);
envelopeF3= ((1.0-alphaFC)*driveF3+alphaFC*envelopeF3);
envelopeF4= ((1.0-alphaFD)*driveF4+alphaFD*envelopeF4);
//dacWrite2(round(2700-envelope));
//dacWrite2(round(2700-envelope));
if (envelopeF<4.0) {
  envelopeF = 0.0;
}

if (envelopeF2<4.0) {
  envelopeF2 = 0.0;
}

if (envelopeF3<4.0) {
  envelopeF3 = 0.0;
}

if (envelopeF4<4.0) {
  envelopeF4 = 0.0;
}
if(decayF == false && ((envelopeF>=(driveF-3) && driveF==2701))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decayF = true;                                         // set decay flag
      driveF=sustainF;                                  // drive toward sustain level
      alphaF=alpha2F;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decayF2 == false && ((envelopeF2>=(driveF2-3) && driveF2==2701))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decayF2 = true;                                         // set decay flag
      driveF2=sustainF2;                                  // drive toward sustain level
      alphaFB=alpha2F;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decayF3 == false && ((envelopeF3>=(driveF3-3) && driveF3==2701))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decayF3 = true;                                         // set decay flag
      driveF3=sustainF3;                                  // drive toward sustain level
      alphaFC=alpha2F;                                         // and set 'time constant' alpha2 for decay phase
      }
if(decayF4 == false && ((envelopeF4>=(driveF4-3) && driveF4==2701))){// if we are in attack phase and we've reached envelope >4000 with drive= 4096, we must be at the end of attack phase
                                                            // so switch to decay...
      decayF4 = true;                                         // set decay flag
      driveF4=sustainF4;                                  // drive toward sustain level
      alphaFD=alpha2F;                                         // and set 'time constant' alpha2 for decay phase
      }
}

void serialstuffs() {

  while (Serial3.available()>=514) {
        byte startbit2 = Serial3.read();

    byte startbit1 = Serial3.read();
    if (((startbit1 << 8) | startbit2) !=5) {
      Serial.println("error");
    }
  
  //Serial.println("23232");

 for (i =0; i<256; i++){
byte low = Serial3.read();
   byte high = Serial3.read();
   
//uartdata[i + iprev ]= (low << 8) | high;
uartdata[i]= (high << 8) | low;


  }
  rec = rec + 1;
  //Serial3.println((uint8_t)rec);
iprev = iprev + 32;

//Serial.println((iprev));

}


 
if (iprev>0) {

  for (int j = 0; j<256; j++) {
    
    Serial.println(uartdata[j]);
lu67[j] = uartdata[j];

  }
  EEPROM.put(0, lu67);
  waveform1.arbitraryWaveform(lu67, 1000);
  waveform1.begin(WAVEFORM_ARBITRARY);
  waveform2.arbitraryWaveform(lu67, 1000);
  waveform2.begin(WAVEFORM_ARBITRARY);
  waveform3.arbitraryWaveform(lu67, 1000);
  waveform3.begin(WAVEFORM_ARBITRARY);
  waveform4.arbitraryWaveform(lu67, 1000);
  waveform4.begin(WAVEFORM_ARBITRARY);

  //eepromwrite(0, eedata, 256);
  iprev = 0;
  drawcurrentwave(lu67, lutSaw);
}  
}
void digienvelopes() {
	if (muxC1>100) {
/*	if (digienv == true) {
		waveform1.amplitude(0.9);
	}else {
		waveform1.amplitude(0);
	}
	if (digienv2 == true) {
		waveform2.amplitude(0.9);
	}else {
		waveform2.amplitude(0);
	}
	if (digienv3 == true) {
		waveform3.amplitude(0.9);
	}else {
		waveform3.amplitude(0);
	}
	if (digienv4 == true) {
		waveform4.amplitude(0.9);
	}else {
		waveform4.amplitude(0);
	}*/
waveform1.amplitude(3*envelope/1000);
waveform2.amplitude(3*envelope2/1000);
waveform3.amplitude(3*envelope3/1000);
waveform4.amplitude(3*envelope4/1000);
	}
}


void loop() {
updateFrameDMA();
  digitalWrite(9, LOW);
  digitalWrite(10, LOW);
     if (muxC6 != rotaryAin){     
     // If the outputB state is different to the outputA state, that means the encoder is rotating clockwise
     if (muxC7 != muxC6) { 
       rotaryCount ++;
     } else {
       rotaryCount --;
     }
     Serial.print("Position: ");
     Serial.println(rotaryCount);
   } 
   rotaryAin = muxC6; // Updates the previous state of the outputA with the current state
 if (rotaryCount>=100){
  rotaryCount = 100;
 }
 if (rotaryCount<=0) {
  rotaryCount = 0;
 }
 lfoFreq = rotaryCount;

    if (!ismoving) {

	if (movebuff ==1) {
//	    if (clrdly == 0) {
 //           clrdly = millis();
 //       } 




	/*	while (dmaI2CComplete() == DMA_BUSY) {
			if (millis() > (clrdly +1000)) {
			resetDisplayDMA();
			break;
			}*/

}
movebuff = 0;
                    if (muxC0<100) {
drawcurrentwave(lu67, lu67);
}

else if (muxC0>=100 && muxC0<500)
{
  drawcurrentwave(lu67, lutSaw);
  
}
else if (muxC0>=500 && muxC0 <750) {
  ///drawcurrentwave(lu67, lutSqr);

}
else if (muxC0>=750) {
  //drawcurrentwave(lu67, lutTri);
}
                

  
  }
  
if (muxB2 ==0 && lfodestbuff ==0 && millis() -lfodestbuff_mill2>500) {
  
  lfodestbuff = 1;
  lfodestbuff_mill = millis();
}
else if (muxB2 ==0 && lfodestbuff ==1 && millis() -lfodestbuff_mill>500) {
  lfodestbuff = 2;
  lfodestbuff_mill1 = millis();
}
else if (muxB2==0 && lfodestbuff==2 && millis() -lfodestbuff_mill1>500) {
   lfodestbuff_mill2 = millis();
  lfodestbuff =0;
}
// lastbuff = lfodestbuff;
  serialstuffs();
/*  if (muxC1<100) {
waveform1.amplitude(0);
waveform2.amplitude(0);
waveform3.amplitude(0);
waveform4.amplitude(0);

}
else {
waveform1.amplitude(0.9);
waveform2.amplitude(0.9);
waveform3.amplitude(0.9);
waveform4.amplitude(0.9);
}*/
      
   waveform1.frequency(freq1);
   waveform2.frequency(freq2);
waveform3.frequency(freq3);
   waveform4.frequency(freq4);

   while(MIDI.read()){};
lfo();

if (lfodestbuff == 1){
dacthing =round(((float)dacData/24576)*note1*15+ int(100*(float)muxC2/1023 - 50) +note1*15);
dacthing2 =round(((float)dacData/24576)*note2*15.5+ int(100*(float)muxC2/1023 - 50) +note2*15.5/2);
dacthing3 =round(((float)dacData/24576)*note3*14.83+ int(100*(float)muxC2/1023 - 50) +note3*14.83/2);
dacthing4 =round(((float)dacData/24576)*note4*14.89+ int(100*(float)muxC2/1023 - 50) +note4*14.89/2 +1 );


}
else {
dacthing =round(note1*15 + vcoDetuneSmooth() - 50);
dacthing2 =round(note2*15.5 + vcoDetuneSmooth() - 50);
dacthing3 =round(note3*14.83 + vcoDetuneSmooth() - 50);
dacthing4 =round(note4*14.89 + vcoDetuneSmooth() - 50) + 1;
}
if (muxC0<100) {
digitalWrite(5, HIGH);
digitalWrite(8, HIGH);
}
else if (muxC0>=100 && muxC0<500)
{
  digitalWrite(5, LOW);
digitalWrite(8, LOW);
}
else if (muxC0>=500 && muxC0 <750) {
  digitalWrite(5, HIGH);
digitalWrite(8, LOW);
}
else if (muxC0>=750) {
  digitalWrite(5, LOW);
digitalWrite(8, HIGH);
}

mux();
envelopee();
envelopeeF();
digienvelopes(); 
Serial.println(envelopeF3);
  //  waveform1.frequency(freq1);
//dacWrite1(dacthing, 0);
//dacWrite1(430, 1);

//digitalWrite(1, HIGH); //CV_INH

//digitalWrite(1, LOW); //CV_INH
// muxA0 = analogRead(17);
// muxB0 = analogRead(20);
//delayMicroseconds(5);



}
