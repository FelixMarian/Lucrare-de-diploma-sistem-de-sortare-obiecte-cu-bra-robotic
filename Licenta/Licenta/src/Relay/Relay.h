#ifndef RELAY_H
#define RELAY_H

/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include <Arduino.h>

/*********************************************************************
*                      DEFINES
**********************************************************************/
#define CONVEYOR_IN_PIN   18
#define CONVEYOR_OUT_PIN  19

/*********************************************************************
*                      FUNCTIONS
**********************************************************************/
void InitConveyorRelays();
void ConveyorIN_ON();
void ConveyorIN_OFF();
void ConveyorOUT_ON();
void ConveyorOUT_OFF();
void TestConveyorRelays();

#endif // RELAY_H