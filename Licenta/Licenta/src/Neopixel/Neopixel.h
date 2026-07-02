#ifndef NEOPIXEL_H
#define NEOPIXEL_H

/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include <Adafruit_NeoPixel.h>

/*********************************************************************
*                      DEFINES
**********************************************************************/
#define LED_PIN   13
#define NUM_LEDS  10

/*********************************************************************
*                      VARIABLES
**********************************************************************/
extern Adafruit_NeoPixel strip;

/*********************************************************************
*                      FUNCTIONS
**********************************************************************/
void setAll(uint8_t r, uint8_t g, uint8_t b);
void setColorForModule(uint8_t moduleIndex, uint8_t r, uint8_t g, uint8_t b);
void setModuleState(uint8_t moduleIndex, uint8_t state);
void setInitialState();
#endif // NEOPIXEL_H