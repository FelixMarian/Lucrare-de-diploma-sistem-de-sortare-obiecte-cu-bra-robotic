/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include "Wenglor.h"

/*********************************************************************
*    FUNCTION NAME: InitWenglor
*
*    DESCRIPTION: Initializes the Wenglor sensor.
**********************************************************************/
void InitWenglor()
{
    pinMode(WENGLOR_PIN, INPUT);
}

/*********************************************************************
*    FUNCTION NAME: ReadWenglor
*
*    DESCRIPTION: Reads the value from the Wenglor sensor. Returns 1 if
*                 an object is detected and 0 if no object is detected.
*                 The sensor is active low, meaning it returns LOW when 
*                 an object is detected.
**********************************************************************/
int ReadWenglor()
{
    if(digitalRead(WENGLOR_PIN) == HIGH){
        Serial.println("Obiect detectat de senzorul Wenglor.");
        return 1; 
    }
    else{
        Serial.println("Niciun obiect detectat de senzorul Wenglor.");
        return 0; 

    }

}