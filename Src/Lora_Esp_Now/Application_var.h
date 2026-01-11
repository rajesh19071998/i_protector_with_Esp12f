#ifndef _APPLICATION_VARIABLES_H
#define _APPLICATION_VARIABLES_H

#define MAX_TIMERS 10

// Must start timer from 3 (0,1,2 was reserved )
#define G_SHEET_TIMER             1  // timer number
#define SLEEP_TIMER1              3  // 5 sec timer


#ifndef _ENABLE_I_PROTECTOR
  #define LORA_SEND_RECEIVE_TIMER   4  // E32_lora_var.h (setup)
#endif

#ifdef _ENABLE_I_PROTECTOR
   #define MOTOR_ON_DELAY_TIME_TIMER    5  
   #define PERIODIC_REPLAY_TIMER         6
#endif  

#ifdef _LORA_ESP_NOW_COMBO
   #define BATTERY_SOC_READ_DELAY_TIMER 5
#endif

#ifdef _APPL_LORA
  #define NIOPIXEL_LED_DELAY_TIMER      5
#endif


#include "PIN_CONFIG.h"
#include "local_DNS.h"
#include "Millis_Timer.h"
#include "web_site.h"
#ifdef _ENABLE_GOOGLE_SHEET
  #include "google_sheet.h"
#endif

//#include "Application_data.h"

extern String Appl_mit_DATA;
extern int MIT_flag;
String MIT_Appl_cmd = "Appl CMD's\n";

#define DEBUG 1
















#endif //_APPLICATION_VARIABLES_H