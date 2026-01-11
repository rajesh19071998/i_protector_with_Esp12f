#ifndef _WIFI_CONFIG_H
#define _WIFI_CONFIG_H

#ifndef _EEPROM_H
  #define _EEPROM_H
  #include <EEPROM.h> 
#endif //_EEPROM_H



#ifdef _ENABLE_I_PROTECTOR
  String BOARD_NUMBER = "1";
  String BOARD_NAME = "I_PROTECTOR";
  String WIFI_HOTSPOT_MODE = "HOTSPOT"; // WIFI / HOTSPOT / BOTH 

  byte BOARD_NUM = 1 ;
  byte ESP_NOW_DEST_BOARD_NUM = 2; //lora_esp_now_combo

#elif defined _LORA_ESP_NOW_COMBO
  String BOARD_NUMBER = "2";
  String BOARD_NAME = "LORA_ESP_NOW_COMBO";
  String WIFI_HOTSPOT_MODE = "HOTSPOT"; // WIFI / HOTSPOT / BOTH 

  byte BOARD_NUM = 2 ;
  byte ESP_NOW_DEST_BOARD_NUM = 1 ; // i_protecor
  byte LORA_DEST_BOARD_NUM = 3 ; // appl_lora

#elif defined _APPL_LORA
  String BOARD_NUMBER = "3";
  String BOARD_NAME = "APPL_LORA";
  //String WIFI_HOTSPOT_MODE = "BOTH"; // WIFI / HOTSPOT / BOTH 

  String WIFI_HOTSPOT_MODE = "HOTSPOT"; // WIFI / HOTSPOT / BOTH 

  byte BOARD_NUM = 3 ;
  byte LORA_DEST_BOARD_NUM = 2 ; // i_protector_lora  

#endif



String Global_IP = ""; // used only for info
String Local_DNS_Name = BOARD_NAME;

String STATIC_IP = "";
String GATEWAY_IP = "";

/*
String STATIC_IP = "192.168.31.111";
String GATEWAY_IP = "192.168.31.1";
*/

String  AP_NameChar = BOARD_NAME ;
String WiFiPassword = "123456789";

String     ssid = "RajeshJioFiber";
String password = "Rajesh@1234";
/*
String     ssid = "Rajesh iPhone";
String password = "123456789";
*/
/*
 String WIFI_version = "\nWIFI : V00.000.001";
SW_versions = SW_versions + WIFI_version ;
*/
#endif //_WIFI_CONFIG_H
