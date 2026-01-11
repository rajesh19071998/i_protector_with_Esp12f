#ifndef _APPLICATION_FUNCTIONS_H
#define _APPLICATION_FUNCTIONS_H

#include "string.h"

#include "Application_var.h"
//#include "RYB_AC_Module.h"
#ifdef _ENABLE_LORA
  #include "E32_lora.h"
#endif
#ifdef _ENABLE_ESP_NOW  
  #include "ESP_Now.h"
#endif

#ifndef _ENABLE_I_PROTECTOR
  #include "MOTOR_Data_pkt_request.h"
#endif  

#ifdef _APPL_LORA
 #include "ic_74hc165.h"
 #include "ic_74hc165_switch.h"
 #include "Niopixel_leds.h"
#endif

#define DEBUG 1
//#define GENERAL_PKT_REQUEST_TIMER 9 // dummy RJV

// This file related Header files , Macros , variables , structures must be declared in  "Application_var.h" file

char n_s_buffer[15]; // convert int to string
String VARange = "";

void Application_Setup()
{
#ifdef _ENABLE_I_PROTECTOR  
  RYB_Module_init();
#endif  
#ifdef _E32_LORA_H  
  lora_setup();
  delay(500);
#endif  
#ifdef _ENABLE_ESP_NOW
  ESP_Now_setup();
  delay(100);
#endif
#ifdef _LORA_ESP_NOW_COMBO
   battery_fuel_setup();
#endif
#ifdef _APPL_LORA
  ic_74hc165_setup();
  niopixel_led_setup();
#endif  
    
  Timer[SLEEP_TIMER1].delayMillis = 5000; // 5 sec
/*
  Timer[GENERAL_PKT_REQUEST_TIMER].delayMillis = 20000; //20sec // for test
  Timer_activate(GENERAL_PKT_REQUEST_TIMER);
*/

delay(100);

#ifdef _LORA_ESP_NOW_COMBO
  now_request_data_pkt(GENERAL_PKT);
  now_request_data_pkt(GENERAL_PKT_2);
#endif

#ifdef _ENABLE_I_PROTECTOR
  now_send_pkt_without_request(GENERAL_PKT);
  now_send_pkt_without_request(GENERAL_PKT_2);
#endif

} //Application_Setup









void All_sleep()
{
  if(Timer[SLEEP_TIMER1].active == 0)
    Timer_activate(SLEEP_TIMER1);

  Appl_mit_DATA = "Sleep Activated in 5 sec...!";

}

void Timer_timeout_check()
{

  if(Timer[SLEEP_TIMER1].timeout == 1) // 5 sec timer
  {  
    Timer_deactivate(SLEEP_TIMER1);
    delay(1000);
    Serial.println("SLEEP Timer 1 Expired! Going to Sleep...!");
   // ESP.deepSleep(0); 
  } 
#ifdef _ENABLE_I_PROTECTOR
  else if(Timer[MOTOR_ON_DELAY_TIME_TIMER].timeout == 1) // 40 sec minimum timer
  { 
      Motor_Turn_ON();
    Timer_deactivate(MOTOR_ON_DELAY_TIME_TIMER);
  }

  else if(Timer[PERIODIC_REPLAY_TIMER].timeout == 1)
  { 
    //send_periodic_replay_pkt_as_reponce();
    now_send_pkt_without_request(GENERAL_PKT);
    Timer_deactivate(PERIODIC_REPLAY_TIMER);
  }
#endif

#ifdef _E32_LORA_H
  else if(Timer[LORA_SEND_RECEIVE_TIMER].timeout == 1) // 2 sec timer
  { 
    lora_mode_delay_flag = 1;
    Timer[LORA_SEND_RECEIVE_TIMER].timeout = 0;
  }

#endif
/*
  else if(Timer[GENERAL_PKT_REQUEST_TIMER].timeout == 1)
  {
    Serial.println();
    Serial.println("GENERAL_PKT_REQUEST_TIMER time out....!");
#ifdef _ESP_NOW_VAR_H
    now_request_data_pkt(STATUS_PKT);
#endif
#ifdef _E32_LORA_H
    lora_request_data_pkt(GENERAL_PKT);
#endif    

    test_var_fill();
    Timer[GENERAL_PKT_REQUEST_TIMER].timeout = 0;
  }
  */
}


