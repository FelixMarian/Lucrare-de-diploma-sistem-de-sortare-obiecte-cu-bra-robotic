
/*********************************************************************
*                          INCLUDES
**********************************************************************/
#include "Tst.h"


/*********************************************************************
*    FUNCTION NAME: test_neopixel
*
*    DESCRIPTION: Tests the NeoPixel strip by setting all LEDs to red, green and
*                 blue with a delay of 1 second between each color.
**********************************************************************/
void test_neopixel()
{
  setAll(255, 0, 0); // Red
  delay(1000);
  setAll(0, 255, 0); // Green
  delay(1000);
  setAll(0, 0, 255); // Blue
  delay(1000);
  setAll(0, 0, 0); // Sting toate LED-urile
  delay(1000);
  setInitialState();
}

/*********************************************************************
*    FUNCTION NAME: scanI2C
*
*    DESCRIPTION: Scans the I2C bus for connected devices.
**********************************************************************/
void scanI2C()
{
  byte error, address;
  int count = 0;

  Serial.println("Scanning I2C...");

  for (address = 1; address < 127; address++)
  {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0)
    {
      Serial.print("Found device at: 0x");
      if (address < 16)
        Serial.print("0");
      Serial.println(address, HEX);

      count++;
    }
  }

  if (count == 0)
    Serial.println("No I2C devices found");
  else
    Serial.println("Scan done");
}

/**********************************************************************************
*    FUNCTION NAME: TestServoManual
*
*    DESCRIPTION: Tests servo movement manually. The function waits for a command
*                 in the format "servo,startAngle,endAngle" (e.g. "1,0,90") and 
*                 moves the specified servo from the start angle to the end angle.
***********************************************************************************/
void TestServoManual()
{
  Serial.println("Trimite comanda in format:");
  Serial.println("servo,startAngle,endAngle");
  Serial.println("Exemplu: 1,0,90");

  while (!Serial.available())
  {
  }

  String data = Serial.readStringUntil('\n');
  data.trim();

  int comma1 = data.indexOf(',');
  int comma2 = data.indexOf(',', comma1 + 1);

  if (comma1 == -1 || comma2 == -1)
  {
    Serial.println("Format gresit. Exemplu corect: 1,0,90");
    return;
  }

  int servoNumber = data.substring(0, comma1).toInt();
  int startAngle = data.substring(comma1 + 1, comma2).toInt();
  int endAngle = data.substring(comma2 + 1).toInt();

  switch (servoNumber)
  {
    case 1:
      moveServoSmooth(SERVO1, startAngle, endAngle);
      break;

    case 2:
      moveServoSmooth(SERVO2, startAngle, endAngle);
      break;

    case 3:
      moveServoSmooth(SERVO3, startAngle, endAngle);
      break;

    case 4:
      moveServoSmooth(SERVO4, startAngle, endAngle);
      break;

    default:
      Serial.println("Servo invalid. Alege 1, 2, 3 sau 4.");
      break;
  }
}

/**********************************************************************************
*    FUNCTION NAME: configWifi
*
*    DESCRIPTION: Configures the WiFi settings manually. The function waits for user input
*                 to update the WiFi credentials and IP configuration.
***********************************************************************************/
void configWifi()
{
  String input;
  while (Serial.available()) {
    Serial.read();
  }
  Serial.println("=== CONFIG WIFI ===");

  Serial.println("SSID nou:");
  while (Serial.available() == 0);
  ssid = Serial.readStringUntil('\n');
  ssid.trim();

  Serial.println("Parola noua:");
  while (Serial.available() == 0);
  password = Serial.readStringUntil('\n');
  password.trim();

  Serial.println("IP local nou, ex: 192.168.137.50:");
  while (Serial.available() == 0);
  input = Serial.readStringUntil('\n');
  input.trim();
  local_IP.fromString(input);

  Serial.println("Gateway nou, ex: 192.168.137.1:");
  while (Serial.available() == 0);
  input = Serial.readStringUntil('\n');
  input.trim();
  gateway.fromString(input);

  Serial.println("Subnet nou, ex: 255.255.255.0:");
  while (Serial.available() == 0);
  input = Serial.readStringUntil('\n');
  input.trim();
  subnet.fromString(input);

  saveWifiConfig();

  Serial.println("Configuratia WiFi a fost actualizata.");
  Serial.println("ESP32 se va restarta...");

  delay(1000);
  ESP.restart();
}


