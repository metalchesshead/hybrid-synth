#include "header.h"

// float freq1;
//int note1;
byte v = 1, w = 1;

void myNoteOn(byte channel, byte note, byte velocity) {
  
  Serial.println(note);
  Serial.println("hi");
 
  //freq = 440.00*(pow(2,((note-69.00)/12.00)));
  

  v = v+1;
   if (v>4){
   
v = 1;
  }

  switch (v) {
    case 1:
    velocity1 = velocity;
    note1 = note; //'- 1;
	digienv = true;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq1 = 440.00*(pow(2,(((note1-24+60.00)-69.00)/12.00)));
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
	digienv2 = true;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq2 = 440.00*(pow(2,(((note2-24+60.00)-69.00)/12.00)));
    //tempamp = 0.3;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
drive2=(21*velocity2);
    alphaB=alpha1; 
    decay2 = false;
    driveF2=(2701);
    alphaFB=alpha1F; 
    decayF2 = false; 
    break;
    case 3:
    velocity3 = velocity;
    note3 = note; //'- 1;
	digienv3 = true;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq3 = 440.00*(pow(2,(((note3-24+60.00)-69.00)/12.00)));
       


    //drive=2701;
drive3=(21*velocity3);
    alphaC=alpha1; 
    decay3 = false;
    driveF3=(2701);
    alphaFC=alpha1F; 
    decayF3 = false; 
    break;
    case 4:
    velocity4 = velocity;
    note4 = note; //'- 1;
	digienv4 = true;
    //freq1 = 440.00*(pow(2,(((note-12+60.00)-69.00)/12.00)));
    freq4 = 440.00*(pow(2,(((note4-24+60.00)-69.00)/12.00)));
    //tempamp = 0.9;
    //Serial.println(round(freq1));
    //Serial.println(velocity);
    


    //drive=2701;
drive4=(21*velocity4);
    alphaD=alpha1; 
decay4 = false;
    driveF4=(2701);
    alphaFD=alpha1F; 
    decayF4 = false; 
    break;
  }
  
}
  
void myNoteOff(byte channel, byte note, byte velocity) {
    //digitalWrite(2, LOW);
  w = w +1;
  if (w>4) {
    w=1;
  }
  switch (w) {
   
    case 1:
    //freq1 = 0;
    digienv = false;
        drive=0;                              // drive towards zero
    alpha=alpha3;                         // set 'time constant' alpha3 for release phase
   
    tempamp = 0;

        driveF=0;                              // drive towards zero
    alphaF=alpha3F;      
    
    break;

    case 2:
    //freq1 = 0;
    digienv2 = false;
        drive2=0;                              // drive towards zero
    alphaB=alpha3;                         // set 'time constant' alpha3 for release phase
   

        driveF2=0;                              // drive towards zero
    alphaFB=alpha2F;  
    
    break;

    case 3:
    //freq1 = 0;
    digienv3 = false;
        drive3=0;                              // drive towards zero
    alphaC=alpha3;                         // set 'time constant' alpha3 for release phase
   

        driveF3=0;                              // drive towards zero
    alphaFC=alpha3F; 
    
    break;

    case 4:
    //freq1 = 0;
        drive4=0;  
	digienv4 = false;
	// drive towards zero
    alphaD=alpha3;                         // set 'time constant' alpha3 for release phase
   

        driveF4=0;                              // drive towards zero
    alphaFD=alpha3F;    
    
    break;
  }
  if (w>v) {
	  w=0;
	  v=0;
  }
   
}