#ifdef _ENABLE_GOOGLE_SHEET
void Update_IP_On_Google_Sheet()
{
  static int OneCall = 0; // it will execute one time in RST or power cycle
  if(OneCall == 0)
  {
     // String string_temperature =  String(tem); //float to string

     // String string_humidity =  String(hum, DEC); // int to string

    // String G_Data = "Action=AddESP&ESPName=" + BOARD_NAME + "&ESPNum=" + BOARD_NUMBER + "&ESPIP=" + WiFi.localIP().toString();
     String G_Data = "Action=AddESP&ESPName=" + BOARD_NAME + "&ESPNum=" + BOARD_NUMBER + "&ESPIP=" + MY_IP;
    sendDataToGoogleSheet(G_Data);
    OneCall = 1;
  }
}
#endif









void Application_loop()
{
  
  web_site_loop();

  Timer_timeout_check();
  Timer_loop(); // Millis_Timer.h

#ifdef _ENABLE_I_PROTECTOR
  RYB_Module_loop();
  motor_data_check_loop();
  motor_and_power_Monitor_loop(); // Motor_control.h
#endif

#ifdef _E32_LORA_H
  lora_loop();
#endif  
#ifdef _ENABLE_ESP_NOW
  ESP_now_loop();
#endif  
#ifdef _LORA_ESP_NOW_COMBO
  battery_fuel_loop(); 
#endif  
#ifdef _ENABLE_GOOGLE_SHEET
  Update_IP_On_Google_Sheet(); // only one time for power cycle
#endif
#ifdef _APPL_LORA
  niopixel_led_loop();
  ic_74hc165_loop();  // keep watching the push button:
  ic_74hc165_switch_loop();
  ic_74hc165_switch_monitor_loop();
#endif


} // Application_loop






char* f_s(float num) // convert float to char
{
  sprintf(n_s_buffer, "%s%f%s", " : ", num,"\n");
 return n_s_buffer;
}

char* n_s(int num) // convert int to char
{
  sprintf(n_s_buffer, "%s%d%s", " : ", num,"\n");
 return n_s_buffer;
}

String b_s(bool bit) // convert bit to cahr
{
  if(bit){ return " : ON\n";} else{ return " : OFF\n";}
}

String fa_s(bool bit) // convert bit to cahr
{
  if(bit){ return " : FAULT\n";} else{ return " : NO_FAULT\n";}
}

void V_A_Range()
{ 
  VARange = "";
  String a ="", b="";

  a=a+"Normal Voltage"+n_s(Voltage)+"Adj (+/-) Volts"+ n_s(Adj_Voltage)+"High Voltage"+n_s(High_Voltage)+"Low Voltage"+n_s(Low_Voltage);
  b=b+"Normal Load Current"+n_s(Current)+"Adj (+/-) Amps"+ n_s(Adj_Current)+"Over Load Current"+n_s(Over_Current)+"Dry Run Current"+n_s(Dry_Run_Current);
  VARange = a+b;
}

