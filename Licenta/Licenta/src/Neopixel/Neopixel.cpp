/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include "Neopixel.h"

/*********************************************************************
*                      VARIABLES
**********************************************************************/
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

/*********************************************************************
*    FUNCTION NAME: setAll
*
*    DESCRIPTION: Sets all LEDs to the same color. Used for testing purposes.
**********************************************************************/
void setAll(uint8_t r, uint8_t g, uint8_t b)
{
  for (int i = 0; i < NUM_LEDS; i++)
  {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

/*********************************************************************
*    FUNCTION NAME: setColorForModule
*
*    DESCRIPTION: Sets the color for a specific module's LED.
**********************************************************************/
void setColorForModule(uint8_t moduleIndex, uint8_t r, uint8_t g, uint8_t b)
{
  strip.setPixelColor(moduleIndex, strip.Color(r, g, b));
  strip.show();
}

/*********************************************************************
*    FUNCTION NAME: setModuleState
*
*    DESCRIPTION: Sets the state for a specific module's LED. Red, Yellow 
*                 or Green depending on the state of the module.
**********************************************************************/
void setModuleState(uint8_t moduleIndex, uint8_t state)
{
  switch(state)
  {
    case 1: //Red
      setColorForModule(moduleIndex, 255, 0, 0);
      break;

    case 2: //Yellow
      setColorForModule(moduleIndex, 255, 255, 0);
      break;

    case 3: //Green
      setColorForModule(moduleIndex, 0, 255, 0);
      break;

    default: //Off or invalid state
      setColorForModule(moduleIndex, 0, 0, 0);
      break;
  }
}

/*********************************************************************
*    FUNCTION NAME: setInitialState
*
*    DESCRIPTION: Sets the initial state for all modules' LEDs. All LEDs are set to red.
**********************************************************************/
void setInitialState()
{
  setColorForModule(0, 255, 0, 0); 
  setColorForModule(1, 255, 0, 0); 
  setColorForModule(2, 255, 0, 0); 
  setColorForModule(3, 255, 0, 0); 
  setColorForModule(4, 255, 0, 0); 
  setColorForModule(5, 255, 0, 0); 
  setColorForModule(6, 255, 0, 0); 
  setColorForModule(7, 255, 0, 0); 
}