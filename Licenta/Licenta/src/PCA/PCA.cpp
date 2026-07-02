/*********************************************************************
 *                       INCLUDES
*********************************************************************/
#include "PCA.h"

/*********************************************************************
 *                       VARIABLES
*********************************************************************/
int angle = DEFAULT_ANGLE;
uint8_t servo1Angle = 30;
uint8_t servo2Angle = 170;
uint8_t servo3Angle = 60;
uint8_t servo4Angle = DEFAULT_ANGLE;
Preferences servoPrefs;
int pcaDrop = 0;
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(PCA_ADRESS);

/*********************************************************************
*    FUNCTION NAME: angleToPWM
*
*    DESCRIPTION: Converts a given angle (0-180 degrees) to the 
*                 corresponding PWM value for the servo motor.
**********************************************************************/
uint16_t angleToPWM(int angle)
{
  return map(angle, MIN_ANGLE, MAX_ANGLE, SERVO_MIN, SERVO_MAX);
}

/*********************************************************************
*    FUNCTION NAME: CloseGripper
*
*    DESCRIPTION: Closes the gripper by moving the corresponding 
*                 servo to the closed position.
**********************************************************************/
void CloseGripper()
{
  moveServoSmooth(SERVO4, servo4Angle, 15);
}

/*********************************************************************
*    FUNCTION NAME: OpenGripper
*
*    DESCRIPTION: Opens the gripper by moving the corresponding 
*                 servo to the open position.
**********************************************************************/
void OpenGripper()
{
  moveServoSmooth(SERVO4, servo4Angle, 90);
}



/*********************************************************************
*    FUNCTION NAME: recordAngles
*
*    DESCRIPTION: Records the current angle of a servo motor in the 
*                 corresponding variable based on the channel number
*                 and saves the positions to non-volatile storage (NVS).
**********************************************************************/
void recordAngles(uint8_t channel, int angle)
{
  switch(channel)
  {
    case 0:
      servo1Angle = (uint8_t)angle;
      break;
    case 1:
      servo2Angle = (uint8_t)angle;
      break;
    case 2:
      servo3Angle = (uint8_t)angle;
      break;
    case 3:
      servo4Angle = (uint8_t)angle;
      break;
  }
  SaveServoPositions();
}

/*********************************************************************
*    FUNCTION NAME: angleToPWM
*
*    DESCRIPTION: Converts a given angle (0-180 degrees) to the corresponding 
*                 PWM value for the servo motor.
**********************************************************************/
void moveServoSmooth(uint8_t channel, int startAngle, int endAngle)
{
  int diff = endAngle - startAngle;
  int steps = abs(diff);
  if (steps == 0) return;

  for (int i = 0; i <= steps; i++)
{
    float t = (float)i / steps;  
    //Function de easing pentru a crea o miscare mai fluida a servomotorului
    float ease = 0.5 - 0.5 * cos(t * PI);
    int angle = startAngle + diff * ease;
    pca.setPWM(channel, 0, angleToPWM(angle));
    delay(20);
  }

  recordAngles(channel, endAngle);
}

/*********************************************************************
*    FUNCTION NAME: PcaPark
*
*    DESCRIPTION: This function parks the arm into the designated position
*                 to avoid servo motors premature wear and tear
**********************************************************************/
void PcaPark()
{
  pcaDrop = 0;
  moveServoSmooth(SERVO2, servo2Angle, 120);
  delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  //delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 100);
  delay(250);
  moveServoSmooth(SERVO1, servo1Angle, 40);
  delay(250);
  moveServoSmooth(SERVO3, servo3Angle, 60);
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 160);
  pcaDrop = 1;
}

/*********************************************************************
*    FUNCTION NAME: PcaPickup
*
*    DESCRIPTION: This function moves the arm into the designated 
*                 position for picking up objects
**********************************************************************/
void PcaPickup()
{
  moveServoSmooth(SERVO2, servo2Angle, 130);
  delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  //delay(500);
  moveServoSmooth(SERVO2, servo2Angle, 100);
  delay(250);
  moveServoSmooth(SERVO1, servo1Angle, -8); //0
  if (servo3Angle != 70) {
    delay(250);
    moveServoSmooth(SERVO3, servo3Angle, 70); //70
  }
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 145);
  delay(250);
  CloseGripper();
}

