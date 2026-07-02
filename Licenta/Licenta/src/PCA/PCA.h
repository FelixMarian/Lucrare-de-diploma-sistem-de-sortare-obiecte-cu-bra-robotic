#pragma once
#ifndef PCA_H
#define PCA_H

/*********************************************************************
*                          INCLUDES
**********************************************************************/
#include <HardwareSerial.h>
#include <Adafruit_PWMServoDriver.h>
#include <Preferences.h>

/*********************************************************************
*                          DEFINES
**********************************************************************/
#define PCA_ADRESS 0x40
#define PCA_FREQUENCY 50


#define SERVO1 0
#define SERVO2 1
#define SERVO3 2
#define SERVO4 3

#define SERVO_MIN 150
#define SERVO_MAX 600
#define MIN_ANGLE 0
#define MAX_ANGLE 180


#define DEFAULT_ANGLE 0

/*********************************************************************
*                          VARIABLES
**********************************************************************/

// Global variables used across translation units.
// Definitions are provided in PCA.cpp to avoid multiple-definition linker errors.
extern int angle;
extern uint8_t servo1Angle;
extern uint8_t servo2Angle;
extern uint8_t servo3Angle;
extern uint8_t servo4Angle;


extern Preferences servoPrefs;
//Preset angles
/*
Servo 0 - 0 default pentru ridicare
Servo 0
Servo 0
Servo 0 
Servo 0
Servo 2- 180 e interior spre benzi (park)
Servo 2 - 150 exterior
Servo 3 - 0 pickup
Servo 3 - 60 park

Servo 4 - 90 - deschis gripper
        - 20 - inchid gripper

Pentru parcare: Sero 0 - 40, Servo 2 - 170, Servo 3 - 60
Pentru pickup: Servo 0 - 25, Servo 2 - 130, Servo 3 - 70
Plasare NULL: Servo 0 - 65, Servo 2 - 130, Servo 3 - 70
Plasare 1: Servo 0 - 100, Servo 2 - 145, Servo 3 - 70
Plasare 2: Servo 0 - 120, Servo 2 - 145, Servo 3 - 70
Plansare 3: Servo 0 - 140, Servo 2 - 145, Servo 3 - 70

*/

extern Adafruit_PWMServoDriver pca;
extern int pcaDrop;
/*********************************************************************
 *                       FUNCTIONS
*********************************************************************/

uint16_t angleToPWM(int ang);
uint16_t angleToPWM_Servo1(int ang);
void moveServoSmooth(uint8_t channel, int startAngle, int endAngle);
void PcaInit();
void recordAngles(uint8_t channel, int angle);
void PcaPark();
void PcaPickup();
void PcaNullDrop();
void PcaFirstDrop();
void PcaSecondDrop();
void PcaThirdDrop();
void SaveServoPositions();
void LoadServoPositions();
void OpenGripper();
void CloseGripper();
int boxDropped();
#endif // PCA_H