void general_data()
{
#ifndef _ENABLE_I_PROTECTOR
  general_pkt_req();
#endif

  String status = "" , R_fault = "" , Y_fault = "" , B_fault = "";
  String control_bit1 ="" , control_bit2 ="" , control_bit3 ="";
  String v = "" , a = "" , p = "", e = "",pf = "",f = "";

  status = "Motor_status"+b_s(Motor_ON_OFF)+"Auto_status"+b_s(AUTO)+"Power_status"+b_s(Power);
  R_fault = "R Dry_Run"+fa_s(R_Dry_Run_Fault)+"R Over_Load"+fa_s(R_Over_Load_Fault)+"R High_Voltage"+fa_s(R_High_Voltage_Fault)+"R Low_Voltage"+fa_s(R_Low_Voltage_Fault);
  Y_fault = "Y Dry_Run"+fa_s(Y_Dry_Run_Fault)+"Y Over_Load"+fa_s(Y_Over_Load_Fault)+"Y High_Voltage"+fa_s(Y_High_Voltage_Fault)+"Y Low_Voltage"+fa_s(Y_Low_Voltage_Fault);
  B_fault = "B Dry_Run"+fa_s(B_Dry_Run_Fault)+"B Over_Load"+fa_s(B_Over_Load_Fault)+"B High_Voltage"+fa_s(B_High_Voltage_Fault)+"B Low_Voltage"+fa_s(B_Low_Voltage_Fault);

  control_bit1 = "MOTOR_CONTROL_BIT"+b_s(MOTOR_CONTROL)+"FAULT_CONTROL_BIT"+b_s(FAULT_CONTROL)+"PZEM_CONTROL_BIT"+b_s(PZEM_ENABLE)+"PREVENTOR_CONTROL_BIT"+b_s(PREVENTER_ENABLE);
  control_bit2 = "VOLTAGE_UNBALANCE_CONTROL_BIT"+b_s(VOLTAGE_UNBALANCE)+"CURRENT_UNBALANCE_CONTROL_BIT"+b_s(CURRENT_UNBALANCE)+"HIGH_VOLTAGE_CONTROL_BIT"+b_s(OVER_VOLTAGE)+"LOW_VOLTAGE_CONTROL_BIT"+b_s(LOW_VOLTAGE);
  control_bit3 = "OVER_LOAD_CONTROL_BIT"+b_s(OVER_CURRENT)+"DRY_RUN_CONTROL_BIT"+b_s(DRY_RUN_CURRENT)+"PERIODIC_REPLY_CONTROL_BYTE"+n_s(PERIODIC_REPLY_ENABLE);
  V_A_Range();
  v = v + "R Volts"+n_s(R_voltage)+"Y Volts"+n_s(Y_voltage)+"B Volts"+n_s(B_voltage);
  a = a + "R Amps"+f_s(R_current)+"Y Amps"+f_s(Y_current)+"B Amps"+f_s(B_current);
  p = p + "R Power"+f_s(R_power)+"Y Power"+f_s(Y_power)+"B Power"+f_s(B_power);
  e = e + "R Energy"+f_s(R_energy)+"Y Energy"+f_s(Y_energy)+"B Energy"+f_s(B_energy);
  pf = pf + "R PF"+f_s(R_pf)+"Y PF"+f_s(Y_pf)+"B PF"+f_s(B_pf);
  f = f + "R Frequency"+f_s(R_frequency)+"Y Frequency"+f_s(Y_frequency)+"B Frequency"+f_s(B_frequency);

  Appl_mit_DATA = "MOTOR DATA\n----------\n"+status+R_fault+Y_fault+B_fault+control_bit1+control_bit2+control_bit3+VARange+v+a+p+e+f+pf;

#ifdef _BATTERY_FUEL_GAUGE_H
    Appl_mit_DATA = Appl_mit_DATA + "\nBattery Voltage"+f_s(battery_voltage)+"Battery SOC percent"+f_s(battery_soc);
#endif

}



void mit_Periodic_reply_time(String time)
{
  byte min = atoi(time.c_str());
  String mit_reply = "";
  if((min < 0) || (min > 255))
  {
    min = 2;
    mit_reply = "Periodic pkt reply delay Time must be 0 min to 255 min \nNote: 0 = Disabled!\n";
  }
  periodic_replay_control_byte(min);
  Appl_mit_DATA = mit_reply+"Periodic pkt reply delay Time set as"+n_s(PERIODIC_REPLY_ENABLE) + "min";
}

