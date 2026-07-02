#include "TCS.h"


/*********************************************************************
*                          VARIABLES
**********************************************************************/
//Used to save in NV memory the calibration values for the sensors
Preferences preferences;

//Calibration Values for configuration sensor (CONF) and conversion sensor (CONV)
int redMin_CONF   = 0;
int greenMin_CONF = 0;
int blueMin_CONF  = 0;
int redMax_CONF   = 1000;
int greenMax_CONF = 1000;
int blueMax_CONF  = 1000;

int redMin_CONV   = 0;
int greenMin_CONV = 0;
int blueMin_CONV  = 0;
int redMax_CONV   = 1000;
int greenMax_CONV = 1000;
int blueMax_CONV  = 1000;

//0 - Color1, 1 - Color2, 2 - Color3
RGBColor Colors_CONF[3];
/*********************************************************************
*    Function Name: TCS3200_MapChannel
*
*    Description: Maps a raw sensor value into 0-255 range.
**********************************************************************/
int TCS3200_MapChannel(int rawValue, int minValue, int maxValue)
{
  if (maxValue <= minValue)
  {
    return 0;
  }

  int mapped = map(rawValue, minValue, maxValue, 255, 0);
  mapped = constrain(mapped, 0, 255);

  return mapped;
}


/*********************************************************************
*    Function Name: SaveCalibration_CONF
*
*    Description: Saves the calibration values for the CONF sensor into non-volatile storage (NVS).
**********************************************************************/
void SaveCalibration_CONF()
{
  preferences.begin("tcs_conf", false);

  preferences.putInt("rMin", redMin_CONF);
  preferences.putInt("gMin", greenMin_CONF);
  preferences.putInt("bMin", blueMin_CONF);

  preferences.putInt("rMax", redMax_CONF);
  preferences.putInt("gMax", greenMax_CONF);
  preferences.putInt("bMax", blueMax_CONF);

  preferences.end();

  Serial.println("Calibrarea CONF a fost salvata in NVS.");
}

/*********************************************************************
*    Function Name: LoadCalibration_CONF
*
*    Description: Loads the calibration values for the CONF sensor from non-volatile storage (NVS)
**********************************************************************/
void LoadCalibration_CONF()
{
  preferences.begin("tcs_conf", true);

  redMin_CONF   = preferences.getInt("rMin", 0);
  greenMin_CONF = preferences.getInt("gMin", 0);
  blueMin_CONF  = preferences.getInt("bMin", 0);

  redMax_CONF   = preferences.getInt("rMax", 1000);
  greenMax_CONF = preferences.getInt("gMax", 1000);
  blueMax_CONF  = preferences.getInt("bMax", 1000);

  preferences.end();

  Serial.println("Calibrarea CONF a fost incarcata din NVS.");
}

/*********************************************************************
*    Function Name: ClearCalibration_CONF
*
*    Description: Clears the calibration values for the CONF sensor from non-volatile storage (NVS) and resets them to default values.
**********************************************************************/
void ClearCalibration_CONF()
{
  preferences.begin("tcs_conf", false);
  preferences.clear();
  preferences.end();

  redMin_CONF   = 0;
  greenMin_CONF = 0;
  blueMin_CONF  = 0;

  redMax_CONF   = 1000;
  greenMax_CONF = 1000;
  blueMax_CONF  = 1000;

  Serial.println("Calibrarea CONF a fost stearsa.");
}


/*********************************************************************
*    Function Name: SaveCalibration_CONV
*
*    Description: Saves the calibration values for the CONV sensor into non-volatile storage (NVS).
**********************************************************************/
void SaveCalibration_CONV()
{
  preferences.begin("tcs_conv", false);

  preferences.putInt("rMin", redMin_CONV);
  preferences.putInt("gMin", greenMin_CONV);
  preferences.putInt("bMin", blueMin_CONV);

  preferences.putInt("rMax", redMax_CONV);
  preferences.putInt("gMax", greenMax_CONV);
  preferences.putInt("bMax", blueMax_CONV);

  preferences.end();

  Serial.println("Calibrarea CONV a fost salvata in NVS.");
}

