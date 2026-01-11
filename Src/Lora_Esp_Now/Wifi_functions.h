#ifndef _WIFI_FUNCTIONS_H
#define _WIFI_FUNCTIONS_H

#include "WIFI_CONFIG.h"

const String wifi_conf_ver = "WIFI_CONF : V00.000.001";

//#define _WIFI_DEBUG

#ifndef _WIFI_CONFIG_H

   String  AP_NameChar = "Rajesh_ESP12F" ;
   String WiFiPassword = "123456789";

   String     ssid = "RajeshJioFiber";
   String password = "Rajesh@1998";
#endif

extern String DATA;

bool Static_IP();
void WIFI_Setup();

String MY_IP="";
int WIFI_Status = 0;

String Wifi_Pass, Wifi_Name, Hotspot_Name, Hotspot_Pass;

const long interval_WIFI = 1200000; //6000 * 10 =60000 60sec or 1 min * 20 = 1200000  20 min it will check wifi connection
unsigned long previousMillis_WIFI = 0, currentMillis_WIFI = 0; 


int OTA_flag , OTA_addr = 430, Wifi_Name_addr = 350, Wifi_Pass_addr = 370, Hotspot_Name_addr = 390, Hotspot_Pass_addr = 410;


void No_Static_IP()
{
  WiFi.config(0, 0, 0);
}


#ifdef _WIFI_CONFIG_H

bool Static_IP()
{
  bool ok = 1; // Done

    //Set new hostname
  WiFi.hostname(BOARD_NAME.c_str());

  //Get Current Hostname
#ifdef _WIFI_DEBUG  
  Serial.printf("New hostname: %s\n", WiFi.hostname().c_str());
#endif
  // Set your Static IP address
  //IPAddress local_IP(192, 168, 31, 250);
  IPAddress local_IP;
  local_IP.fromString(STATIC_IP); // from WIFI_CONFIG.h
  // Set your Gateway IP address
  //IPAddress gateway(192, 168, 31, 1);
  IPAddress gateway;
  gateway.fromString(GATEWAY_IP); // from WIFI_CONFIG.h

  IPAddress subnet(255, 255, 0, 0);
  IPAddress primaryDNS(8, 8, 8, 8);   //optional
  IPAddress secondaryDNS(8, 8, 4, 4); //optional

  // Configures static IP address
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
#ifdef _WIFI_DEBUG    
      Serial.println("STA Failed to configure");
#endif      
      ok = 0;
      No_Static_IP();
  }

  return ok ;
}

#else //_WIFI_CONFIG_H

bool Static_IP()
{
  bool ok = 1; //Done
  // Set your Static IP address
  IPAddress local_IP(192, 168, 31, 250);
  // Set your Gateway IP address
  IPAddress gateway(192, 168, 31, 1);

  IPAddress subnet(255, 255, 0, 0);
  IPAddress primaryDNS(8, 8, 8, 8);   //optional
  IPAddress secondaryDNS(8, 8, 4, 4); //optional

  // Configures static IP address
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
#ifdef _WIFI_DEBUG    
      Serial.println("STA Failed to configure");
#endif      
      ok = 0;
      No_Static_IP();
  }

  return ok ;
}


#endif //_WIFI_CONFIG_H



int writeStringToEEPROM(int addrOffset, String &strToWrite)
{
  byte len = strToWrite.length();
  EEPROM.write(addrOffset, len);

  for (int i = 0; i < len; i++)
  {
    EEPROM.write(addrOffset + 1 + i, strToWrite[i]);
  }
  EEPROM.commit();
  delay(100);
  return addrOffset+ 1 + len;
}

int readStringFromEEPROM(int addrOffset, String *strToRead)
{
  int newStrLen = EEPROM.read(addrOffset);
  char data[newStrLen + 1];

  for (int i = 0; i < newStrLen; i++)
  {
    data[i] = EEPROM.read(addrOffset + 1 + i);
  }
  data[newStrLen] = '\0'; // !!! NOTE !!! Remove the space between the slash "/" and "0" (I've added a space because otherwise there is a display bug)

  *strToRead = String(data);
  delay(100);
  return addrOffset + 1 +newStrLen;
}


void WriteWifiCredentials()
{
  writeStringToEEPROM(Hotspot_Name_addr, AP_NameChar);  // 19 char reserved for
  writeStringToEEPROM(Hotspot_Pass_addr, WiFiPassword);

  writeStringToEEPROM(Wifi_Name_addr, ssid);  // 19 char reserved for
  writeStringToEEPROM(Wifi_Pass_addr, password);  
}

void ReadWifiCredentials()
{
  readStringFromEEPROM(Hotspot_Name_addr, &AP_NameChar);  // 19 char reserved for 
  readStringFromEEPROM(Hotspot_Pass_addr, &WiFiPassword);

  readStringFromEEPROM(Wifi_Name_addr, &ssid);  // 19 char reserved for 
  readStringFromEEPROM(Wifi_Pass_addr, &password);
}

