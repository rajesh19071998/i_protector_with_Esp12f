#ifndef _MOTOR_CONTROL_H
#define _MOTOR_CONTROL_H

#include "MOTOR_var.h"
#include "data_pkt.h"

extern void Read_RYB_modules();

extern void now_send_pkt_without_request(byte pkt);

bool Motor_ON();


void MOtor_Control_Pin_Setup()
{
  pinMode(MOTOR_ON_PIN,OUTPUT);
  pinMode( MOTOR_OFF_PIN, OUTPUT);
  pinMode(POWER_PIN,INPUT_PULLUP);
  pinMode(PREVENTER_PIN,INPUT_PULLUP);

  digitalWrite(MOTOR_ON_PIN,LOW);
  digitalWrite(MOTOR_OFF_PIN,LOW);
}



void write_eeprom_memory(int addr , byte data)
{
 EEPROM.write(addr, data); 
 EEPROM.commit();
}


bool Motor_Status()
{

#ifndef _TESTING  // remove RJV  
  if(PREVENTER_ENABLE)
   {
     if(digitalRead(MOTOR_OFF_PIN) == 0)
      {
        Motor_ON_OFF = 1;
      }
     else
      {
        Motor_ON_OFF = 0;
      }
   }
 
   if(PZEM_ENABLE)
    {
      Read_RYB_modules(); // Read RYB Current Readings
      if((R_current > 1) && (Y_current > 1) && (B_current > 1))
      {
        Motor_ON_OFF = 1;
      }
     else
      {
        Motor_ON_OFF = 0;
      }
   }
#endif     // remove RJV

  return Motor_ON_OFF;
}


/********************************* BIT CONTROL **********************************/

bool Forced_Motor_ON()
{
  digitalWrite(MOTOR_OFF_PIN,LOW);
  digitalWrite(MOTOR_ON_PIN,HIGH);
  Motor_ON_OFF = 1;
  return Motor_ON_OFF;
}


void Motor_Turn_ON()
{
#ifdef _TESTING  // remove RJV  
   Forced_Motor_ON();
#endif

  Serial.println(" MOTOR_Turn_ON function called....!");
  if( (MOTOR_CONTROL == 1) && (Power == 1) )
  {
    if( Voltage_Fault_flag == NO_FAULT )
     {
        digitalWrite(MOTOR_OFF_PIN,LOW);
        digitalWrite(MOTOR_ON_PIN,HIGH);
        Motor_ON_OFF = 1;
     }
  }
}

bool Motor_ON()
{
  Serial.println(" MOTOR_ON function called....!");
  bool status = 0;
  Timer_activate(MOTOR_ON_DELAY_TIME_TIMER);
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
  Serial.println(" MOTOR_OFF function called....!");
  if(MOTOR_CONTROL == 1)
  {
    Timer_deactivate(MOTOR_ON_DELAY_TIME_TIMER);
    digitalWrite(MOTOR_ON_PIN,LOW);
    digitalWrite(MOTOR_OFF_PIN,HIGH);
  Motor_ON_OFF = 0;
  }
  return Motor_ON_OFF;
}

bool Motor_Auto_Set(bool op)
{
    AUTO = op;
    write_eeprom_memory(AUTO_ADDR, AUTO);
   return AUTO;
}

bool motor_control_bit(bool op)
{
  MOTOR_CONTROL = op;
  write_eeprom_memory(MOTOR_CONTROL_ADDR, MOTOR_CONTROL);
   return MOTOR_CONTROL;
}

bool fault_control_bit(bool op) // need to remove
{
  FAULT_CONTROL = op;
  write_eeprom_memory(FAULT_CONTROL_ADDR, FAULT_CONTROL);
   return FAULT_CONTROL;
  
}

bool preventer_control_bit(bool bit)
{
  PREVENTER_ENABLE = bit;
  write_eeprom_memory(PREVENTER_ENABLE_ADDR, PREVENTER_ENABLE);
   return PREVENTER_ENABLE;
}


bool voltage_unbalance_control_bit(bool op)
{
  write_eeprom_memory(VOLTAGE_UNBALANCE_ADDR, op);
   VOLTAGE_UNBALANCE = op;
   return VOLTAGE_UNBALANCE;
}

bool current_unbalance_control_bit(bool op)
{
  write_eeprom_memory(CURRENT_UNBALANCE_ADDR, op);
   CURRENT_UNBALANCE = op;
   return CURRENT_UNBALANCE;
}

bool over_voltage_control_bit(bool op)
{
  write_eeprom_memory(OVER_VOLTAGE_ADDR, op);
   OVER_VOLTAGE = op;
   return OVER_VOLTAGE;
}

bool low_voltage_control_bit(bool op)
{
  write_eeprom_memory(LOW_VOLTAGE_ADDR, op);
   LOW_VOLTAGE = op;
   return LOW_VOLTAGE;
}

bool over_current_control_bit(bool op)
{
  write_eeprom_memory(OVER_CURRENT_ADDR, op);
   OVER_CURRENT = op;
   return OVER_CURRENT;
}

