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

#define KEY_CHANNEL 1

#define BROCHE_BOUTON_ATOM_LUMIERE 27

#define BROCHE_BOUTON_KEY 32
#define BROCHE_BOUTON_KEY_LUMIERE 26

unsigned long monChronoDepart;


void setup() {
    Wire.begin();
    myEncoder.begin();
    Serial.begin(115200);
    FastLED.addLeds<WS2812, BROCHE_BOUTON_ATOM_LUMIERE, GRB>(&pixelAtom, 1);
    myPbHub.begin();
    myPbHub.setPixelCount(KEY_CHANNEL, 1);
    myTOF.init();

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
  
}

void loop() {
    myEncoder.update();

  
    // Lecture du changement depuis la dernière lecture
    int changementEncodeur = myEncoder.getEncoderChange();

     // Lecture du bouton encoder
     int etatBouton = myEncoder.getButtonState();



     myEncoder.setLEDColorLeft( 255, 0, 0 );

     myEncoder.setLEDColorRight( 0, 255, 0 );

}
