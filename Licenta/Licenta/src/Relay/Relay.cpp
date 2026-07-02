/*********************************************************************
*                          INCLUDES
**********************************************************************/
#include "Relay.h"


/*********************************************************************
*    FUNCTION NAME: InitConveyorRelays
*
*    DESCRIPTION: Initializes the conveyor relays.
**********************************************************************/
void InitConveyorRelays()
{
  pinMode(CONVEYOR_IN_PIN, OUTPUT);
  pinMode(CONVEYOR_OUT_PIN, OUTPUT);

  digitalWrite(CONVEYOR_IN_PIN, HIGH);
  digitalWrite(CONVEYOR_OUT_PIN, HIGH);
}


/*********************************************************************
*    FUNCTION NAME: ConveyorIN_ON
*
*    DESCRIPTION: Turns on the conveyor input relay.
**********************************************************************/
void ConveyorIN_ON()
{
  digitalWrite(CONVEYOR_IN_PIN, LOW);   
}


/*********************************************************************
*    FUNCTION NAME: ConveyorIN_OFF
*
*    DESCRIPTION: Turns off the conveyor input relay.
**********************************************************************/
void ConveyorIN_OFF()
{
  digitalWrite(CONVEYOR_IN_PIN, HIGH);  
}


/*********************************************************************
*    FUNCTION NAME: ConveyorOUT_ON
*
*    DESCRIPTION: Turns on the conveyor output relay.
**********************************************************************/
void ConveyorOUT_ON()
{
  digitalWrite(CONVEYOR_OUT_PIN, LOW);   
}

/*********************************************************************
*    FUNCTION NAME: ConveyorOUT_OFF
*
*    DESCRIPTION: Turns off the conveyor output relay.
**********************************************************************/
void ConveyorOUT_OFF()
{
  digitalWrite(CONVEYOR_OUT_PIN, HIGH);
}


/*********************************************************************
*    FUNCTION NAME: TestConveyorRelays
*
*    DESCRIPTION: Tests the conveyor relays. Function called in configState
                  mode STATE_TEST_MECHANISMS.
**********************************************************************/
void TestConveyorRelays()
{
  delay(1000);
  ConveyorIN_ON();
  delay(1000);
  ConveyorIN_OFF();
  delay(1000);
  ConveyorOUT_ON();
  delay(1000);
  ConveyorOUT_OFF();
  delay(1000);
}