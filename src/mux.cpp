#include "header.h"
#include "displaystuff.h"
#include "lut.h"
#include <Arduino.h>
int A0old, A1old, A2old, A3old;
int B0old, B1old, B2old, B3old;
int C0old, C1old, C2old, C3old;
char bufferthing[4];
int movebuff;
int timethngy;
int clrdly1 = 0;
static float smoothA0 = 0.0f;
static int lastShownA0 = -9999;
static uint32_t lastAnimTick = 0;
void mux() {
digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, LOW); //A
digitalWrite(3, LOW); //B
digitalWrite(4, LOW); //C
dacWrite1(2700- envelope, 0);//vca1_cv
dacWrite1(2700- envelope3, 1);//vca3_cv
dacWrite2(dacthing, 0); //vco1_cv
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA0 = analogRead(17);
muxB0 = analogRead(22); //VCF (misc1)
muxC0 = analogRead(16); //vcoshape
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, HIGH); //A
digitalWrite(3, LOW); //B
digitalWrite(4, LOW); //C
if (lfodestbuff ==2){
    Serial.println(dacData);
    dacWrite1(500+ int((dacData/50)+ 1.5*muxB0), 0); //vcf1_cv

}else {
dacWrite1(0.25*envelopeF + 1.5*muxB0, 0); //vcf1_cv
}

dacWrite1(muxB1 * 4, 1); //res3+cv
dacWrite2(dacthing2, 0); //vco2_cv
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA1 = analogRead(17);
muxB1 = analogRead(22); //res (LFO_Dest)
muxC1 = analogRead(16); //digioscshape
delayMicroseconds(5);


digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, LOW); //A
digitalWrite(3, HIGH); //B
digitalWrite(4, LOW); //C
dacWrite1(muxB1 * 4, 0); //res1+cv
if (lfodestbuff ==2){

    dacWrite1(500+ int((dacData/50)+ 1.5*muxB0), 1); //vcf3_cv
}
else {
dacWrite1(0.25*envelopeF3 + 1.5*muxB0, 1); //vcf3_cv
}
dacWrite2(dacthing3, 0); //vco3_cv
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA2 = analogRead(17);
muxB2 = digitalRead(22);
muxC2 = analogRead(16); //vco_tune
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, HIGH); //A
digitalWrite(3, HIGH); //B
digitalWrite(4, LOW); //C
dacWrite1(1500, 0); //pwm
dacWrite2(dacthing4, 0); //vco4_cv
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA3 = analogRead(17);
// muxB0 = analogRead(20);
muxC3 = analogRead(16); //digiosc_tune
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, LOW); //A
digitalWrite(3, LOW); //B
digitalWrite(4, HIGH); //C
dacWrite1(2700 - envelope2, 0); //vca2cv???
dacWrite1(2700 - envelope4, 1); //vca4cv???
dacWrite2(429, 0); //vco1_offset
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA4 = analogRead(17);
// muxB0 = analogRead(20);
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, HIGH); //A
digitalWrite(3, LOW); //B
digitalWrite(4, HIGH); //C
		       //
if (lfodestbuff ==2){
    Serial.println(dacData);
    dacWrite1(500+ int((dacData/50)+ 1.5*muxB0), 0); //vcf2_cv

    dacWrite1(500+ int((dacData/50)+ 1.5*muxB0), 1); //vcf4_cv
}else {
dacWrite1(0.25*envelopeF2 + 1.5*muxB0, 0); //vcf2_cv
dacWrite1(0.25*envelopeF4 + 1.5*muxB0, 1); //vcf4_cv
}
dacWrite2(415, 0); //vco_2 offset
//dacWrite2(430, 0); 
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA5 = analogRead(17);
// muxB0 = analogRead(20);
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, LOW); //A
digitalWrite(3, HIGH); //B
digitalWrite(4, HIGH); //C
//dacWrite1(0, 0);
dacWrite2(426, 0); //vco_3 offset 
dacWrite1(muxB1 * 4, 0); //res2+cv
dacWrite1(muxB1 * 4, 1); //res4+cv
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA6 = analogRead(17);
// muxB0 = analogRead(20);
muxC6 = digitalRead(16);
delayMicroseconds(5);

