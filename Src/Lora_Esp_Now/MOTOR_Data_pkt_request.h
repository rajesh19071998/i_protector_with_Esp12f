#ifndef _MOTOR_DATA_PKT_REQUEST_H
#define _MOTOR_DATA_PKT_REQUEST_H

#include "MOTOR_var.h"
#include "data_pkt.h"

MSG_DATA S_Motor;

byte send_motor_request()
{
  S_Motor.pkt_status = 0; // request and message

#ifdef _LORA_ESP_NOW_COMBO
 S_Motor.dest_addr = ESP_NOW_DEST_BOARD_NUM ;
 send_status = add_now_data_q(S_Motor); //255 failed , 0 success
#endif

#ifdef _APPL_LORA // APPL_LORA
 S_Motor.dest_addr = LORA_DEST_BOARD_NUM ;
 send_status = add_lora_data_q(S_Motor); //255 failed , 0 success
#endif


return send_status;
}

/********************************* BIT CONTROL **********************************/

bool Forced_Motor_ON()
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = MOTOR_ON_OFF_PKT;
  S_Motor.data[0] = MOTOR_CONTROL_FORCE_ON ;
  send_status = send_motor_request();
  Motor_ON_OFF = 1;
  return Motor_ON_OFF;
}



bool Motor_ON()
{
  bool status = 0;
  clear_pkt(&S_Motor);
  S_Motor.pkt = MOTOR_ON_OFF_PKT;
  S_Motor.data[0] = MOTOR_CONTROL_ON ;
  send_status = send_motor_request();

  if( (MOTOR_CONTROL == 1) && (Power == 1) )
  {
    if( Voltage_Fault_flag == NO_FAULT )
     {
      status = 1;
     }
  }
  return status;
}

bool Motor_OFF()
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = MOTOR_ON_OFF_PKT;
  S_Motor.data[0] = MOTOR_CONTROL_OFF ;
  send_status = send_motor_request();
  return Motor_ON_OFF;
}

bool Motor_Auto_Set(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = AUTO_ON_OFF_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return AUTO;
}

bool motor_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = MOTOR_CONTROL_BIT_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return MOTOR_CONTROL;
}

bool fault_control_bit(bool op) // need to remove
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = FAULT_CONTROL_ENABLE_DIASBLE_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return FAULT_CONTROL;
  
}


bool preventer_control_bit(bool bit)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = PREVENTOR_ENABLE_DISABLE_PKT;
  S_Motor.data[0] = bit ;
  send_status = send_motor_request();
   return PREVENTER_ENABLE;
}


bool voltage_unbalance_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = VOLTAGE_UNBALENCE_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return VOLTAGE_UNBALANCE;
}

bool current_unbalance_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = CURRENT_UNBALENCE_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return CURRENT_UNBALANCE;
}

bool over_voltage_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = OVER_VOLTAGE_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return OVER_VOLTAGE;
}

bool low_voltage_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = UNDER_VOLTAGE_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return LOW_VOLTAGE;
}

bool over_current_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = OVER_CURRENT_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return OVER_CURRENT;
}

bool dry_run_control_bit(bool op)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = DRY_RUN_CONTROL_PKT;
  S_Motor.data[0] = op ;
  send_status = send_motor_request();
   return DRY_RUN_CURRENT; // need to check DRY_RUN_CURRENT_CONTROL
}

/********************************* BYTE Control ********************************************/

byte periodic_replay_control_byte(byte min) // 0 Disabled
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = PERIODIC_REPLAY_ENABLE_DISABE_PKT;
  S_Motor.data[0] = min ;
  send_status = send_motor_request();
  return PERIODIC_REPLY_ENABLE;
}

byte Manual_Current_Set(byte amp) // need to implement
{

  return Current;
}


byte Current_Set()
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = LOAD_SET_PKT;
  //S_Motor.data[0] = min ;
  send_status = send_motor_request();
  return Current ;
}

byte Adj_Current_Set(byte Amps)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = ADJ_CURRENT_SET_PKT;
  S_Motor.data[0] = Amps ;
  send_status = send_motor_request();
  return Adj_Current;
}

byte Manual_Voltage_Set(int volt) // need to implement
{
  return Voltage;
}

int Voltage_Set()
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = VOLTAGE_SET_PKT;
  //S_Motor.data[0] = Amps ;
  send_status = send_motor_request(); 
  return Voltage;
}

byte Adj_Voltage_Set(int v)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = ADJ_VOLTAGE_SET_PKT;
  S_Motor.data[0] = (byte)v ;
  send_status = send_motor_request(); 
  return Adj_Voltage;
}

byte motor_on_delay_time_set(byte sec)
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = MOTOR_ON_DELAY_SET_PKT;
  S_Motor.data[0] = sec ;
  send_status = send_motor_request();  
  return MOTOR_ON_DELAY_TIME;
}


//---------------------------------------------------------

void general_pkt_req()
{
  clear_pkt(&S_Motor);
  S_Motor.pkt = GENERAL_PKT;
  send_status = send_motor_request(); // return value 255 failed , 0 success
  delay(5);
  clear_pkt(&S_Motor);
  S_Motor.pkt = GENERAL_PKT_2;
  send_status = send_motor_request(); // return value 255 failed , 0 success

  return;
}

void clear_send_msg_q()
{
  send_status = 0 ; // success
#ifdef _LORA_ESP_NOW_COMBO
 clear_now_Q();
 clear_lora_Q();
#endif

#ifdef _APPL_LORA // APPL_LORA
 clear_lora_Q();
#endif

}

















#endif //_MOTOR_DATA_PKT_REQUEST_H