bool dry_run_control_bit(bool op)
{
  write_eeprom_memory(DRY_RUN_ADDR, op);
   DRY_RUN_CURRENT = op;
   return DRY_RUN_CURRENT; // need to check DRY_RUN_CURRENT_CONTROL
}

/********************************* BYTE Control ********************************************/

byte periodic_replay_control_byte(byte min) // 0 Disabled
{
  PERIODIC_REPLY_ENABLE = min;
  Timer[PERIODIC_REPLAY_TIMER].delayMillis = (PERIODIC_REPLY_ENABLE * 1000) * 60; // in minites
  write_eeprom_memory(PERIODIC_REPLY_ENABLE_ADDR, PERIODIC_REPLY_ENABLE);
  return PERIODIC_REPLY_ENABLE;
}

void update_V_A_range()
{
  Over_Current = Current + Adj_Current;
  Dry_Run_Current = Current - Adj_Current; 
  High_Voltage = Voltage + Adj_Voltage ;
  Low_Voltage = Voltage - Adj_Voltage; 
}

byte Manual_Current_Set(byte amp)
{
  Current = amp;
  write_eeprom_memory(Current_ADDR, Current);
  update_V_A_range();
  return Current;
}


byte Current_Set()
{
  byte Amps = INVALID_DATA ;
if( ( (PZEM_ENABLE == 1) && (Motor_ON_OFF == 1) ) && ( Power == 1 ) )
  {
  Read_RYB_modules();
  Current = (int)R_current;
  if(Current < (int)Y_current)
   Current = (int)Y_current;
  if(Current < (int)B_current)
   Current = (int)B_current;
  write_eeprom_memory(Current_ADDR, Current);
  Amps = (byte)Current;
  }
  update_V_A_range();
  return Amps ;
}

byte Adj_Current_Set(byte Amps)
{
    Adj_Current = Amps;
    write_eeprom_memory(Adj_Current_ADDR, Adj_Current);
    update_V_A_range();
  return Adj_Current;
}

byte Manual_Voltage_Set(int volt)
{
  Voltage = volt;
  write_eeprom_memory(Voltage_ADDR, Voltage);
  update_V_A_range();
  return Voltage;
}

int Voltage_Set()
{
  byte Volts = INVALID_DATA ;
  if( ( (PZEM_ENABLE == 1) && (Motor_ON_OFF == 1) ) && ( Power == 1 ) )
  {
  Read_RYB_modules();
  Voltage = R_voltage;
  if(Voltage < Y_voltage)
   Voltage = Y_voltage;
  if(Voltage < B_voltage)
   Voltage = B_voltage;
  write_eeprom_memory(Voltage_ADDR, Voltage);
  Volts = Voltage;
  }
  update_V_A_range();
  return Volts ;
}

byte Adj_Voltage_Set(int v)
{
    Adj_Voltage = v;
    write_eeprom_memory(Adj_Voltage_ADDR, Adj_Voltage);
    update_V_A_range();
  return Adj_Voltage;
}

byte motor_on_delay_time_set(byte sec)
{
  MOTOR_ON_DELAY_TIME = sec;
  Timer[MOTOR_ON_DELAY_TIME_TIMER].delayMillis = (MOTOR_ON_DELAY_TIME * 1000) ; // 40 * 1000 msec = 40 sec
  write_eeprom_memory(MOTOR_ON_DELAY_TIME_ADDR, MOTOR_ON_DELAY_TIME);
  return MOTOR_ON_DELAY_TIME;
}

/******************************************************************************************************************/













void Automatic_and_Power_status_Monitor()
{
  if(Power_old != Power)
  {
    if(Power == 1) //Power Came;
    {
      Serial.println("Power Came .............!");
      if(AUTO)
      {
        Motor_ON();
        AUTO_old = AUTO ;
      }
    }
    Power_old = Power;
    now_send_pkt_without_request(GENERAL_PKT); // send auto and power satus
  }

  if( AUTO_old != AUTO )
  {
    if(AUTO)
    {
      Motor_ON();
    }
    AUTO_old = AUTO ;
  }

}

void motor_status_monitor()
{
  if( Motor_ON_OFF_old != Motor_ON_OFF )
  {
    now_send_pkt_without_request(GENERAL_PKT); // send motor status
    Motor_ON_OFF_old = Motor_ON_OFF ;
  }

}

void fault_status_monitor()
{

  if( Current_Fault_flag_old != Current_Fault_flag ) 
  {
    now_send_pkt_without_request(GENERAL_PKT); // send current fault status
    Current_Fault_flag_old = Current_Fault_flag ;
  }

  if( Voltage_Fault_flag_old != Voltage_Fault_flag )
  {
    now_send_pkt_without_request(GENERAL_PKT); // send voltage fault status
    Voltage_Fault_flag_old = Voltage_Fault_flag ;
  }

}


void motor_and_power_Monitor_loop()
{
  Automatic_and_Power_status_Monitor();
  motor_status_monitor();
  fault_status_monitor();

}

#endif //_MOTOR_CONTROL_H
