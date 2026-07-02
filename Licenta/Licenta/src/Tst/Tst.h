#ifndef TST_H
#define TST_H

/*********************************************************************
*                          INCLUDES
**********************************************************************/
#include "PCA/PCA.h"
#include "PCF/PCF.h"
#include "TCS3200/TCS.h"
#include "Relay/Relay.h"
#include <NeoPixel/Neopixel.h>
#include "WiFiModule/WiFiModule.h"
#include <Preferences.h>
/*********************************************************************
*                             FUNCTIONS   
**********************************************************************/

void scanI2C();
void TestMode();
void test_neopixel();

#endif // TST_H