void Read_EEPROM_wifi_data(int op)
{
  String read_data;

  if(op == 1)
  {
    readStringFromEEPROM(Hotspot_Name_addr, &read_data);
    DATA = "Writen Data : " + read_data ;
  }
  if(op == 2)
  {
    readStringFromEEPROM(Hotspot_Pass_addr, &read_data);
    DATA = "Writen Data : " + read_data ;
  }
  if(op == 3)
  {
    readStringFromEEPROM(Wifi_Name_addr, &read_data);
    DATA = "Writen Data : " + read_data ;
  }
  if(op == 4)
  {
    readStringFromEEPROM(Wifi_Pass_addr, &read_data);
    DATA = "Writen Data : " + read_data ;
  }
}



void Wifi_Hotspot_Write(String data , int op)  // new mit
{
  switch (op) {
    case 1:
#ifdef _WIFI_DEBUG
        Serial.print("WIFI Name from MIT : ");
        Serial.println(data);
#endif
        writeStringToEEPROM(Hotspot_Name_addr, data);
        Read_EEPROM_wifi_data(1);
      break;

    case 2:
#ifdef _WIFI_DEBUG
        Serial.print("WIFI Pass from MIT : ");
        Serial.println(data);
#endif
        writeStringToEEPROM(Hotspot_Pass_addr, data);
        Read_EEPROM_wifi_data(2);
        break;

    case 3:
#ifdef _WIFI_DEBUG
        Serial.print("Hotspot Name from MIT : ");
        Serial.println(data);
#endif
        writeStringToEEPROM(Wifi_Name_addr, data);
        Read_EEPROM_wifi_data(3);
        break;

    case 4:
#ifdef _WIFI_DEBUG
        Serial.print("Hotspot Pass from MIT : ");
        Serial.println(data);
#endif
        writeStringToEEPROM(Wifi_Pass_addr, data);
        Read_EEPROM_wifi_data(4);
        break;

    default:
#ifdef _WIFI_DEBUG
        Serial.print("Invalid option : ");
        Serial.println(op);
#endif
        break;
  }
}



void Connect_WIFI(String ssid , String password , byte Re_try_count)
{
   // Connect to Wi-Fi network with SSID and password
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

     for(byte j = 0 ; j < Re_try_count ; j ++)
     {
       if(WiFi.status() != WL_CONNECTED) 
       {
         delay(500);
         Serial.print(".");
         delay(50);
       }
       else
       {
         WIFI_Status = 1;
         // Print local IP address and start web server
         Serial.println("");
         Serial.println("WiFi connected.");
         Serial.println("IP address: ");
         Serial.println(WiFi.localIP());
         MY_IP = WiFi.localIP().toString();
         break;
       }
     }
}

void Set_Hotspot(String ssid , String password)
{
  // Set device as a Wi-Fi Station
  // WiFi.disconnect();
   WiFi.mode(WIFI_STA);
   WiFi.disconnect();
   
   boolean conn = WiFi.softAP(ssid, password);
   Serial.println("IP address: ");
   Serial.println(WiFi.localIP());
   MY_IP = WiFi.localIP().toString();
}

void wifi_connectedd()
{
  delay(100);
  if(WiFi.status() == WL_CONNECTED)
  {
    WIFI_Status = 1 ;
  }
  else
  {
    WIFI_Status = 0 ;
  }
}

void Wifi_and_Hotspot_Mode()
{
  Connect_WIFI( ssid , password , 20 );
  wifi_connectedd();
  if( WIFI_Status == 1 )
  {
    Serial.println("WIFI Connected Successfully ");
  }
  else
  {
    No_Static_IP();
    Set_Hotspot( AP_NameChar , WiFiPassword );
    Serial.println("HOT_SPOT Created Successfully ");
  }
}

void Hotspot_Only_Mode()
{
    No_Static_IP();
    Set_Hotspot( AP_NameChar , WiFiPassword );
    Serial.println("HOT_SPOT Created Successfully ");
}

void Wifi_Only_Mode()
{
  static int wifi_retry_counter = 200 ; // 200 * 10 sec = 33 min's

  Connect_WIFI( ssid , password , 20 );
  wifi_connectedd();
  if( WIFI_Status == 1 )
  {
    Serial.println("WIFI Connected Successfully ");
  }
  else
  {
    if(wifi_retry_counter)
    {
      WIFI_Setup();
      wifi_retry_counter-- ;
      delay(10000); // 10 sec
    }
    else
    {
      Hotspot_Only_Mode(); //for safety purpose , it will activate after 200 tries of wifi connect.
    }
  }
}



void WIFI_Setup()
{
  
  if(STATIC_IP != "")
      Static_IP();

  if(WIFI_HOTSPOT_MODE == "BOTH")
  {
    Wifi_and_Hotspot_Mode();
  }

  else if(WIFI_HOTSPOT_MODE == "WIFI")
  {
    Wifi_Only_Mode(); 
  }

  else if(WIFI_HOTSPOT_MODE == "HOTSPOT")
  {
    Hotspot_Only_Mode(); // for ESP_NOW
  }

  
   
}



void wifi_check_loop() // need to check RJV
{
  currentMillis_WIFI = millis();

  if (currentMillis_WIFI - previousMillis_WIFI >= interval_WIFI) 
  {
    previousMillis_WIFI = currentMillis_WIFI; // every 20 min
    
    wifi_connectedd();
    if( WIFI_Status == 0 ) // wifi not connected
    {
      WIFI_Setup();
    }
   }
}




#endif //_WIFI_FUNCTIONS_H
