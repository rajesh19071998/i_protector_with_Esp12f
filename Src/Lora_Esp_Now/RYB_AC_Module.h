#ifndef _RYB_AC_MODULE_H
#define _RYB_AC_MODULE_H

#include <PZEM004Tv30.h>
#include <SoftwareSerial.h>
#include "MOTOR_Control.h"
#include "MOTOR_var.h"

#define NUM_PZEMS 3
PZEM004Tv30 pzems[NUM_PZEMS];
SoftwareSerial pzemSWSerial(PZEM_RX_PIN, PZEM_TX_PIN);

static int DEBUG_AC_MODULES = 1;

void RYB_Readings_Print();
void RYB_EEPROM_Print();
void RYB_EEPROM_Write();

void RYB_Current_Fault_Clear();
void RYB_Voltage_Fault_Clear();

void R_Module()
{
  float Voltage = pzems[0].voltage();
  if(isnan(Voltage)){
    R_voltage = 0;
    R_current = 0;
    R_power = 0;
    R_energy = 0;
    R_frequency = 0;
    R_pf = 0;
  }
  else
  {
    R_voltage = Voltage;
    R_current = pzems[0].current();
    R_power = pzems[0].power();
    R_energy = pzems[0].energy();
    R_frequency = pzems[0].frequency();
    R_pf = pzems[0].pf();
  
  /*
    float num = 123.456; // like this convert convert value split 
    char str[20];
    sprintf(str, "%.2f", num);  // Converts float to string with 2 decimal places
    Serial.println(str);
 */
  
  } 
}


void Y_Module()
{
  float Voltage = pzems[1].voltage();
  if(isnan(Voltage)){
    Y_voltage = 0;
    Y_current = 0;
    Y_power = 0;
    Y_energy = 0;
    Y_frequency = 0;
    Y_pf = 0;
  }
  else
  {
    Y_voltage = Voltage;
    Y_current = pzems[1].current();
    Y_power = pzems[1].power();
    Y_energy = pzems[1].energy();
    Y_frequency = pzems[1].frequency();
    Y_pf = pzems[1].pf();
  } 
}

void B_Module()
{
  
  float Voltage = pzems[2].voltage();
  if(isnan(Voltage)){
    B_voltage = 0;
    B_current = 0;
    B_power = 0;
    B_energy = 0;
    B_frequency = 0;
    B_pf = 0;
  }
  else
  {
    B_voltage = Voltage;
    B_current = pzems[2].current();
    B_power = pzems[2].power();
    B_energy = pzems[2].energy();
    B_frequency = pzems[2].frequency();
    B_pf = pzems[2].pf();
  } 

}

void Read_RYB_modules()
{
  R_Module();
  Y_Module();
  B_Module();
}


void RYB_Current_Monitor()
{
  Read_RYB_modules(); // Read RYB Current Readings

  if( (Power == 1) && (Motor_ON_OFF == 1) ) // Power , MOtor must ON for current readings
  {

  if( OVER_CURRENT || CURRENT_UNBALANCE )
  {
    if(Over_Current < R_current){ R_Over_Load_Fault = FAULT; }
    if(Over_Current < Y_current){ Y_Over_Load_Fault = FAULT; }
    if(Over_Current < B_current){ B_Over_Load_Fault = FAULT; }
  }
  if( DRY_RUN_CURRENT || CURRENT_UNBALANCE )
  {
    if(Dry_Run_Current > R_current){ R_Dry_Run_Fault = FAULT; }
    if(Dry_Run_Current > Y_current){ Y_Dry_Run_Fault = FAULT; }
    if(Dry_Run_Current > B_current){ B_Dry_Run_Fault = FAULT; }
  }

  }
}

void RYB_Voltage_Monitor()
{

  Read_RYB_modules(); // Read RYB Current Readings

  if( Power == 1 )
  {

  if(OVER_VOLTAGE || VOLTAGE_UNBALANCE )
  {
    if(High_Voltage < R_voltage) { R_High_Voltage_Fault = FAULT; }
    if(High_Voltage < Y_voltage) { Y_High_Voltage_Fault = FAULT; }
    if(High_Voltage < B_voltage) { B_High_Voltage_Fault = FAULT; }
  }
  if(LOW_VOLTAGE || VOLTAGE_UNBALANCE)
  {
    if(Low_Voltage > R_voltage) { R_Low_Voltage_Fault = FAULT ; }
    if(Low_Voltage > Y_voltage) { Y_Low_Voltage_Fault = FAULT ; }
    if(Low_Voltage > B_voltage) { B_Low_Voltage_Fault = FAULT ; }
  }
  }
}