void mit_Motor_ON()
{
  String Motor = "";
  bool m = 0; 
  m = Motor_ON();
  if(m){Motor = "Motor will ON \n";} else{ Motor = "Motor will not turn ON \n";}
  Appl_mit_DATA = Motor+"Motor ON Delay Time"+n_s(MOTOR_ON_DELAY_TIME)+"Voltage Fault status"+fa_s(Voltage_Fault_flag)+"Motor Control bit"+b_s(MOTOR_CONTROL)+"Power Status"+b_s(Power);

}

void mit_Motor_ON_delay(String time)
{
  String mit_reply = "";
  byte sec = atoi(time.c_str());
  Serial.print("motor on delay time : ");
  Serial.print(time);Serial.print("  /  ");Serial.println(sec);
 if((sec < 40) || (sec > 255))
  {
    sec = 40;
    mit_reply = "Motor ON delay time must be more than 40 sec to 255 sec. So delay Time set as 40 sec \n";
  }
    motor_on_delay_time_set(sec);
  Appl_mit_DATA = mit_reply+"Motor ON delay Time set as"+n_s(MOTOR_ON_DELAY_TIME) + "sec";
}

void mit_Motor_OFF()
{
  bool status ;
  status = Motor_OFF();
  if(status) { Appl_mit_DATA = "Unable to turn OFF motor"; }
  else{ Appl_mit_DATA = "Moto turned OFF "; }
}

void mit_Manual_Current_Set(String A)
{
  Appl_mit_DATA = "";
  byte Amps = atoi(A.c_str());
  Manual_Current_Set(Amps);
  V_A_Range();
  Appl_mit_DATA = Appl_mit_DATA +"Normal Load set as"+n_s(Current) + "Apms\n"+VARange;
}

void mit_Manual_Voltage_Set(String V)
{
  Appl_mit_DATA = "";
  int Volts = atoi(V.c_str());
  Manual_Voltage_Set(Volts);
  V_A_Range();
  Appl_mit_DATA = Appl_mit_DATA+"Normal Voltage set as"+n_s(Voltage) + "Volts\n"+VARange;
}

void mit_Adj_Current_Set(String A)
{
  Appl_mit_DATA = "";
  byte Amps = atoi(A.c_str());
  Adj_Current_Set(Amps);
  V_A_Range();
  Appl_mit_DATA = Appl_mit_DATA +"Adj (+/-) Load set as"+n_s(Adj_Current) + "Apms\n"+VARange;
}

void mit_Adj_Voltage_Set(String V)
{
  Appl_mit_DATA = "";
  byte Volts = atoi(V.c_str());
  Adj_Voltage_Set(Volts);
  V_A_Range();
  Appl_mit_DATA = Appl_mit_DATA +"Adj (+/-) Voltage set as"+n_s(Adj_Voltage) + "Volts\n"+VARange;
}

#ifdef _BATTERY_FUEL_GAUGE_H
void Battery_status()
{
   Appl_mit_DATA = "";
   Appl_mit_DATA = Appl_mit_DATA+"Battery Voltage"+f_s(battery_voltage)+ "Battery SOC"+f_s(battery_soc);
   
   if(Battery_HW_Found == 0)
   {
     Appl_mit_DATA = Appl_mit_DATA + "\nWARNING : Battery Fuel Module is not working\n";
   }

   Serial.print("Battery_Voltage : "); Serial.println(battery_voltage);
   Serial.print("Battery_SOC : "); Serial.println(battery_soc);    
}
#endif

void mit_Hardware_Check()
{
  String Lora_HW = "";
  String Battery_HW = "";
#ifdef _E32_LORA_H
  if(Lora_HW_Found > 0) { Lora_HW = "LORA Module was Working Fine\n";}
  else { Lora_HW = "LORA Module was Not Working\n"; }
#endif
#ifdef _BATTERY_FUEL_GAUGE_H
  if(Battery_HW_Found > 0) { Battery_HW = "BATTERY Module was Working Fine\n";}
  else { Battery_HW = "BATTERY Module was Not Working\n"; }
#endif

  Appl_mit_DATA = Lora_HW + Battery_HW ;
}