/*********************************************************************
*    FUNCTION NAME: PcaNullDrop
*
*    DESCRIPTION: This function moves the arm into the designated 
*                 position for dropping off objects in the rejected location
**********************************************************************/
void PcaNullDrop()
{
  pcaDrop = 0;
  moveServoSmooth(SERVO2, servo2Angle, 100);
  //delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  delay(250);
  moveServoSmooth(SERVO1, -8, 55);

  if (servo3Angle != 70) {
    delay(250);
    moveServoSmooth(SERVO3, servo3Angle, 70);
  }
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 140);
  OpenGripper();
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 100);
  pcaDrop = 1;
}

/*********************************************************************
*    FUNCTION NAME: PcaFirstDrop
*
*    DESCRIPTION: This function moves the arm into the designated 
*                 position for dropping off objects in the first location
**********************************************************************/
void PcaFirstDrop()
{
  pcaDrop = 0;
  moveServoSmooth(SERVO2, servo2Angle, 100);
  //delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  delay(250);
  moveServoSmooth(SERVO1, -8, 100);
  //if (servo3Angle != 70) {
  //  delay(250);
  //  moveServoSmooth(SERVO3, servo3Angle, 70);
  //}
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 145);
  delay(250);
  OpenGripper();
  pcaDrop = 1;
}

/*********************************************************************
*    FUNCTION NAME: PcaSecondDrop
*
*    DESCRIPTION: This function moves the arm into the designated 
*                 position for dropping off objects in the second location
**********************************************************************/
void PcaSecondDrop()
{
  pcaDrop = 0;
  moveServoSmooth(SERVO2, servo2Angle, 120);
  delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  //delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 100);
  delay(250);
  moveServoSmooth(SERVO1, -8, 140);
  if (servo3Angle != 70) {    
    delay(250);
    moveServoSmooth(SERVO3, servo3Angle, 70);
  }
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 145);
  OpenGripper();
  pcaDrop = 1;
}

/*********************************************************************
*    FUNCTION NAME: PcaThirdDrop
*
*    DESCRIPTION: This function moves the arm into the designated 
*                 position for dropping off objects in the third location
**********************************************************************/
void PcaThirdDrop()
{
  pcaDrop = 0;
  moveServoSmooth(SERVO2, servo2Angle, 120);
  delay(250);
  //moveServoSmooth(SERVO3, servo3Angle, 180);
  //delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 100);
  delay(250);
  moveServoSmooth(SERVO1, -8, 170);
  if (servo3Angle != 70) {
    delay(250);
    moveServoSmooth(SERVO3, servo3Angle, 70);
  }
  delay(250);
  moveServoSmooth(SERVO2, servo2Angle, 145);
  OpenGripper();
  pcaDrop = 1;
}




/*********************************************************************
*    FUNCTION NAME: PcaInit
*
*    DESCRIPTION: Initializes the PCA9685 module and sets the PWM frequency.
**********************************************************************/
void PcaInit() {
  pca.begin();
  //Servomotor frequency (50Hz for 20ms period)
  pca.setPWMFreq(50); 
  LoadServoPositions();

  pca.setPWM(SERVO1, 0, angleToPWM(servo1Angle));
  pca.setPWM(SERVO2, 0, angleToPWM(servo2Angle));
  pca.setPWM(SERVO3, 0, angleToPWM(servo3Angle));
  pca.setPWM(SERVO4, 0, angleToPWM(servo4Angle));
}

/*********************************************************************
*    FUNCTION NAME: SaveServoPositions
*
*    DESCRIPTION: Saves the current positions of the servos to non-volatile memory.
**********************************************************************/
void SaveServoPositions()
{
  servoPrefs.begin("servos", false);

  servoPrefs.putUChar("servo1", servo1Angle);
  servoPrefs.putUChar("servo2", servo2Angle);
  servoPrefs.putUChar("servo3", servo3Angle);
  servoPrefs.putUChar("servo4", servo4Angle);

  servoPrefs.end();
}



/*********************************************************************
*    FUNCTION NAME: LoadServoPositions
*
*    DESCRIPTION: Loads the saved positions of the servos from non-volatile memory.
**********************************************************************/
void LoadServoPositions()
{
  servoPrefs.begin("servos", true);

  servo1Angle = servoPrefs.getUChar("servo1", 30);
  servo2Angle = servoPrefs.getUChar("servo2", 170);
  servo3Angle = servoPrefs.getUChar("servo3", 60);
  servo4Angle = servoPrefs.getUChar("servo4", DEFAULT_ANGLE);

  servoPrefs.end();
}


int boxDropped(){
  return 1;
}