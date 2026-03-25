#include "Arduino.h"
#include <LedControl.h>

int buttonPin = 2;
int DIN = 11;
int CS =  7;
int CLK = 3;

int numb=1;
int pres=0;

int SPEED_1 = 40; 
int SPEED_2 = 100; // Adjusted for better readability
int SPEED_3 = 500;

LedControl lc=LedControl(DIN,CLK,CS,0);

// Character Definitions
byte H[8]= {0x66,0x66,0x66,0x7E,0x7E,0x66,0x66,0x66};
byte I[8]= {0x3C,0x18,0x18,0x18,0x18,0x18,0x18,0x3C};
byte M[8]= {0xC3,0xE7,0xFF,0xDB,0xC3,0xC3,0xC3,0xC3};
byte U[8]= {0xC3,0xC3,0xC3,0xC3,0xC3,0xC3,0x7E,0x3C};
byte T[8]= {0xFF,0xFF,0x18,0x18,0x18,0x18,0x18,0x18};
byte Blank[8]= {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};

void setup() {
 lc.shutdown(0,false);       
 lc.setIntensity(0,12);
 lc.clearDisplay(0);  
 pinMode(buttonPin, INPUT_PULLUP);
}

void loop() { 
  ButtonScan();

  switch (numb) {
    case 1:
      printByte(Blank);
      lc.setIntensity(0,0);
      break;

    case 2:
      // Show "HI"
      displayChar(H);
      displayChar(I);
      delay(SPEED_3);
      
      // Show "MUTHU"
      displayChar(M);
      displayChar(U);
      displayChar(T);
      displayChar(H);
      displayChar(U);
      
      numb = 1; // Reset after one cycle
      break;    
  }
}

// Helper to show a character with a fade-in/out effect
void displayChar(byte character[]) {
  // Fade In
  for (int i=0; i<=12; i++) {
    printByte(character);
    lc.setIntensity(0,i);
    delay(10);
  }
  delay(SPEED_3);
  
  // Fade Out
  for (int i=12; i>=0; i--) {
    printByte(character);
    lc.setIntensity(0,i);
    delay(10);
  }
  printByte(Blank);
}

void printByte(byte character []) {
  for(int i=0; i<8; i++) {
    lc.setRow(0,i,character[i]);
  }
}

void ButtonScan() {
  if(digitalRead(buttonPin)==LOW) {
    if(pres==0) {
      numb++;
      pres=1;
      delay(50); // Debounce
    }
  } else {
    pres=0;
  }  
  if(numb > 2) numb = 1;
}