void board_name_print()
{
  Appl_mit_DATA = Appl_mit_DATA + "\n\n BOARD NAME : "+BOARD_NAME+ "\n";
#ifndef _ENABLE_I_PROTECTOR
  if(send_status == 255 )
  {
    Appl_mit_DATA = Appl_mit_DATA + "\nWARNING : SEND Q was full So unable to send MSG. Please try again some time\n";
  }
#endif  
}

void mit_clear_send_msg_q()
{
#ifndef _ENABLE_I_PROTECTOR
  clear_send_msg_q();
#else
  clear_now_Q();
#endif
  Appl_mit_DATA = "Msg data Q was cleared successfully";
}

void mit_app_requist_process(AsyncWebServerRequest *web) // refer MIT_APP.h
{
  MIT_flag = 0;
  //int paramsNr = web->params(); // number of param

  if(web->params() == 0){return;}
  String request = web->getParam(0)->name(); // first param only // http://192.168.31.146/A?Sleep  // /A?Sleep=1  // /A?Sleep=1&l1on=2
  
  // Serial.print("Parm num : ");Serial.println(web->params());Serial.print("Request : ");Serial.println(request);

  if      ( request == "sleep" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); All_sleep(); } //   http://192.168.4.1/A?sleep
  else if ( request == "status" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); general_data(); } //   http://192.168.4.1/A?status



  else if ( request == "mon" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Motor_ON(); } //   http://192.168.4.1/A?mon
  else if ( request == "fmon" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); Forced_Motor_ON(); Appl_mit_DATA = "Motor Turned ON Forcefully";} ////   http://192.168.4.1/A?fmon
  else if ( request == "mondelay" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Motor_ON_delay(web->getParam(0)->value()); }
  else if ( request == "periodicreply" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Periodic_reply_time(web->getParam(0)->value()); } //   http://192.168.4.1/A?periodicreply=15
  else if ( request == "forcesetvolts" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Manual_Voltage_Set(web->getParam(0)->value()); }
  else if ( request == "forcesetamps" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Manual_Current_Set(web->getParam(0)->value()); }
  else if ( request == "adjamps" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Adj_Current_Set(web->getParam(0)->value()); }
  else if ( request == "adjvolts" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Adj_Voltage_Set(web->getParam(0)->value()); }

  else if ( request == "moff" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Motor_OFF(); } 

  else if ( request == "autoon" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); Motor_Auto_Set(1); Appl_mit_DATA = "Motor Automatic"+b_s(AUTO);}//index
  else if ( request == "autooff" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); Motor_Auto_Set(0); Appl_mit_DATA = "Motor Automatic"+b_s(AUTO);}
  else if ( request == "motor_control_bit_on" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); motor_control_bit(1); Appl_mit_DATA = "Motor Control bit"+b_s(MOTOR_CONTROL);}
  else if ( request == "motor_control_bit_off" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); motor_control_bit(0); Appl_mit_DATA = "Motor Control bit"+b_s(MOTOR_CONTROL);}
  else if ( request == "fault_control_bit_on" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); fault_control_bit(1); Appl_mit_DATA = "Fault Control bit"+b_s(FAULT_CONTROL);}//index 
  else if ( request == "fault_control_bit_off" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); fault_control_bit(0); Appl_mit_DATA = "Fault Control bit"+b_s(FAULT_CONTROL);}
  else if ( request == "prev_control_bit_off" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); preventer_control_bit(0); Appl_mit_DATA = "Preventer Control bit"+b_s(PREVENTER_ENABLE);}
  else if ( request == "prev_control_bit_on" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); preventer_control_bit(1); Appl_mit_DATA = "Preventer Control bit"+b_s(PREVENTER_ENABLE);}

  else if ( request == "HWcheck" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_Hardware_Check(); } 
  else if ( request == "clearq" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); mit_clear_send_msg_q(); } 

#ifdef _BATTERY_FUEL_GAUGE_H
  else if ( request == "battery" ) { MIT_flag = 2; if(DEBUG) Serial.println(request); Battery_status(); }
#endif

 board_name_print();


}



















#endif //_APPLICATION_FUNCTIONS_H
