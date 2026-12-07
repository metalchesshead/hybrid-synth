#include "header.h"

// float freq1;
//int note1;
byte v = 1, w = 1;

void myNoteOn(byte channel, byte note, byte velocity) {
  

int voiceToUse = 0;

// 1. Find the first inactive voice
//if (note1 == 0) voiceToUse = 1;
//else if (note2 == 0) voiceToUse = 2;
//else if (note3 == 0) voiceToUse = 3;
//else if (note4 == 0) voiceToUse = 4;
//else {
  // 2. All 4 voices are held: steal the next voice in round-robin order
//  v = (v % 4) + 1;
  //voiceToUse = v;
//} 
  //freq = 440.00*(pow(2,((note-69.00)/12.00)));
  

  v = v+1;
   if (v>4){
   
v = 1;
  }
  switch (v) {
    case 1:
    velocity1 = velocity;
    note1 = note; //'- 1;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq1 = 440.00*(pow(2,(((note-24+60.00)-69.00)/12.00)));
    tempamp = 0.9;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
    drive=(21*velocity1);
    alpha=alpha1; 
    decay = false;

    driveF=(2701);
    alphaF=alpha1F; 
    decayF = false;
    break;

    case 2:
    velocity2 = velocity;
    note2 = note; //'- 1;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq2 = 440.00*(pow(2,(((note-24+60.00)-69.00)/12.00)));
    //tempamp = 0.9;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
drive2=(21*velocity2);
    alphaB=alpha1; 
    decay2 = false;
 /*   driveF=(2701);
    alphaF=alpha1F; 
    decayF = false; */
    break;
    case 3:
    velocity3 = velocity;
    note3 = note; //'- 1;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq3 = 440.00*(pow(2,(((note-24+60.00)-69.00)/12.00)));
    //tempamp = 0.9;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
drive3=(21*velocity3);
    alphaC=alpha1; 
    decay3 = false;
 /*   driveF=(2701);
    alphaF=alpha1F; 
    decayF = false; */
    break;
    case 4:
    velocity4 = velocity;
    note4 = note; //'- 1;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq4 = 440.00*(pow(2,(((note-24+60.00)-69.00)/12.00)));
    //tempamp = 0.9;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
drive4=(21*velocity4);
    alphaD=alpha1; 
decay4 = false;
 /*   driveF=(2701);
    alphaF=alpha1F; 
    decayF = false; */
    break;
  }
}
  
void myNoteOff(byte channel, byte note, byte velocity) {
    //digitalWrite(2, LOW);
/*if (note1 == note) {
  note1 = 0; // Mark voice as free (use 255 if MIDI note 0 is needed)
  drive = 0;
  alpha = alpha3;
  tempamp = 0;
  driveF = 0;
  alphaF = alpha3F;
} else if (note2 == note) {
  note2 = 0;
  drive2 = 0;
  alphaB = alpha3;
} else if (note3 == note) {
  note3 = 0;
  drive3 = 0;
  alphaC = alpha3;
} else if (note4 == note) {
  note4 = 0;
  drive4 = 0;
  alphaD = alpha3;
}*/
	w = w +1;
  if (w>4) {
    w=1;
  }
  switch (w) {
   
    case 1:
    //freq1 = 0;
        drive=0;                              // drive towards zero
    alpha=alpha3;                         // set 'time constant' alpha3 for release phase
   
    tempamp = 0;

        driveF=0;                              // drive towards zero
    alphaF=alpha3F;      
    
    break;

    case 2:
    //freq1 = 0;
        drive2=0;                              // drive towards zero
    alphaB=alpha3;                         // set 'time constant' alpha3 for release phase
   
 /*   tempamp = 0;

        driveF=0;                              // drive towards zero
    alphaF=alpha3F;   */   
    
    break;

    case 3:
    //freq1 = 0;
        drive3=0;                              // drive towards zero
    alphaC=alpha3;                         // set 'time constant' alpha3 for release phase
   
 /*   tempamp = 0;

        driveF=0;                              // drive towards zero
    alphaF=alpha3F;   */   
    
    break;

    case 4:
    //freq1 = 0;
        drive4=0;                              // drive towards zero
    alphaD=alpha3;                         // set 'time constant' alpha3 for release phase
   
 /*   tempamp = 0;

        driveF=0;                              // drive towards zero
    alphaF=alpha3F;   */   
    
    break;
  }
   
}
