#ifndef WIFIMODULE_H
#define WIFIMODULE_H

/*********************************************************************
 *                       INCLUDES
*********************************************************************/
#include <Arduino.h>
#include <WebServer.h>
#include <Preferences.h>
#pragma once

/*********************************************************************
 *                       VARIABLES
*********************************************************************/

extern WebServer server;
extern int lastCommand;
extern String messageToPhone;

extern String ssid;
extern String password;

extern IPAddress local_IP;
extern IPAddress gateway;
extern IPAddress subnet;
extern boolean systemStarted;
/*********************************************************************
 *                       FUNCTIONS
*********************************************************************/
void initWebServer();
void webServerTaskHandler();
void sendMessage(String msg);
String readMessage();
int WifiConnected();
void loadWifiConfig();
void saveWifiConfig();

#endif // WIFIMODULE_H