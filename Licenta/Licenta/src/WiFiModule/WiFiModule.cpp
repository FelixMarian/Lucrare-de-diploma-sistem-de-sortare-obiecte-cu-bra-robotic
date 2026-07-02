/*********************************************************************
*                      INCLUDES
**********************************************************************/
#include <WiFi.h>
#include "WiFiModule.h"

/*********************************************************************
*                      VARIABLES
**********************************************************************/

String receivedMessage = "";
String messageToPhone = "";

unsigned long lastHeartbeatTime = 0;
String hearthbeatMessage = "";
const unsigned long heartbeatInterval = 3000; // 3 secunde

int lastCommand;
boolean systemStarted = false;
//Variables used to have a static IP adress for the ESP32
String ssid = "LICENTA_FELIX";
String password = "12345678";

IPAddress local_IP(192, 168, 137, 50);
IPAddress gateway(192, 168, 137, 1);
IPAddress subnet(255, 255, 255, 0);

WebServer server(80);

/*********************************************************************
*    FUNCTION NAME: initWebServer
*
*    DESCRIPTION: Initializes the web server.
**********************************************************************/
void initWebServer() {
  //Incarcam configuratia WiFi din memoria nevolatila pentru a putea avea o adresa IP statica
  //si a ne conecta la reteaua WiFi configurata anterior. Daca nu exista o configuratie salvata, 
  //se vor folosi valorile implicite: ssid = "LICENTA_FELIX", password = "12345678", 
  //local_IP = 192.168.137.50, gateway = 192.168.137.1, subnet = 255.255.255.0
  loadWifiConfig();
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Configurare IP static esuata");
  }
  WiFi.begin(ssid.c_str(), password.c_str());
  //Afisare adresa IP Locala
  Serial.println();
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
  //Endpointuri comunicare
  server.on("/send", []() {
    if (server.hasArg("msg")) {
      receivedMessage = server.arg("msg");
      server.send(200, "text/plain", "OK");
    } else {
      server.send(400, "text/plain", "Lipseste msg");
    }
  });
  server.on("/read", []() {
    String temp = messageToPhone;
    messageToPhone = "";
    server.send(200, "text/plain", temp);
  });
  server.on("/heartbeat", []() {
    server.send(200, "text/plain", hearthbeatMessage);
  });
  server.begin();
}

/*********************************************************************
*    FUNCTION NAME: loadWifiConfig
*
*    DESCRIPTION: Loads the WiFi configuration from non-volatile memory.
**********************************************************************/
void loadWifiConfig()
{
  Preferences prefs;
  prefs.begin("wifi_cfg", true);

  ssid = prefs.getString("ssid", "");
  if(ssid == "")
  {
    ssid = "LICENTA_FELIX";
  }

  password = prefs.getString("pass", "");
  if(password == "")
  {
    password = "12345678";
  }

  String ipStr = prefs.getString("ip", "");
  if(ipStr == "")
  {
    local_IP = IPAddress(192, 168, 137, 50);
  }
  else
  {
    local_IP.fromString(ipStr);
  }

  String gatewayStr = prefs.getString("gateway", "");
  if(gatewayStr == "")
  {
    gateway = IPAddress(192, 168, 137, 1);
  }
  else
  {
    gateway.fromString(gatewayStr);
  }

  String subnetStr = prefs.getString("subnet", "");
  if(subnetStr == "")
  {
    subnet = IPAddress(255, 255, 255, 0);
  }
  else
  {
    subnet.fromString(subnetStr);
  }

  prefs.end();

  Serial.println("Configuratia WiFi a fost incarcata");
}

/*********************************************************************
*    FUNCTION NAME: saveWifiConfig
*
*    DESCRIPTION: Saves the WiFi configuration to non-volatile memory.
**********************************************************************/
void saveWifiConfig()
{
  Preferences prefs;
  prefs.begin("wifi_cfg", false);

  prefs.putString("ssid", ssid);
  prefs.putString("pass", password);
  prefs.putString("ip", local_IP.toString());
  prefs.putString("gateway", gateway.toString());
  prefs.putString("subnet", subnet.toString());

  prefs.end();
}

/*********************************************************************
*    FUNCTION NAME: WifiConnected
*
*    DESCRIPTION: Checks if the WiFi is connected.
**********************************************************************/
int WifiConnected()
{
  if (WiFi.status() == WL_CONNECTED) {
    return 1;
  }
  return 0;

}

/*********************************************************************
*    FUNCTION NAME: handleAppMessage
*
*    DESCRIPTION: Handles messages received from the app.
**********************************************************************/
void handleAppMessage(String cmd)
{
  cmd.trim();

  Serial.print("Received: ");
  Serial.println(cmd);

  if (cmd == "0x20") {
    lastCommand = 1;
  }
  else if (cmd == "0x2") {
    lastCommand = 2;
  }
  else if (cmd == "0x4") {
    lastCommand = 3;
  }
  else if (cmd == "0x8") {
    lastCommand = 4;
  }
  else if (cmd == "0x10") {
    lastCommand = 5;
  }
  else if (cmd == "0x02") {
    systemStarted = true;
  }
  else if (cmd == "0x002") {
    systemStarted = false;
  }
  else {
    lastCommand = 0;
  }
}

/*********************************************************************
*    FUNCTION NAME: webServerTaskHandler
*
*    DESCRIPTION: Handles the web server tasks.
**********************************************************************/
void webServerTaskHandler() {

  server.handleClient();
  //lastHeartbeatTime = 3 secunde
  if (WiFi.status() == WL_CONNECTED) {
      if (millis() - lastHeartbeatTime >= heartbeatInterval) {
        hearthbeatMessage = "0x001";
        lastHeartbeatTime = millis();
      }
    }
  //Citre mesaje primite de la aplicatia mobila
  String cmd = readMessage();
  if (cmd != "") {
    handleAppMessage(cmd);
  }
}

/******************************************************************************
*    FUNCTION NAME: sendMessage
*
*    DESCRIPTION: Sends a message to the phone by updating the messageToPhone
*                 variable which can be read by the phone through the /read endpoint.
********************************************************************************/
void sendMessage(String msg) {
  messageToPhone = msg;
}


/****************************************************************************
*    FUNCTION NAME: readMessage
*
*    DESCRIPTION: Reads the received message and clears it after reading to 
*                 avoid processing the same message multiple times.
****************************************************************************/
String readMessage() {
  String msg = receivedMessage;
  receivedMessage = "";   
  return msg;
}