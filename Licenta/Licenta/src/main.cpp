/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include <Wire.h>
#include <Arduino.h>
#include "PCA/PCA.h"
#include "TCS3200/TCS.h"
#include "Relay/Relay.h"
#include "Tst/Tst.h"
#include "WiFiModule/WiFiModule.h"
#include "Wenglor/Wenglor.h"
#include "NeoPixel/Neopixel.h"

/*********************************************************************
*                      DEFINES
**********************************************************************/
//DEVEL is used for testing different functions and modules without 
//      following the normal flow of the application.
#define DEVEL 0
//DEBUG is used for printing debug messages and using hardcoded values 
//      for testing purposes, without affecting the hardware.
#define DEBUG 0

//Indexes for saving the configured colors in memory to know  
//      where each color should be placed.
#define COLOR1_INDEX 0
#define COLOR2_INDEX 1
#define COLOR3_INDEX 2

/*********************************************************************
*                      VARIABLES
**********************************************************************/
//Variable used in loop. configState = 1 means that we are in the configuration phase, 
//      configState = 0 means that we are in the normal flow of the application.
int configState; 
static bool objectProcessed = true;

//Preprocessor directive to define a debug color for testing purposes without using the sensors. 
//This allows us to test the flow of the application and the configuration of the colors without
//      needing to have the sensors working and calibrated.
//PrintDebugColor() is used to print the debug color values to the serial monitor.
#if DEBUG
  RGBColor culDebug = {073, 570, 0}; 
  /*********************************************************************
  *    FUNCTION NAME: PrintDebugColor
  *
  *    DESCRIPTION: Prints the debug color values to the serial monitor.
  **********************************************************************/
  void PrintDebugColor(){
    Serial.print("Culoare configurata: R=");
    Serial.print(culDebug.r);
    Serial.print(" G=");
    Serial.print(culDebug.g);
    Serial.print(" B=");
    Serial.println(culDebug.b);
  }
#endif
//Variable used to store the last command received from the phone through the web server. 
//This variable is used in the configuration phase to know the state of the configuration.
enum SystemState {
  STATE_TEST_MECHANISMS=0, //LAST LAST LAST
  STATE_CONFIG_CONNECT,
  STATE_CONFIG_CUL1,
  STATE_CONFIG_CUL2,
  STATE_CONFIG_CUL3,
  STATE_READY
};

//Variable used to store the beggining state of the system. 
//It will be updated in the loop function according to the 
//      flow of the application.
SystemState currentState = STATE_TEST_MECHANISMS;


/*********************************************************************
*    FUNCTION NAME: taskWebServer
*
*    DESCRIPTION: Task for handling web server and processing commands from phone.
**********************************************************************/
void taskWebServer(void *param) {
  while (true) {
    webServerTaskHandler();
    vTaskDelay(10 / portTICK_PERIOD_MS); 
  }
}

void setup()
{
  //Initializare comunicare seriala si I2C 
  Wire.begin();
  Serial.begin(9600);
  //Initializare distribuitor PCA9685
  PcaInit(); 
  //Initializare senzori de culoare TCS3200
  TCS3200_CONV_Init(); //CONV - Banda transportoare
  TCS3200_CONF_Init(); //CONF - Configurare
  //Incarcare valori de calibrare din memoria nevolatila
  LoadCalibration_CONF();
  LoadCalibration_CONV();
  //Initializare relee pentru benzi transportoare
  InitConveyorRelays();

  strip.begin();//Initializare banda Neopixel
  InitWenglor();//Initializare senzor Wenglor
  initWebServer();//Initilizare server web
  //Task folosit pentru comunicarea cu aplicatia mobila
  xTaskCreatePinnedToCore(
    taskWebServer,     
    "WebServerTask",   
    4096,
    NULL,
    1,                 
    NULL,
    0                  
  );

  configState = 1; //Set configState to 1 to start the configuration phase in the loop function
}

