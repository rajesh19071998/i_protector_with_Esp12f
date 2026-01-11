#ifndef _INO_
#define _INO_
String SW_versions = "\nINO : V00.001.003";

#if 0
bugs
-------
#endif

//#define _ENABLE_GOOGLE_SHEET
#define NEW_IDE
//#define OLD_IDE

#define _ENABLE_I_PROTECTOR
//#define _LORA_ESP_NOW_COMBO
//#define _APPL_LORA


#define _TESTING  // remove macro in Motor_Status() RJV MOTOR_Control.h 



#if defined (_APPL_LORA) && defined (_ENABLE_I_PROTECTOR ) && defined (_LORA_ESP_NOW_COMBO )
  #error "Must enable only one macro....! _APPL_LORA  or  _ENABLE_I_PROTECTOR  or _LORA_ESP_NOW_COMBO ";
#elif defined (_ENABLE_I_PROTECTOR) && defined (_LORA_ESP_NOW_COMBO )
  #error "Must enable only one macro....! _ENABLE_I_PROTECTOR  or  _LORA_ESP_NOW_COMBO ";
#elif defined (_LORA_ESP_NOW_COMBO) && defined (_APPL_LORA )
  #error "Must enable only one macro....! _LORA_ESP_NOW_COMBO  or  _APPL_LORA ";
#elif defined (_APPL_LORA) && defined (_ENABLE_I_PROTECTOR )
  #error "Must enable only one macro....! _APPL_LORA  or  _ENABLE_I_PROTECTOR ";  

#endif






#ifdef _ENABLE_I_PROTECTOR
  #define _ENABLE_ESP_NOW
#elif defined _LORA_ESP_NOW_COMBO
  #define _ENABLE_LORA
  #define _ENABLE_ESP_NOW
#elif defined _APPL_LORA
  #define _ENABLE_LORA
  #define _ENABLE_GOOGLE_SHEET
#endif



#if defined OLD_IDE // Arduino IDE version 1.xx
  #include "OTA_V4.h"
#elif defined NEW_IDE  // Arduino IDE version 2.xx
  #include "OTA_V5.h"
#endif

String SW_compiled_date   = __DATE__ ; // whenever this SW compiled by Arduino ide it will store date
String SW_compiled_time   = __TIME__ ;


#include "Application_functions.h"

#include "MIT_APP.h" //please include at last




#if 0

#if defined OLD_IDE // Arduino IDE version 1.xx
  const String VER[] = {ino_ver, mit_app_ver, ota_v4_ver,  wifi_conf_ver};
#elif defined NEW_IDE  // Arduino IDE version 2.xx
  const String VER[] = {ino_ver, mit_app_ver, ota_v5_ver,  wifi_conf_ver};
#endif

#endif


void setup() {
 Serial.begin(115200);
 EEPROM.begin(512);

  WriteWifiCredentials();
 
  ReadWifiCredentials();   
  WIFI_Setup(); 
 OTA_flag = EEPROM.read(OTA_addr);
 //OTA_flag = 0;

 Application_Setup();
#if 0
 Serial.println("**** SW Versions *****");
 for(byte i = 0 ; i < 4 ; i ++)
    Serial.println(VER[i]);

  Serial.println(AP_NameChar);
  Serial.println(WiFiPassword);
  Serial.println(ssid);
  Serial.println(password);
#endif 

  
 if(OTA_flag)
  {
      OTA_Setup();
  }
 else
  {
    web_site_setup();
    MIT_APP_Setup();
#ifdef _ENABLE_GOOGLE_SHEET
    google_sheet_setup();
#endif    
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    MY_IP = WiFi.localIP().toString();
    
  }
  
   local_dns_setup();
}




void loop() {
 unsigned long currentMillis = millis();
  wifi_check_loop(); // every 20 min

   local_dns_loop();

  if(OTA_flag)
  {
      OTA_loop();
  }
  else
  {
   // MIT_loop(); // MIT_loop not required 
    Application_loop();
   
  } 

}



#endif //_INO_
