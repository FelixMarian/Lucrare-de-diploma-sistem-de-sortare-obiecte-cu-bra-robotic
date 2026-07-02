#ifndef TCS_H
#define TCS_H
#include <Arduino.h>
#include <Preferences.h>
#include <math.h>
/*********************************************************************
*                          DEFINES
**********************************************************************/
// SENSOR CONF
#define TCS_S2_CONF   33
#define TCS_S3_CONF   25
#define TCS_OUT_CONF  32

// SENSOR CONV
#define TCS_S2_CONV   26
#define TCS_S3_CONV   27
#define TCS_OUT_CONV  35



struct RGBColor
{
  int r;
  int g;
  int b;
};

/*********************************************************************
 *                       FUNCTIONS
*********************************************************************/

void TCS3200_CONF_Init();
void TCS3200_CONV_Init();

void SaveCalibration_CONF();
void SaveCalibration_CONV();

void LoadCalibration_CONF();
void LoadCalibration_CONV();

void ClearCalibration_CONF();
void ClearCalibration_CONV();

void TCS3200_CONF_CalibrateWhite();
void TCS3200_CONV_CalibrateWhite();

void TCS3200_CONV_CalibrateBlack();
void TCS3200_CONF_CalibrateBlack();

void TCS3200_CONF_PrintRGB();
void TCS3200_CONV_PrintRGB();

void TCS3200_CONF_PrintCalibration();
void TCS3200_CONV_PrintCalibration();

RGBColor TCS3200_CONF_ReadRGB();
RGBColor TCS3200_CONV_ReadRGB();

void SaveColors_CONF(int colorIndex, RGBColor detectedColor);
void PrintSavedColors();
String RGBColorToString(RGBColor color);
int compareColor(RGBColor color);
#endif