void loop()
{
  #if DEVEL
    TestMode();
    setColorForModule(7, 0, 255, 0); 
  #else
    if (configState){
      switch(currentState){
        case STATE_TEST_MECHANISMS:
          setModuleState(STATE_TEST_MECHANISMS, 2); // 1 - LED rosu, 2 - LED galben, 3 - LED verde 
          #if DEBUG
            Serial.println("Test mecanisme complet");
            setModuleState(STATE_TEST_MECHANISMS, 2); Serial.println("Setez LED modul TEST pe GALBEN");
            Serial.println("Incep sa testez releele"); TestConveyorRelays(); Serial.println("Releele au fost testate"); 
            test_neopixel(); Serial.println("Rulez test NeoPixel");
            setColorForModule(6, 0, 255, 0);
            delay(1000); Serial.println("Astept 2 secunde...");
            currentState = STATE_CONFIG_CONNECT;
          #else
            TestConveyorRelays();
            test_neopixel();

            delay(1000);
            setModuleState(STATE_TEST_MECHANISMS, 3); 
            currentState = STATE_CONFIG_CONNECT;
          #endif
          break; 
        case STATE_CONFIG_CONNECT:
          setModuleState(STATE_CONFIG_CONNECT, 2); 
          if(WifiConnected()){
            delay(1000);
            setModuleState(STATE_CONFIG_CONNECT, 3); 
            currentState = STATE_CONFIG_CUL1;
              #if DEBUG
                Serial.println("Conexiune stabilita. Trec la configurare culoare 1.");
              #endif
          }
          break;
        case STATE_CONFIG_CUL1:
          RGBColor cul1; //Variabila folosita pentru salvarea culorii detectate
            #if DEBUG
              if (cul1.r == 0 && cul1.g == 0 && cul1.b == 0) {
                SaveColors_CONF(COLOR1_INDEX, culDebug);
                currentState = STATE_CONFIG_CUL2;
                PrintDebugColor();
                Serial.println("Culoare 1 configurata. Trec la configurare culoare 2.");
              }
            #else
              if(lastCommand == 3){
                setModuleState(STATE_CONFIG_CUL1, 2);
                RGBColor cul1 = TCS3200_CONF_ReadRGB();
                messageToPhone = RGBColorToString(cul1); //Feedback pentru telefon 
                SaveColors_CONF(COLOR1_INDEX, cul1); //Salvare culoare detectata in memorie
                setModuleState(STATE_CONFIG_CUL1, 3); 
                lastCommand = 0; 
                currentState = STATE_CONFIG_CUL2;
              }
            #endif
          break;
        case STATE_CONFIG_CUL2:
          setModuleState(STATE_CONFIG_CUL2, 2); 
          RGBColor cul2;
            #if DEBUG
              if (cul2.r == 0 && cul2.g == 0 && cul2.b == 0) {

                SaveColors_CONF(COLOR2_INDEX, culDebug);
                currentState = STATE_CONFIG_CUL3;
                PrintDebugColor();
                Serial.println("Culoare 2 configurata. Trec la configurare culoare 3.");
              }
            #else
              if(lastCommand == 4){
                RGBColor cul2 = TCS3200_CONF_ReadRGB();
                messageToPhone = RGBColorToString(cul2);
                SaveColors_CONF(COLOR2_INDEX, cul2);
                setModuleState(STATE_CONFIG_CUL2, 3);
                lastCommand = 0; 
                currentState = STATE_CONFIG_CUL3;
              }
            #endif
          break;
        case STATE_CONFIG_CUL3:
          setModuleState(STATE_CONFIG_CUL3, 2); 
          RGBColor cul3;
            #if DEBUG
              if (cul3.r == 0 && cul3.g == 0 && cul3.b == 0) {
                SaveColors_CONF(COLOR3_INDEX, culDebug);
                currentState = STATE_READY;
                PrintDebugColor();
                Serial.println(culDebug.b);
                Serial.println("Culoare 3 configurata. Trec la starea READY.");
              }
            #else
              if(lastCommand == 5){
                cul3 = TCS3200_CONF_ReadRGB();
                messageToPhone = RGBColorToString(cul3);
                SaveColors_CONF(COLOR3_INDEX, cul3);
                setModuleState(STATE_CONFIG_CUL3, 3);
                lastCommand = 0;
                PrintSavedColors();
                currentState = STATE_READY;
              }
            #endif
          break;
        case STATE_READY:
          setModuleState(STATE_READY,3);
          configState = 0;
            #if DEBUG
              Serial.println("Sistemul este pregatit");
            #endif
          break;
    }
  }
  else 
  {
      static bool objectDetected = false;
      if(!objectDetected)
      {
          Serial.println(systemStarted);
          if(systemStarted)
            ConveyorIN_ON();
          else
            ConveyorIN_OFF();
          if(ReadWenglor())
          {
              objectDetected = true;

              ConveyorIN_OFF();
              delay(1000);
              RGBColor detectedColor = TCS3200_CONV_ReadRGB();
              int detectedType = compareColor(detectedColor); 
              
              PcaPickup();
              delay(250);

              switch(detectedType)
              {
                  case 1:
                      ConveyorOUT_OFF();
                      PcaFirstDrop();
                      messageToPhone = "0x040";
                      #if DEBUG
                        Serial.println("Obiect sortat la containerul 1");
                      #endif
                        break;

                  case 2:
                      ConveyorOUT_OFF();
                      PcaSecondDrop();
                      messageToPhone = "0x080";
                      #if DEBUG
                        Serial.println("Obiect sortat la containerul 2");
                      #endif
                      break;

                  case 3:
                      ConveyorOUT_OFF();
                      PcaThirdDrop();
                      messageToPhone = "0x100";
                      #if DEBUG
                        Serial.println("Obiect sortat la containerul 3");
                      #endif
                      break;

                  default:
                      ConveyorOUT_ON();
                      PcaNullDrop();
                      messageToPhone = "0x200";
                      #if DEBUG
                        Serial.println("Culoare necunoscuta");
                      #endif
                      break;
              }

              delay(1000);

              // Asteptam ca obiectul sa nu mai fie in dreptul senzorului
              while(!pcaDrop)
              {
                  delay(10);
              }

              objectDetected = false;
          }
      }
  }
  #endif
}