void RYB_Fault_Monitor()
{
  
  bool High_Volt_Fault = NO_FAULT;
  bool Low_Volt_Fault = NO_FAULT ;
  bool Over_Current_Fault = NO_FAULT;
  bool Dry_Run_Current_fault = NO_FAULT;

  RYB_Current_Fault_Clear();
  RYB_Voltage_Fault_Clear();

  RYB_Voltage_Monitor();

  if( ( R_High_Voltage_Fault || Y_High_Voltage_Fault) || B_High_Voltage_Fault ){
    High_Volt_Fault = FAULT ;
  }
  if( ( R_Low_Voltage_Fault || Y_Low_Voltage_Fault) || B_Low_Voltage_Fault ){
    Low_Volt_Fault = FAULT ;
  }

   RYB_Current_Monitor();

  if( ( R_Over_Load_Fault || Y_Over_Load_Fault) || B_Over_Load_Fault ){
    Over_Current_Fault = FAULT ;
  }

  if( ( R_Dry_Run_Fault || Y_Dry_Run_Fault) || B_Dry_Run_Fault ){
    Dry_Run_Current_fault = FAULT ;
  }


 if( High_Volt_Fault || Low_Volt_Fault )
 {
    Voltage_Fault_flag = FAULT ;
 }
 if(Over_Current_Fault || Dry_Run_Current_fault )
 {
    Current_Fault_flag = FAULT ;
 }

  if( (Power == 1) && (Motor_ON_OFF == 1) )
  {
    if((Current_Fault_flag) || (Voltage_Fault_flag))
    {
      if(FAULT_CONTROL == 1)
       {
          Motor_OFF();  // Fault present , Turn OFF MOTOR
       } 
    }
  }

}





void RYB_Current_Fault_Clear()
{
  Current_Fault_flag = NO_FAULT ;
  R_Over_Load_Fault = NO_FAULT ;
  Y_Over_Load_Fault = NO_FAULT ;
  B_Over_Load_Fault = NO_FAULT ;

  R_Dry_Run_Fault = NO_FAULT ;
  Y_Dry_Run_Fault = NO_FAULT ;
  B_Dry_Run_Fault = NO_FAULT ;
}

void RYB_Voltage_Fault_Clear()
{
  Voltage_Fault_flag = NO_FAULT;
  R_High_Voltage_Fault = NO_FAULT;
  Y_High_Voltage_Fault = NO_FAULT;
  B_High_Voltage_Fault = NO_FAULT;

  R_Low_Voltage_Fault = NO_FAULT;
  Y_Low_Voltage_Fault = NO_FAULT;
  B_Low_Voltage_Fault = NO_FAULT;
}


void Power_Check() // not working need to check RJV
 {
  byte power_status = 1;
  power_status = digitalRead(POWER_PIN); // power is 0 power came
  
   if(power_status) {Power = 0;} else {Power = 1;}

/*
  if(Power_old != Power)
  {
    if(Power == 1) //Power Came;
    {
      Serial.println("Power Came .............!");
      if(AUTO)
      {
        Motor_ON();
      }
      Power_old = Power;
    }

    else
    {
      Serial.println("Power Gone .............!");
      Motor_ON_OFF = 0; // power gone so motor was off 
      Power_old = Power;
    }
/*
    init_MOTOR_DATA();
    MOTOR_DATA.flag = 1; //sending without requst flag
    SIM_DATA.pkt   = MOTOR_STATUS_Reply; // in func it will send to motor reply var
    SIM_DATA.Data0 = POWER_STA;
    motor_Status_reply(); // ESP NOW send func
    Serial.println("Power STA pkt Sending...................!");
    // ESP NOW Send for POWER Status change
    */
 // }
 }
#ifdef _TESTING
void motor_check()
{
  if(Motor_ON_OFF_old != Motor_ON_OFF)
  {
    Motor_ON_OFF_old = Motor_ON_OFF;
    if(Motor_ON_OFF){Serial.println("MOTOR TURNED ON .......##");}
    else{Serial.println("MOTOR TURNED OFF .......##");}
  }
}
#endif


void RYB_Module_loop()
{
  Power_Check();
  Motor_Status();
  if(PZEM_ENABLE)
  {
    RYB_Fault_Monitor();
  }
  else
  {
    RYB_Current_Fault_Clear();
    RYB_Voltage_Fault_Clear();
  }

  if(PERIODIC_REPLY_ENABLE != PERIODIC_REPLY_ENABLE_old)
  {
    if(PERIODIC_REPLY_ENABLE){ Timer_activate(PERIODIC_REPLAY_TIMER); }
    else { Timer_deactivate(PERIODIC_REPLAY_TIMER); }
    PERIODIC_REPLY_ENABLE_old = PERIODIC_REPLY_ENABLE ;
  }
#ifdef _TESTING  // need remove
  motor_check();
#endif  
}