/*********************************************************************
*    Function Name: LoadCalibration_CONV
*
*    Description: Loads the calibration values for the CONV sensor from non-volatile storage (NVS)
**********************************************************************/
void LoadCalibration_CONV()
{
  preferences.begin("tcs_conv", true);

  redMin_CONV   = preferences.getInt("rMin", 0);
  greenMin_CONV = preferences.getInt("gMin", 0);
  blueMin_CONV  = preferences.getInt("bMin", 0);

  redMax_CONV   = preferences.getInt("rMax", 1000);
  greenMax_CONV = preferences.getInt("gMax", 1000);
  blueMax_CONV  = preferences.getInt("bMax", 1000);

  preferences.end();

  Serial.println("Calibrarea CONV a fost incarcata din NVS.");
}

/*********************************************************************
*    Function Name: ClearCalibration_CONV
*
*    Description: Clears the calibration values for the CONV sensor from non-volatile storage (NVS) and resets them to default values.
**********************************************************************/
void ClearCalibration_CONV()
{
  preferences.begin("tcs_conv", false);
  preferences.clear();
  preferences.end();

  redMin_CONV   = 0;
  greenMin_CONV = 0;
  blueMin_CONV  = 0;

  redMax_CONV   = 1000;
  greenMax_CONV = 1000;
  blueMax_CONV  = 1000;

  Serial.println("Calibrarea CONV a fost stearsa.");
}

/*********************************************************************
*    Function Name: TCS3200_CONF_Init
*
*    Description: Initializes the CONF sensor by setting up the necessary pins and default states.
**********************************************************************/
void TCS3200_CONF_Init()
{
  pinMode(TCS_S2_CONF, OUTPUT);
  pinMode(TCS_S3_CONF, OUTPUT);
  pinMode(TCS_OUT_CONF, INPUT);

  digitalWrite(TCS_S2_CONF, LOW);
  digitalWrite(TCS_S3_CONF, LOW);

  Serial.println("TCS3200 CONF initializat.");
}

