/*********************************************************************
*                          INCLUDES
**********************************************************************/
#include "PCF.h"
#include <PCF8575.h>

/*********************************************************************
*                          VARIABLES
**********************************************************************/
PCF8575 pcf(PCF_ADRESS);


/*********************************************************************
*    FUNCTION NAME: PcfInit
*
*    DESCRIPTION: Initializes the PCF8574 I/O expander and 
                  checks if it is connected properly.
**********************************************************************/
void PcfInit()
{
  if (!pcf.begin())
  {
    Serial.println("PCF8574 not found!");
  }
  else
  {
    Serial.println("PCF8574 initialized successfully.");
  }
}

/*********************************************************************
*    FUNCTION NAME: PcfSetInput
*
*    DESCRIPTION: Sets the specified pin as an input.
**********************************************************************/
void PcfSetInput(uint16_t pin)
{
  pcf.write(pin, HIGH);   
}

/*********************************************************************
*    FUNCTION NAME: PcfWritePin
*
*    DESCRIPTION: Writes a value to the specified pin.
**********************************************************************/
void PcfWritePin(uint16_t pin, bool state)
{
  pcf.write(pin, state ? HIGH : LOW);  
}

/*********************************************************************
*    FUNCTION NAME: PcfReadPin
*
*    DESCRIPTION: Reads the value from the specified pin.
**********************************************************************/
bool PcfReadPin(uint16_t pin)
{
  return pcf.read(pin);
}