void RYB_EEPROM_Read()
{
  // values
  AUTO = EEPROM.read(AUTO_ADDR);
  Current = EEPROM.read(Current_ADDR);
  Adj_Current = EEPROM.read(Adj_Current_ADDR);
  Voltage = EEPROM.read(Voltage_ADDR);
  Adj_Voltage = EEPROM.read(Adj_Voltage_ADDR);
  FAULT_CONTROL = EEPROM.read(FAULT_CONTROL_ADDR);
  MOTOR_CONTROL = EEPROM.read(MOTOR_CONTROL_ADDR);
// flags
  DRY_RUN_CURRENT = EEPROM.read(DRY_RUN_ADDR);
  OVER_CURRENT = EEPROM.read(OVER_CURRENT_ADDR);
  LOW_VOLTAGE = EEPROM.read(LOW_VOLTAGE_ADDR);
  OVER_VOLTAGE = EEPROM.read(OVER_VOLTAGE_ADDR);
  CURRENT_UNBALANCE = EEPROM.read(CURRENT_UNBALANCE_ADDR);
  VOLTAGE_UNBALANCE = EEPROM.read(VOLTAGE_UNBALANCE_ADDR);

  PZEM_ENABLE = EEPROM.read(PZEM_ENABLE_ADDR);
  PREVENTER_ENABLE = EEPROM.read(PREVENTER_ENABLE_ADDR);
  MOTOR_ON_DELAY_TIME = EEPROM.read(MOTOR_ON_DELAY_TIME_ADDR);
  PERIODIC_REPLY_ENABLE = EEPROM.read(PERIODIC_REPLY_ENABLE_ADDR);

  update_V_A_range(); // dry run , loe current, high , low volt set

/*
  Over_Current = Current + Adj_Current;
  Dry_Run_Current = Current - Adj_Current; 
  High_Voltage = Voltage + Adj_Voltage ;
  Low_Voltage = Voltage - Adj_Voltage; 
*/

}

void RYB_Module_init()
{
  // For each PZEM, initialize it
    for(int i = 0; i < NUM_PZEMS; i++)
    {
       // Initialize the PZEMs with Software Serial
        pzems[i] = PZEM004Tv30(pzemSWSerial, 0x21 + i); // adress of PZEM 0x21 is R phase, 0x22 is Y phase , 0x23 is B phase
    }
    
  MOtor_Control_Pin_Setup();
  // RYB_EEPROM_Write();
  RYB_EEPROM_Read();

  Timer[MOTOR_ON_DELAY_TIME_TIMER].delayMillis = (MOTOR_ON_DELAY_TIME * 1000) ; // 40 * 1000 msec = 40 sec
  Timer[PERIODIC_REPLAY_TIMER].delayMillis = (PERIODIC_REPLY_ENABLE * 1000) * 60; // in minites 

#ifdef _TESTING
  RYB_EEPROM_Print();
#endif  
}

/* ========================================================================================================================================   */


void RYB_EEPROM_Write()
{
  // values
  EEPROM.write(AUTO_ADDR, 1);
  EEPROM.write(Current_ADDR, 10); // normal current
  EEPROM.write(Adj_Current_ADDR, 3); // +/- current for dry run and over current
  EEPROM.write(Voltage_ADDR , 240);
  EEPROM.write(Adj_Voltage_ADDR, 25);
  EEPROM.write(FAULT_CONTROL_ADDR, 1);
  EEPROM.write(MOTOR_CONTROL_ADDR, 1);
// flags
  EEPROM.write(DRY_RUN_ADDR, 1);
  EEPROM.write(OVER_CURRENT_ADDR, 1);
  EEPROM.write(LOW_VOLTAGE_ADDR, 1);
  EEPROM.write(OVER_VOLTAGE_ADDR, 1);
  EEPROM.write(CURRENT_UNBALANCE_ADDR, 1);
  EEPROM.write(VOLTAGE_UNBALANCE_ADDR, 1);
  EEPROM.write(PZEM_ENABLE_ADDR, 0);
  EEPROM.write(PREVENTER_ENABLE_ADDR, 0);

  //RYB_EEPROM_Read();
  RYB_EEPROM_Print();
}



void RYB_EEPROM_Print()
{

  Serial.print("AUTO :");Serial.println(AUTO );
  Serial.print("Current :");Serial.println(Current );
  Serial.print("Adj_Current :");Serial.println(Adj_Current );
  Serial.print("Voltage :");Serial.println( Voltage);
  Serial.print("Adj_Voltage :");Serial.println(Adj_Voltage );
  Serial.print("FAULT_CONTROL :");Serial.println(FAULT_CONTROL );
  Serial.print("MOTOR_CONTROL :");Serial.println(MOTOR_CONTROL );
  Serial.print("DRY_RUN_CURRENT :");Serial.println(DRY_RUN_CURRENT );
  Serial.print("OVER_CURRENT :");Serial.println(OVER_CURRENT );
  Serial.print("LOW_VOLTAGE :");Serial.println(LOW_VOLTAGE );
  Serial.print("OVER_VOLTAGE :");Serial.println(OVER_VOLTAGE );
  Serial.print("CURRENT_UNBALANCE :");Serial.println(CURRENT_UNBALANCE );
  Serial.print("VOLTAGE_UNBALANCE :");Serial.println(VOLTAGE_UNBALANCE );
  Serial.print("PZEM_ENABLE :");Serial.println(PZEM_ENABLE );
  Serial.print("PREVENTER_ENABLE :");Serial.println(PREVENTER_ENABLE );
  Serial.println("==================================================================================================================");

 Serial.print("Power status : ");
 Serial.println(Power);
}