/*************************************************************************************
*    FUNCTION NAME: TestMode
*
*    DESCRIPTION: Provides a test mode for manually testing various functions
*                 of the system. The user can input commands via the serial monitor
*                 to execute different tests, such as running the full PCA sequence,
*                 calibrating the TCS3200 sensor, scanning for I2C devices, testing 
*                 servo movement, controlling relays, and testing the NeoPixel strip.
**************************************************************************************/
void TestMode()
{
  if (!Serial.available())
    return;

  Serial.println();
  Serial.println("===== TEST MODE =====");
  Serial.println("Introdu comanda:");
  Serial.println("0 - Secventa completa PCA");
  Serial.println("1 - PcaPark");
  Serial.println("2 - PcaPickup");
  Serial.println("3 - PcaNullDrop");
  Serial.println("4 - PcaFirstDrop");
  Serial.println("5 - PcaSecondDrop");
  Serial.println("6 - PcaThirdDrop");

  Serial.println("7 - Calibrare ALB CONF");
  Serial.println("8 - Calibrare NEGRU CONF");
  Serial.println("9 - Afisare calibrare CONF");
  Serial.println("a - Afisare RGB CONF");

  Serial.println("q - Calibrare ALB CONV");
  Serial.println("w - Calibrare NEGRU CONV");
  Serial.println("e - Afisare calibrare CONV");
  Serial.println("r - Afisare RGB CONV");

  Serial.println("i - Scan I2C");

  Serial.println("s - Move servo manual");
  Serial.println("b - Conveyor IN relay ON");
  Serial.println("n - Conveyor IN relay OFF");
  Serial.println("m - Conveyor OUT relay ON");
  Serial.println("v - Conveyor OUT relay OFF");
  Serial.println("c - START ambele conveyors");
  Serial.println("x - STOP ambele conveyors");
  Serial.println("o - Open gripper");
  Serial.println("p - Close gripper");
  Serial.println("l - Test NeoPixel");
  Serial.println("f - Configurare WiFi");

  Serial.println("=====================");

  char cmd = Serial.read();

  // ignora enter / newline
  if (cmd == '\n' || cmd == '\r')
    return;

  Serial.print("Comanda primita: ");
  Serial.println(cmd);

  switch (cmd)
  {
    case '0':
      Serial.println("Pornesc secventa completa PCA...");

      Serial.println("PcaPark");
      PcaPark();
      delay(1000);

      Serial.println("PcaPickup");
      PcaPickup();
      delay(1000);

      Serial.println("PcaNullDrop");
      PcaNullDrop();
      delay(1000);

      Serial.println("PcaFirstDrop");
      PcaFirstDrop();
      delay(1000);

      Serial.println("PcaSecondDrop");
      PcaSecondDrop();
      delay(1000);

      Serial.println("PcaThirdDrop");
      PcaThirdDrop();
      delay(1000);

      Serial.println("PcaPark");
      PcaPark();
      delay(1000);

      Serial.println("Secventa completa PCA terminata.");
      break;

    case '1':
      Serial.println("Execut PcaPark...");
      PcaPark();
      break;

    case '2':
      Serial.println("Execut PcaPickup...");
      PcaPickup();
      break;

    case '3':
      Serial.println("Execut PcaNullDrop...");
      PcaNullDrop();
      break;

    case '4':
      Serial.println("Execut PcaFirstDrop...");
      PcaFirstDrop();
      break;

    case '5':
      Serial.println("Execut PcaSecondDrop...");
      PcaSecondDrop();
      break;

    case '6':
      Serial.println("Execut PcaThirdDrop...");
      PcaThirdDrop();
      break;

    case '7':
      Serial.println("CALIBRAM ALB CONF");
      Serial.println("Pune senzorul pe ALB. Porneste in 5 secunde...");
      delay(5000);
      TCS3200_CONF_CalibrateWhite();
      Serial.println("Calibrare ALB terminata.");
      break;

    case '8':
      Serial.println("CALIBRAM NEGRU CONF");
      Serial.println("Pune senzorul pe NEGRU. Porneste in 5 secunde...");
      delay(5000);
      TCS3200_CONF_CalibrateBlack();
      Serial.println("Calibrare NEGRU terminata.");
      break;

    case '9':
      Serial.println("Afisez valorile de calibrare CONF...");
      TCS3200_CONF_PrintCalibration();
      break;

    case 'a':
      Serial.println("Afisez valorile RGB CONF...");
      TCS3200_CONF_PrintRGB();
      break;

    case 'i':
      Serial.println("Pornesc scan I2C...");
      scanI2C();
      break;

    case 's':
      TestServoManual();
      break;

    case 'b':
      Serial.println("Conveyor IN relay ON");
      ConveyorIN_ON();
      break;

    case 'n':
      Serial.println("Conveyor IN relay OFF");
      ConveyorIN_OFF();
      break;

    case 'm':
      Serial.println("Conveyor OUT relay ON");
      ConveyorOUT_ON();
      break;

    case 'v':
      Serial.println("Conveyor OUT relay OFF");
      ConveyorOUT_OFF();
      break;

    case 'c':
      Serial.println("START conveyors");
        ConveyorOUT_ON();
        ConveyorIN_ON();
      break;

    case 'x':
      Serial.println("STOP conveyors");
      ConveyorOUT_OFF();
      ConveyorIN_OFF();
      break;

    case 'l':
      Serial.println("Test NeoPixel");
      test_neopixel();
      break;

    case 'o':
      Serial.println("Open gripper");
      OpenGripper();
      break;

    case 'p':
      Serial.println("Close gripper");
      CloseGripper();
      break;
    
    case 'q':
      Serial.println("CALIBRAM ALB CONV");
      Serial.println("Pune senzorul pe ALB. Porneste in 5 secunde...");
      delay(5000);
      TCS3200_CONV_CalibrateWhite();
      Serial.println("Calibrare ALB CONV terminata.");
      break;

    case 'w':
      Serial.println("CALIBRAM NEGRU CONV");
      Serial.println("Pune senzorul pe NEGRU. Porneste in 5 secunde...");
      delay(5000);
      TCS3200_CONV_CalibrateBlack();
      Serial.println("Calibrare NEGRU CONV terminata.");
      break;

    case 'e':
      Serial.println("Afisez valorile de calibrare CONV...");
      TCS3200_CONV_PrintCalibration();
      break;
    case 'r':
      Serial.println("Afisez valorile RGB CONV...");
      TCS3200_CONV_PrintRGB();
      break;
    case 'f':
      configWifi();
      break;
    default:
      Serial.println("Comanda invalida.");
      break;
  }

  Serial.println();
  Serial.println("Test terminat. Introdu alta comanda.");
}