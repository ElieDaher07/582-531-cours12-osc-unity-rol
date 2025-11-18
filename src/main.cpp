#include <Arduino.h>
#include <FastLED.h>
#include <MicroOscSlip.h>
#include <M5_PbHub.h>
#include <M5_Encoder.h>
#include <VL53L0X.h>

MicroOscSlip<128> monOsc(&Serial);
VL53L0X myTOF;
M5_Encoder myEncoder;
CRGB pixelAtom;
M5_PbHub myPbHub;

// #define KEY_CHANNEL 1
// #define ANGLE_CHANNEL 2
// #define LIGHT_CHANNEL 3

#define BROCHE_BOUTON_ATOM_LUMIERE 27

// #define BROCHE_BOUTON_KEY 32
// #define BROCHE_BOUTON_KEY_LUMIERE 26

unsigned long monChronoDepart;


void setup() {
    Wire.begin();
    myEncoder.begin();
    Serial.begin(115200);
    FastLED.addLeds<WS2812, BROCHE_BOUTON_ATOM_LUMIERE, GRB>(&pixelAtom, 1);
    myPbHub.begin();
    // myTOF.init();
    // myPbHub.setPixelCount(KEY_CHANNEL, 1);

    pixelAtom = CRGB(255,0,0);
    FastLED.show();
    delay(1000);
    pixelAtom = CRGB(255,255,0);
    FastLED.show();
    delay(1000);
    pixelAtom = CRGB(0,255,0);
    FastLED.show();
    delay(1000);
    pixelAtom = CRGB(0,0,0);
    FastLED.show();
    delay(1000);
  
}

void loop() {
    
  
   // int tof = myTOF.readRangeSingleMillimeters();
   // int light = myPbHub.analogRead(LIGHT_CHANNEL);
   // int key = myPbHub.digitalRead(KEY_CHANNEL);
   // int angle = myPbHub.analogRead(ANGLE_CHANNEL);
  
   // int valeurEncodeur = myEncoder.getEncoderRotation();
    
    if (millis() - monChronoDepart >= 20) {

    myEncoder.update();
    monChronoDepart = millis();

    int changementEncodeur = myEncoder.getEncoderChange();
    int etatBouton = myEncoder.getButtonState();

    
      if (changementEncodeur < 0) {
        myEncoder.setLEDColorLeft(0, 0, 255);
        myEncoder.setLEDColorRight(0, 0, 0);
      } else if (changementEncodeur > 0) {
        myEncoder.setLEDColorRight(255, 0,0);
        myEncoder.setLEDColorLeft(0, 0, 0);
      } else {
        myEncoder.setLEDColorLeft(0, 0, 0);
        myEncoder.setLEDColorRight(0, 0, 0);
      }
      
      // monOsc.sendInt("/tof", tof);
      // monOsc.sendInt("/light", light);
      // monOsc.sendInt("/angle", angle;
      // monOsc.sendInt("/key", key);
    
      // monOsc.sendInt("/valeurEncodeur", valeurEncodeur);
      monOsc.sendInt("/boutonEncodeur", etatBouton);
      monOsc.sendInt("/changeEncodeur", changementEncodeur);   
    }
   
}