/*************************  DEBUG_AC_MODULES Prints   **********************************************************************************/
void RYB_Readings_Print()
{
  if(DEBUG_AC_MODULES)
  {
   Serial.println("R Phase Readings .....................:"); 
  if (R_voltage != NAN) {
    Serial.print("R_voltage: ");
    Serial.print(R_voltage);
    Serial.println("V");
  } else {
    Serial.println("Error R Phase reading voltage");
  }
  if (R_current != NAN) {
    Serial.print("R_current: ");
    Serial.print(R_current);
    Serial.println("A");
  } else {
    Serial.println("Error R Phase reading current");
  }
  if (R_power != NAN) {
    Serial.print("R_power: ");
    Serial.print(R_power);
    Serial.println("W");
  } else {
    Serial.println("Error R Phase reading power");
  }
  if (R_energy != NAN) {
    Serial.print("R_energy: ");
    Serial.print(R_energy, 3);
    Serial.println("kWh");

  } else {
    Serial.println("Error R Phase reading energy");
  }
  if (R_frequency != NAN) {
    Serial.print("R_frequency: ");
    Serial.print(R_frequency, 1);
    Serial.println("Hz");
  } else {
    Serial.println("Error R Phase reading frequency");
  }
  if (R_pf != NAN) {
    Serial.print("R_pf: ");
    Serial.println(R_pf);
  } else {
    Serial.println("Error R Phase reading power factor");
  }
  Serial.println();

   Serial.println("Y Phase Readings .....................:"); 
  if (Y_voltage != NAN) {
    Serial.print("Y_voltage: ");
    Serial.print(Y_voltage);
    Serial.println("V");
  } else {
    Serial.println("Error Y Phase reading voltage");
  }
  if (Y_current != NAN) {
    Serial.print("Y_current: ");
    Serial.print(Y_current);
    Serial.println("A");
  } else {
    Serial.println("Error Y Phase reading current");
  }
  if (Y_power != NAN) {
    Serial.print("Y_power: ");
    Serial.print(Y_power);
    Serial.println("W");
  } else {
    Serial.println("Error Y Phase reading power");
  }
  if (Y_energy != NAN) {
    Serial.print("Y_energy: ");
    Serial.print(Y_energy, 3);
    Serial.println("kWh");

  } else {
    Serial.println("Error Y Phase reading energy");
  }
  if (Y_frequency != NAN) {
    Serial.print("Y_frequency: ");
    Serial.print(Y_frequency, 1);
    Serial.println("Hz");
  } else {
    Serial.println("Error Y Phase reading frequency");
  }
  if (Y_pf != NAN) {
    Serial.print("Y_pf: ");
    Serial.println(Y_pf);
  } else {
    Serial.println("Error Y Phase reading power factor");
  }
  Serial.println();

   Serial.println("B Phase Readings .....................:"); 
  if (B_voltage != NAN) {
    Serial.print("B_voltage: ");
    Serial.print(B_voltage);
    Serial.println("V");
  } else {
    Serial.println("Error B Phase reading voltage");
  }
  if (B_current != NAN) {
    Serial.print("B_current: ");
    Serial.print(B_current);
    Serial.println("A");
  } else {
    Serial.println("Error B Phase reading current");
  }
  if (B_power != NAN) {
    Serial.print("B_power: ");
    Serial.print(B_power);
    Serial.println("W");
  } else {
    Serial.println("Error B Phase reading power");
  }
  if (B_energy != NAN) {
    Serial.print("B_energy: ");
    Serial.print(B_energy, 3);
    Serial.println("kWh");

  } else {
    Serial.println("Error B Phase reading energy");
  }
  if (B_frequency != NAN) {
    Serial.print("B_frequency: ");
    Serial.print(B_frequency, 1);
    Serial.println("Hz");
  } else {
    Serial.println("Error B Phase reading frequency");
  }
  if (B_pf != NAN) {
    Serial.print("B_pf: ");
    Serial.println(B_pf);
  } else {
    Serial.println("Error B Phase reading power factor");
  }
  Serial.println();
 
 
}
}

#endif //_RYB_AC_MODULE_H