/*********************************************************************
*    Function Name: TCS3200_CONF_SelectRed
*
*    Description: Selects the red filter for the CONF sensor.
**********************************************************************/
void TCS3200_CONF_SelectRed()
{
  digitalWrite(TCS_S2_CONF, LOW);
  digitalWrite(TCS_S3_CONF, LOW);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_SelectBlue
*
*    Description: Selects the blue filter for the CONF sensor.
**********************************************************************/
void TCS3200_CONF_SelectBlue()
{
  digitalWrite(TCS_S2_CONF, LOW);
  digitalWrite(TCS_S3_CONF, HIGH);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_SelectGreen
*
*    Description: Selects the green filter for the CONF sensor.
**********************************************************************/
void TCS3200_CONF_SelectGreen()
{
  digitalWrite(TCS_S2_CONF, HIGH);
  digitalWrite(TCS_S3_CONF, HIGH);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_SelectClear
*
*    Description: Selects the clear filter for the CONF sensor.
**********************************************************************/
void TCS3200_CONF_SelectClear()
{
  digitalWrite(TCS_S2_CONF, HIGH);
  digitalWrite(TCS_S3_CONF, LOW);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadPulseAverage
*
*    Description: Reads the average pulse width for the CONF sensor.
**********************************************************************/
unsigned long TCS3200_CONF_ReadPulseAverage(uint8_t samples = 10)
{
  unsigned long sum = 0;

  for (uint8_t i = 0; i < samples; i++)
  {
    unsigned long val = pulseIn(TCS_OUT_CONF, LOW, 100000);

    if (val == 0)
    {
      val = 100000;
    }

    sum += val;
    delay(5);
  }

  return sum / samples;
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadRedRaw
*
*    Description: Reads the raw red value for the CONF sensor.
**********************************************************************/
int TCS3200_CONF_ReadRedRaw()
{
  TCS3200_CONF_SelectRed();
  delay(50);
  return (int)TCS3200_CONF_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadGreenRaw
*
*    Description: Reads the raw green value for the CONF sensor.
**********************************************************************/
int TCS3200_CONF_ReadGreenRaw()
{
  TCS3200_CONF_SelectGreen();
  delay(50);
  return (int)TCS3200_CONF_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadBlueRaw
*
*    Description: Reads the raw blue value for the CONF sensor.
**********************************************************************/
int TCS3200_CONF_ReadBlueRaw()
{
  TCS3200_CONF_SelectBlue();
  delay(50);
  return (int)TCS3200_CONF_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadRaw
*
*    Description: Reads the raw RGB values for the CONF sensor.
**********************************************************************/
void TCS3200_CONF_ReadRaw(int &rRaw, int &gRaw, int &bRaw)
{
  rRaw = TCS3200_CONF_ReadRedRaw();
  gRaw = TCS3200_CONF_ReadGreenRaw();
  bRaw = TCS3200_CONF_ReadBlueRaw();
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadAverageRaw
*
*    Description: Reads average raw RGB values for CONF sensor.
**********************************************************************/
void TCS3200_CONF_ReadAverageRaw(int &rAvg, int &gAvg, int &bAvg, uint8_t samples = 10)
{
  unsigned long rSum = 0;
  unsigned long gSum = 0;
  unsigned long bSum = 0;

  for (uint8_t i = 0; i < samples; i++)
  {
    rSum += TCS3200_CONF_ReadRedRaw();
    gSum += TCS3200_CONF_ReadGreenRaw();
    bSum += TCS3200_CONF_ReadBlueRaw();
    delay(20);
  }

  rAvg = rSum / samples;
  gAvg = gSum / samples;
  bAvg = bSum / samples;
}

/*********************************************************************
*    Function Name: TCS3200_CONF_CalibrateWhite
*
*    Description: Calibrates the CONF sensor using a white surface and saves the calibration values to NVS.
**********************************************************************/
void TCS3200_CONF_CalibrateWhite()
{
  Serial.println();
  Serial.println("=== CALIBRARE ALB CONF ===");
  Serial.println("Pune o suprafata ALBA in fata senzorului CONF...");
  delay(4000);

  TCS3200_CONF_ReadAverageRaw(redMin_CONF, greenMin_CONF, blueMin_CONF, 10);

  SaveCalibration_CONF();

  Serial.print("WHITE CONF -> Rmin: ");
  Serial.print(redMin_CONF);
  Serial.print(" Gmin: ");
  Serial.print(greenMin_CONF);
  Serial.print(" Bmin: ");
  Serial.println(blueMin_CONF);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_CalibrateBlack
*
*    Description: Calibrates the CONF sensor using a black surface and saves the calibration values to NVS.
**********************************************************************/
void TCS3200_CONF_CalibrateBlack()
{
  Serial.println();
  Serial.println("=== CALIBRARE NEGRU CONF ===");
  Serial.println("Pune o suprafata NEAGRA in fata senzorului CONF...");
  delay(4000);

  TCS3200_CONF_ReadAverageRaw(redMax_CONF, greenMax_CONF, blueMax_CONF, 10);

  SaveCalibration_CONF();

  Serial.print("BLACK CONF -> Rmax: ");
  Serial.print(redMax_CONF);
  Serial.print(" Gmax: ");
  Serial.print(greenMax_CONF);
  Serial.print(" Bmax: ");
  Serial.println(blueMax_CONF);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_PrintCalibration
*
*    Description: Prints the current calibration values for the CONF sensor to the serial monitor.
**********************************************************************/
void TCS3200_CONF_PrintCalibration()
{
  Serial.println();
  Serial.println("=== VALORI CALIBRARE CONF ===");

  Serial.print("R min/max: ");
  Serial.print(redMin_CONF);
  Serial.print(" / ");
  Serial.println(redMax_CONF);

  Serial.print("G min/max: ");
  Serial.print(greenMin_CONF);
  Serial.print(" / ");
  Serial.println(greenMax_CONF);

  Serial.print("B min/max: ");
  Serial.print(blueMin_CONF);
  Serial.print(" / ");
  Serial.println(blueMax_CONF);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_ReadRGB
*
*    Description: Reads the RGB values for the CONF sensor, maps them to 0-255 range using the calibration values, and returns them as an RGBColor struct.
**********************************************************************/
RGBColor TCS3200_CONF_ReadRGB()
{
  RGBColor color;
  int rRaw, gRaw, bRaw;

  TCS3200_CONF_ReadAverageRaw(rRaw, gRaw, bRaw, 10);

  color.r = TCS3200_MapChannel(rRaw, redMin_CONF, redMax_CONF);
  color.g = TCS3200_MapChannel(gRaw, greenMin_CONF, greenMax_CONF);
  color.b = TCS3200_MapChannel(bRaw, blueMin_CONF, blueMax_CONF);

  return color;
}

/*********************************************************************
*    Function Name: TCS3200_CONF_PrintRaw
*
*    Description: Reads the average raw RGB values for the CONF sensor and prints them to the serial monitor.
**********************************************************************/
void TCS3200_CONF_PrintRaw()
{
  int rRaw, gRaw, bRaw;
  TCS3200_CONF_ReadAverageRaw(rRaw, gRaw, bRaw, 10);

  Serial.print("RAW CONF -> R-");
  Serial.print(rRaw);
  Serial.print(" G-");
  Serial.print(gRaw);
  Serial.print(" B-");
  Serial.println(bRaw);
}

/*********************************************************************
*    Function Name: TCS3200_CONF_PrintRGB
*
*    Description: Reads the RGB values for the CONF sensor and prints them to the serial monitor.
**********************************************************************/
void TCS3200_CONF_PrintRGB()
{
  RGBColor color = TCS3200_CONF_ReadRGB();

  Serial.print("RGB CONF -> R-");
  Serial.print(color.r);
  Serial.print(" G-");
  Serial.print(color.g);
  Serial.print(" B-");
  Serial.println(color.b);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_Init
*
*    Description: Initializes the CONV sensor by setting up the necessary pins and default states.
**********************************************************************/
void TCS3200_CONV_Init()
{
  pinMode(TCS_S2_CONV, OUTPUT);
  pinMode(TCS_S3_CONV, OUTPUT);
  pinMode(TCS_OUT_CONV, INPUT);

  digitalWrite(TCS_S2_CONV, LOW);
  digitalWrite(TCS_S3_CONV, LOW);

  Serial.println("TCS3200 CONV initializat.");
}

/*********************************************************************
*    Function Name: TCS3200_CONV_SelectRed
*
*    Description: Selects the red filter for the CONV sensor.
**********************************************************************/
void TCS3200_CONV_SelectRed()
{
  digitalWrite(TCS_S2_CONV, LOW);
  digitalWrite(TCS_S3_CONV, LOW);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_SelectBlue
*
*    Description: Selects the blue filter for the CONV sensor.
**********************************************************************/
void TCS3200_CONV_SelectBlue()
{
  digitalWrite(TCS_S2_CONV, LOW);
  digitalWrite(TCS_S3_CONV, HIGH);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_SelectGreen
*
*    Description: Selects the green filter for the CONV sensor.
**********************************************************************/
void TCS3200_CONV_SelectGreen()
{
  digitalWrite(TCS_S2_CONV, HIGH);
  digitalWrite(TCS_S3_CONV, HIGH);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_SelectClear
*
*    Description: Selects the clear filter for the CONV sensor.
**********************************************************************/
void TCS3200_CONV_SelectClear()
{
  digitalWrite(TCS_S2_CONV, HIGH);
  digitalWrite(TCS_S3_CONV, LOW);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadPulseAverage
*
*    Description: Reads the average pulse width for the CONV sensor.
**********************************************************************/
unsigned long TCS3200_CONV_ReadPulseAverage(uint8_t samples = 10)
{
  unsigned long sum = 0;

  for (uint8_t i = 0; i < samples; i++)
  {
    unsigned long val = pulseIn(TCS_OUT_CONV, LOW, 100000);

    if (val == 0)
    {
      val = 100000;
    }

    sum += val;
    delay(5);
  }

  return sum / samples;
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadRedRaw
*
*    Description: Reads the raw red value for the CONV sensor.
**********************************************************************/
int TCS3200_CONV_ReadRedRaw()
{
  TCS3200_CONV_SelectRed();
  delay(50);
  return (int)TCS3200_CONV_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadGreenRaw
*
*    Description: Reads the raw green value for the CONV sensor.
**********************************************************************/
int TCS3200_CONV_ReadGreenRaw()
{
  TCS3200_CONV_SelectGreen();
  delay(50);
  return (int)TCS3200_CONV_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadBlueRaw
*
*    Description: Reads the raw blue value for the CONV sensor.
**********************************************************************/
int TCS3200_CONV_ReadBlueRaw()
{
  TCS3200_CONV_SelectBlue();
  delay(50);
  return (int)TCS3200_CONV_ReadPulseAverage(10);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadRaw
*
*    Description: Reads the raw RGB values for the CONV sensor.
**********************************************************************/
void TCS3200_CONV_ReadRaw(int &rRaw, int &gRaw, int &bRaw)
{
  rRaw = TCS3200_CONV_ReadRedRaw();
  gRaw = TCS3200_CONV_ReadGreenRaw();
  bRaw = TCS3200_CONV_ReadBlueRaw();
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadAverageRaw
*
*    Description: Reads average raw RGB values for CONV sensor.
**********************************************************************/
void TCS3200_CONV_ReadAverageRaw(int &rAvg, int &gAvg, int &bAvg, uint8_t samples = 10)
{
  unsigned long rSum = 0;
  unsigned long gSum = 0;
  unsigned long bSum = 0;

  for (uint8_t i = 0; i < samples; i++)
  {
    rSum += TCS3200_CONV_ReadRedRaw();
    gSum += TCS3200_CONV_ReadGreenRaw();
    bSum += TCS3200_CONV_ReadBlueRaw();
    delay(20);
  }

  rAvg = rSum / samples;
  gAvg = gSum / samples;
  bAvg = bSum / samples;
}

/*********************************************************************
*    Function Name: TCS3200_CONV_CalibrateWhite
*
*    Description: Calibrates the CONV sensor using a white surface and saves the calibration values to NVS.
**********************************************************************/
void TCS3200_CONV_CalibrateWhite()
{
  Serial.println();
  Serial.println("=== CALIBRARE ALB CONV ===");
  Serial.println("Pune o suprafata ALBA in fata senzorului CONV...");
  delay(4000);

  TCS3200_CONV_ReadAverageRaw(redMin_CONV, greenMin_CONV, blueMin_CONV, 10);

  SaveCalibration_CONV();

  Serial.print("WHITE CONV -> Rmin: ");
  Serial.print(redMin_CONV);
  Serial.print(" Gmin: ");
  Serial.print(greenMin_CONV);
  Serial.print(" Bmin: ");
  Serial.println(blueMin_CONV);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_CalibrateBlack
*
*    Description: Calibrates the CONV sensor using a black surface and saves the calibration values to NVS.
**********************************************************************/
void TCS3200_CONV_CalibrateBlack()
{
  Serial.println();
  Serial.println("=== CALIBRARE NEGRU CONV ===");
  Serial.println("Pune o suprafata NEAGRA in fata senzorului CONV...");
  delay(4000);

  TCS3200_CONV_ReadAverageRaw(redMax_CONV, greenMax_CONV, blueMax_CONV, 10);

  SaveCalibration_CONV();

  Serial.print("BLACK CONV -> Rmax: ");
  Serial.print(redMax_CONV);
  Serial.print(" Gmax: ");
  Serial.print(greenMax_CONV);
  Serial.print(" Bmax: ");
  Serial.println(blueMax_CONV);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_PrintCalibration
*
*    Description: Prints the current calibration values for the CONV sensor to the serial monitor.
**********************************************************************/
void TCS3200_CONV_PrintCalibration()
{
  Serial.println();
  Serial.println("=== VALORI CALIBRARE CONV ===");

  Serial.print("R min/max: ");
  Serial.print(redMin_CONV);
  Serial.print(" / ");
  Serial.println(redMax_CONV);

  Serial.print("G min/max: ");
  Serial.print(greenMin_CONV);
  Serial.print(" / ");
  Serial.println(greenMax_CONV);

  Serial.print("B min/max: ");
  Serial.print(blueMin_CONV);
  Serial.print(" / ");
  Serial.println(blueMax_CONV);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_ReadRGB
*
*    Description: Reads the RGB values for the CONV sensor, maps them to 0-255 range using the calibration values, and returns them as an RGBColor struct.
**********************************************************************/
RGBColor TCS3200_CONV_ReadRGB()
{
  RGBColor color;
  int rRaw, gRaw, bRaw;

  TCS3200_CONV_ReadAverageRaw(rRaw, gRaw, bRaw, 10);

  color.r = TCS3200_MapChannel(rRaw, redMin_CONV, redMax_CONV);
  color.g = TCS3200_MapChannel(gRaw, greenMin_CONV, greenMax_CONV);
  color.b = TCS3200_MapChannel(bRaw, blueMin_CONV, blueMax_CONV);

  return color;
}

/*********************************************************************
*    Function Name: TCS3200_CONV_PrintRaw
*
*    Description: Prints the raw RGB values for the CONV sensor to the serial monitor.
**********************************************************************/
void TCS3200_CONV_PrintRaw()
{
  int rRaw, gRaw, bRaw;
  TCS3200_CONV_ReadAverageRaw(rRaw, gRaw, bRaw, 10);

  Serial.print("RAW CONV -> R-");
  Serial.print(rRaw);
  Serial.print(" G-");
  Serial.print(gRaw);
  Serial.print(" B-");
  Serial.println(bRaw);
}

/*********************************************************************
*    Function Name: TCS3200_CONV_PrintRGB
*
*    Description: Prints the mapped RGB values for the CONV sensor to the serial monitor.
**********************************************************************/
void TCS3200_CONV_PrintRGB()
{
  RGBColor color = TCS3200_CONV_ReadRGB();

  Serial.print("RGB CONV -> R-");
  Serial.print(color.r);
  Serial.print(" G-");
  Serial.print(color.g);
  Serial.print(" B-");
  Serial.println(color.b);
}


/*********************************************************************
*    Function Name: TCS3200_CONV_PrintRGB
*
*    Description: Prints the mapped RGB values for the CONV sensor to the serial monitor.
**********************************************************************/
void SaveColors_CONF(int colorIndex, RGBColor detectedColor)
{

  if (colorIndex == 0) {
    Colors_CONF[0] = detectedColor;
  } else if (colorIndex == 1) {
    Colors_CONF[1] = detectedColor;
  } else if (colorIndex == 2) {
    Colors_CONF[2] = detectedColor;
  }
}


/*********************************************************************
*    Function Name: PrintSavedColors
*
*    Description: Prints the saved color values for the CONF sensor to the serial monitor.
**********************************************************************/
void PrintSavedColors()
{
  for(int i=0; i<3; i++)
  {
     Serial.print("Color CONF ");
     Serial.print(i);
     Serial.print(": ");
     Serial.println(RGBColorToString(Colors_CONF[i]));
  }
}

/*********************************************************************
*    Function Name: RGBColorToString
*
*    Description: Converts the mapped RGB values for the CONF sensor to a string.
**********************************************************************/
String RGBColorToString(RGBColor color)
{
  char buffer[20];

  snprintf(
    buffer,
    sizeof(buffer),
    "(%d,%d,%d)",
    color.r,
    color.g,
    color.b
  );

  return String(buffer);
}

/*********************************************************************
*    FUNCTION NAME: compareColor
*
*    DESCRIPTION:
*    Compares a detected RGB color with the 3 configured colors
*    from Colors_CONF. If the similarity is within ±10% for all
*    RGB channels, the function returns:
*
*    1 -> matches Colors_CONF[0]
*    2 -> matches Colors_CONF[1]
*    3 -> matches Colors_CONF[2]
*    0 -> no match
**********************************************************************/
int compareColor(RGBColor convColor)
{
    int bestIndex = 0;
    float bestDistance = 999999;

    for(int i = 0; i < 3; i++)
    {
        float dR = convColor.r - Colors_CONF[i].r;
        float dG = convColor.g - Colors_CONF[i].g;
        float dB = convColor.b - Colors_CONF[i].b;

        float distance = sqrt(dR * dR + dG * dG + dB * dB);

        if(distance < bestDistance)
        {
            bestDistance = distance;
            bestIndex = i + 1;
        }
    }

    if(bestDistance <= 35)
    {
        return bestIndex;
    } 

    return 0;
}