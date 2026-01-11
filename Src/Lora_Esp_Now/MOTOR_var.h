#ifndef _MOTOR_VAR_H
#define _MOTOR_VAR_H
// in Arduino NANO
// byte 8 bit -> 255
// int 16 bit -> 65535
//float 32 bit 


//fault macros
#define NO_FAULT 0
#define FAULT 1

#if 0
#define OVER_CURRENT_FAULT 1
#define DRY_RUN_FAULT 2

#define OVER_VOLTAGE_FAULT 1
#define LOW_VOLTAGE_FAULT 2

// current fault flags
#define R_Y_B_NO_CURRENT_FAULT_FLAG 0
#define R_CURRENT_FAULT_FLAG 1
#define Y_CURRENT_FAULT_FLAG 2
#define B_CURRENT_FAULT_FLAG 3
#define R_Y_CURRENT_FAULT_FLAG 4
#define Y_B_CURRENT_FAULT_FLAG 5
#define R_B_CURRENT_FAULT_FLAG 6
#define R_Y_B_CURRENT_FAULT_FLAG 7

// voltage fault flags
#define R_Y_B_NO_VOLTAGE_FAULT_FLAG 0
#define R_VOLTAGE_FAULT_FLAG 1
#define Y_VOLTAGE_FAULT_FLAG 2
#define B_VOLTAGE_FAULT_FLAG 3
#define R_Y_VOLTAGE_FAULT_FLAG 4
#define Y_B_VOLTAGE_FAULT_FLAG 5
#define R_B_VOLTAGE_FAULT_FLAG 6
#define R_Y_B_VOLTAGE_FAULT_FLAG 7

#endif

//EEPROM ADDR

#define AUTO_ADDR 0
#define Current_ADDR 4
#define Adj_Current_ADDR 8 
#define Voltage_ADDR  12
#define Adj_Voltage_ADDR 16
#define FAULT_CONTROL_ADDR 20
#define MOTOR_CONTROL_ADDR 24
#define DRY_RUN_ADDR 28
#define OVER_CURRENT_ADDR 32
#define LOW_VOLTAGE_ADDR 36
#define OVER_VOLTAGE_ADDR 40
#define CURRENT_UNBALANCE_ADDR 44
#define VOLTAGE_UNBALANCE_ADDR 48
#define PZEM_ENABLE_ADDR 52  // Enable and disable PZEM module for motor status
#define PREVENTER_ENABLE_ADDR 56 // Enable and disable Preventer for motor status
#define PERIODIC_REPLY_ENABLE_ADDR 60 // for continues status replay
#define MOTOR_ON_DELAY_TIME_ADDR 64


float R_voltage = 0,  R_power = 0, R_energy = 0, R_frequency = 0, R_pf = 0;
float Y_voltage = 0,  Y_power = 0, Y_energy = 0, Y_frequency = 0, Y_pf = 0;
float B_voltage = 0,  B_power = 0, B_energy = 0, B_frequency = 0, B_pf = 0;

float R_current = 0, Y_current = 0, B_current = 0;

int Current = 0, Adj_Current = 0;
int Voltage = 0, Adj_Voltage = 0;

int Over_Current = 0, Dry_Run_Current = 0, High_Voltage = 0, Low_Voltage = 0;    // it is setted in RYB_EEPROM_Read() function

  bool R_Over_Load_Fault = NO_FAULT ;
  bool Y_Over_Load_Fault = NO_FAULT ;
  bool B_Over_Load_Fault = NO_FAULT ;

  bool R_Dry_Run_Fault = NO_FAULT ;
  bool Y_Dry_Run_Fault = NO_FAULT ;
  bool B_Dry_Run_Fault = NO_FAULT ;

 bool R_High_Voltage_Fault = NO_FAULT;
 bool Y_High_Voltage_Fault = NO_FAULT;
 bool B_High_Voltage_Fault = NO_FAULT;

 bool R_Low_Voltage_Fault = NO_FAULT;
 bool Y_Low_Voltage_Fault = NO_FAULT;
 bool B_Low_Voltage_Fault = NO_FAULT;

bool Current_Fault_flag = 0, Voltage_Fault_flag = 0;

bool Motor_ON_OFF = 0; // 1 = ON , 0 = OFF
bool AUTO = 0 , DRY_RUN_CURRENT = 0 , OVER_CURRENT = 0 , LOW_VOLTAGE = 0 , OVER_VOLTAGE = 0 , CURRENT_UNBALANCE = 0 , VOLTAGE_UNBALANCE = 0;
bool FAULT_CONTROL = 0, MOTOR_CONTROL = 0;
bool  PZEM_ENABLE = 0, PREVENTER_ENABLE = 0;
bool Power = 0;
byte PERIODIC_REPLY_ENABLE = 1 , PERIODIC_REPLY_ENABLE_old = 0 ; // in mins
byte MOTOR_ON_DELAY_TIME = 40; // default 40 sec
//bool motor_on_delay_timer_flag = 0;



// flags
bool AUTO_old = 0, Power_old = 0, Motor_ON_OFF_old = 0 , Current_Fault_flag_old = 0 , Voltage_Fault_flag_old = 0; 



// extra data points

byte battery_charge = 0;
bool R_Voltage_Fault_bit = 0, Y_Voltage_Fault_bit = 0, B_Voltage_Fault_bit = 0;
bool R_Current_Fault_bit = 0, Y_Current_Fault_bit = 0, B_Current_Fault_bit = 0;



// battery fuel gauge file

float battery_voltage = 0 , battery_soc = 0;

//Hardware check
int Lora_HW_Found = 0; //if it is 2 then Lora Module was working. 0 is not working
int Battery_HW_Found = 0; //if it is 2 then Battery Module was working. 0 is not working

#ifdef _ENABLE_I_PROTECTOR
  byte send_status = 0 ; // success , becasuse it will use MOTOR_Control.h file directly 
#else
  byte send_status = 255 ;  // used in MOTOR_Data_pkt_request.h ; 255 faild to add send msg que , 0 success
#endif

void test_var_fill()
{
   Motor_ON_OFF = random(2);
   AUTO = random(2);
   Power = random(2);
   FAULT_CONTROL = random(2);
   PREVENTER_ENABLE = random(2);

  R_Voltage_Fault_bit = random(2);
  Y_Voltage_Fault_bit = random(2);
  B_Voltage_Fault_bit = random(2);
  R_Current_Fault_bit = random(2);
  Y_Current_Fault_bit = random(2);
  B_Current_Fault_bit = random(2);

  battery_charge = random(101);
  R_voltage = random(300 , 450);
  Y_voltage = random(300 , 450);
  B_voltage = random(300 , 450);

  R_current = random(50); 
  Y_current = random(50);  
  B_current = random(50);  

}

#endif //_MOTOR_VAR_H