digitalWrite(1, HIGH); //CV_INH
digitalWrite(2, HIGH); //A
digitalWrite(3, HIGH); //B
digitalWrite(4, HIGH); //C
//dacWrite1(0, 0);
dacWrite2(429, 0); //vco_4 offset
delayMicroseconds(5);
digitalWrite(1, LOW); //CV_INH
muxA7 = analogRead(17);
// muxB0 = analogRead(20);
muxC7 = digitalRead(16);
delayMicroseconds(5);

//int wakeThreshold = ismoving ? 12 : 25;

//if (abs(muxA0 - A0old) > wakeThreshold) {
if ((muxA0 > A0old + 10) || (muxA0 < A0old - 10)) {
    timethngy = millis();
    ismoving = true;
    A0old = muxA0;

sprintf(bufferthing, "%s%d", "Attack1\n", muxA0);
    drawTextBuffer(bufferthing, 0, 0);
movebuff = 1;

}
else if (movebuff==1 && millis() - timethngy > 500) {
    ismoving = false;
}
else {
	movebuff = 1;
}






if ((muxA1> A1old+10) || (muxA1<A1old-10)) {
    timethngy = millis();
    ismoving = true;
     A1old = muxA1;
sprintf(bufferthing, "%s%d", "Decay1\n", muxA1);
    drawTextBuffer(bufferthing, 0, 0);
movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxA2> A2old+10) || (muxA2<A2old-10)) {
    timethngy = millis();
    ismoving = true;

 A2old = muxA2;
   sprintf(bufferthing, "%s%d", "Sustain1\n", muxA2);
    drawTextBuffer(bufferthing, 0, 0);
    movebuff = 1;
}
     else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxA3> A3old+10) || (muxA3<A3old-10)) {
    timethngy = millis();
    ismoving = true;

sprintf(bufferthing, "%s%d", "Release1\n", muxA3);
    
    drawTextBuffer(bufferthing, 0, 0);
     A3old = muxA3;
     movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxB0> B0old+10) || (muxB0<B0old-10)) {
    timethngy = millis();
    ismoving = true;

    
       sprintf(bufferthing, "%s%d", "VCF\n", muxB0);
    drawTextBuffer(bufferthing, 0, 0);
     B0old = muxB0;
     movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxB1> B1old+15) ||( muxB1<B1old-15)) {
    timethngy = millis();
    ismoving = true;
    sprintf(bufferthing, "%s%d", "Resonance\n", muxB1);
    drawTextBuffer(bufferthing, 0, 0);
     B1old = muxB1;
     movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxC0> C0old+15) || (muxC0<C0old-15)) {
    timethngy = millis();
    ismoving = true;

    C0old = muxC0;
    if (muxC0<100) {
	sprintf(bufferthing, "%s%s", "VCO Shape\n", "OFF");
    drawTextBuffer(bufferthing, 0, 0);

}
else if (muxC0>=100 && muxC0<500)
{
	sprintf(bufferthing, "%s%s", "VCO Shape\n", "SAW");
    drawTextBuffer(bufferthing, 0, 0);
}
else if (muxC0>=500 && muxC0 <750) {
	sprintf(bufferthing, "%s%s", "VCO Shape\n", "SQR");
    drawTextBuffer(bufferthing, 0, 0);

}
else if (muxC0>=750) {
	sprintf(bufferthing, "%s%s", "VCO Shape\n", "TRI");
    drawTextBuffer(bufferthing, 0, 0);
}
	 movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}

if ((muxC2> C2old+15) || (muxC2<C2old-15)) {
    timethngy = millis();
    ismoving = true;
    
    sprintf(bufferthing, "%4d", int(100*(float)muxC2/1023 - 50));
    drawTextBuffer(bufferthing, 0, 0);
    Serial.println(bufferthing);
     C2old = muxC2;
     movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
if ((muxC3> C3old+15) || (muxC3<C3old-15)) {
    timethngy = millis();
    ismoving = true;

    
    sprintf(bufferthing, "%4d", int(100*(float)muxC3/1023 - 50));
    drawTextBuffer(bufferthing, 0, 0);
    Serial.println(bufferthing);
     C3old = muxC3;
     movebuff = 1;
}
else if ((movebuff ==1) && (millis() - timethngy >500)) {
    ismoving = false;

}
else {
	movebuff = 1;
}
}
