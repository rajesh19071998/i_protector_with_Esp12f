#ifndef _DATA_PACKET_H
#define _DATA_PACKET_H

#include "data_pkt_var.h"
#ifdef _ENABLE_I_PROTECTOR
  #include "RYB_AC_Module.h"
#else
  #include "MOTOR_var.h"  
#endif

#include"Application_data.h"



bool bit_info(byte data, byte bitPosition) {
    bool bit; 
    if (data & (1 << bitPosition)) {
        bit = 1;
    } else {
        bit = 0;
    }

    return bit;
}

byte set_bit(byte data , byte bit_position)
{
  byte result = 0;
  result = data | (1 << bit_position);
  return result; 
}

byte clear_bit(byte data , byte bit_position)
{
  byte result = 0;
  result = data & ~(1 << bit_position);
  return result; 
}



void clear_pkt(MSG_DATA *S_data)
{
  S_data->dest_addr = 0;
  S_data->pkt_status = 0;

  for(byte i = 0; i < LORA_MAX_DATA_LEN ; i++)
   {
     S_data->data[i] = 0;
   }
}


byte extract_float(float data)
{
  byte result = 0;
  byte index = 0;
  char num[2]={0};
  String s = (String)data;
  for(index = 0; index < 6; index++)
  {
    if(s[index]=='.')
    {
      break;
    }
  }

  for(byte i = index; i<(2+index);i++)
  {
    num[i-index] = s[index];
  }
  result = (byte)atoi(num);

return result;
}


byte process_bit(byte data , byte bit_pos , bool status)
{
  byte result = 0;
  if(status)
  {
    result = set_bit(data,bit_pos);
  }
  else
  {
   result = clear_bit(data,bit_pos);
  }
  return result;
}




void fill_general_pkt_data(MSG_DATA *S_data)
{
  byte data0 = 0;
  byte data1 = 0;
  byte data2 = 0;
  byte data3 = 0;
  
  data0 = process_bit(data0 , MOTOR_STATUS_BIT , Motor_ON_OFF); // 0
  data0 = process_bit(data0 , AUTO_STATUS_BIT , AUTO);
  data0 = process_bit(data0 , POWER_STATUS_BIT , Power);

  data1 = process_bit(data1 , R_DRY_RUN_STATUS_BIT , R_Dry_Run_Fault);
  data1 = process_bit(data1 , R_OVER_LOAD_STATUS_BIT , R_Over_Load_Fault);
  data1 = process_bit(data1 , R_HIGH_VOLT_STATUS_BIT , R_High_Voltage_Fault);
  data1 = process_bit(data1 , R_LOW_VOLT_STATUS_BIT , R_Low_Voltage_Fault);
  data1 = process_bit(data1 , Y_DRY_RUN_STATUS_BIT , Y_Dry_Run_Fault);
  data1 = process_bit(data1 , Y_OVER_LOAD_STATUS_BIT , Y_Over_Load_Fault);
  data1 = process_bit(data1 , Y_HIGH_VOLT_STATUS_BIT , Y_High_Voltage_Fault);
  data1 = process_bit(data1 , Y_LOW_VOLT_STATUS_BIT , Y_Low_Voltage_Fault);

  data2 = process_bit(data2 , B_DRY_RUN_STATUS_BIT , B_Dry_Run_Fault);
  data2 = process_bit(data2 , B_OVER_LOAD_STATUS_BIT , B_Over_Load_Fault);
  data2 = process_bit(data2 , B_HIGH_VOLT_STATUS_BIT , B_High_Voltage_Fault);
  data2 = process_bit(data2 , B_LOW_VOLT_STATUS_BIT , B_Low_Voltage_Fault);
  data2 = process_bit(data2 , MOTOR_CONTROL_BIT , MOTOR_CONTROL);
  data2 = process_bit(data2 , FAULT_CONTROL_BIT , FAULT_CONTROL);
  data2 = process_bit(data2 , PZEM_CONTROL_BIT , PZEM_ENABLE);

  data3 = process_bit(data3 , PREVENTOR_CONTROL_BIT , PREVENTER_ENABLE);
  if(PERIODIC_REPLY_ENABLE){data3 = process_bit(data3 , PERIODIC_REPLY_CONTROL_BIT , 1 ); }
  else {data3 = process_bit(data3 , PERIODIC_REPLY_CONTROL_BIT , 0 );}
  data3 = process_bit(data3 , VOLTAGE_UNBALANCE_CONTROL_BIT , VOLTAGE_UNBALANCE);
  data3 = process_bit(data3 , CURRENT_UNBALANCE_CONTROL_BIT , CURRENT_UNBALANCE);
  data3 = process_bit(data3 , HIGH_VOLTAGE_CONTROL_BIT , OVER_VOLTAGE);
  data3 = process_bit(data3 , LOW_VOLTAGE_CONTROL_BIT , LOW_VOLTAGE);
  data3 = process_bit(data3 , OVER_LOAD_CONTROL_BIT , OVER_CURRENT);
  data3 = process_bit(data3 , DRY_RUN_CONTROL_BIT , DRY_RUN_CURRENT);

  S_data->data[0] = data0;
  S_data->data[1] = data1;
  S_data->data[2] = data2;
  S_data->data[3] = data3;
  S_data->data[4] = battery_charge;
  
  S_data->data[5] = (byte)R_voltage/2 ;
  S_data->data[6] = (byte)Y_voltage/2 ;
  S_data->data[7] = (byte)B_voltage/2 ;
  S_data->data[8] = (byte)R_current; 
  S_data->data[9] = (byte)Y_current; 
  S_data->data[10] = (byte)B_current; 

// S_data->data[14] = 
}

void fill_general_pkt_2_data(MSG_DATA *S_data)
{

  S_data->data[0] = Voltage/2;
  S_data->data[1] = Adj_Voltage ;
  S_data->data[2] = High_Voltage/2;
  S_data->data[3] = Low_Voltage/2;
  S_data->data[4] = Current;
  S_data->data[5] = Adj_Current;  
  S_data->data[6] = Over_Current;
  S_data->data[7] = Dry_Run_Current;
  S_data->data[8] = PERIODIC_REPLY_ENABLE;
  S_data->data[9] = MOTOR_ON_DELAY_TIME ;
  
  //S_data->data[14] =  
  
}



void process_reveived_msg_data(MSG_DATA R_data, MSG_DATA *S_data)  // it will fill data for lora and esp now
{

  if(bit_info(R_data.pkt_status, REQUEST_RESPONCE_BIT) == 0) //Request
  {
    byte pkt = R_data.pkt;
    clear_pkt(S_data);
    S_data->pkt = pkt;
    S_data->pkt_status = set_bit(0, REQUEST_RESPONCE_BIT); // Responce ; here 0 is data ; now REQUEST_RESPONCE_BIT = 1
   // S_data->pkt_status = clear_bit(0, MSG_ACK_BIT); // msg
    S_data->data[0] = INVALID_DATA ; // 255
   

   switch(pkt)
   {
    case GENERAL_PKT   : fill_general_pkt_data(S_data); break;
    case GENERAL_PKT_2 : fill_general_pkt_2_data(S_data); break;



#ifdef _ENABLE_I_PROTECTOR
    default : control_and_appliction_pkt_process(R_data, S_data); break; // Application_data.h
#endif    

   }
  
  /*


   if(R_data.pkt == GENERAL_PKT)
   {
    Serial.println("Filling General data...!");
     fill_general_pkt_data(S_data);
   }

   else if(R_data.pkt == STATUS_PKT) // for test
   {
    Serial.println("Filling Status data...!");
     fill_general_pkt_data(S_data);
     S_data->pkt = STATUS_PKT;
   }

*/


  }
 

}


void store_general_pkt(MSG_DATA R_data)
{
  
  Motor_ON_OFF = bit_info(R_data.data[0], MOTOR_STATUS_BIT);
  AUTO = bit_info(R_data.data[0], AUTO_STATUS_BIT);
  Power = bit_info(R_data.data[0], POWER_STATUS_BIT);

  R_Dry_Run_Fault = bit_info(R_data.data[1], R_DRY_RUN_STATUS_BIT);
  R_Over_Load_Fault = bit_info(R_data.data[1], R_OVER_LOAD_STATUS_BIT);
  R_High_Voltage_Fault = bit_info(R_data.data[1], R_HIGH_VOLT_STATUS_BIT);
  R_Low_Voltage_Fault = bit_info(R_data.data[1], R_LOW_VOLT_STATUS_BIT);
  Y_Dry_Run_Fault = bit_info(R_data.data[1], Y_DRY_RUN_STATUS_BIT);
  Y_Over_Load_Fault = bit_info(R_data.data[1], Y_OVER_LOAD_STATUS_BIT);
  Y_High_Voltage_Fault = bit_info(R_data.data[1], Y_HIGH_VOLT_STATUS_BIT);
  Y_Low_Voltage_Fault = bit_info(R_data.data[1], Y_LOW_VOLT_STATUS_BIT);

  B_Dry_Run_Fault = bit_info(R_data.data[2], B_DRY_RUN_STATUS_BIT);
  B_Over_Load_Fault = bit_info(R_data.data[2], B_OVER_LOAD_STATUS_BIT);
  B_High_Voltage_Fault = bit_info(R_data.data[2], B_HIGH_VOLT_STATUS_BIT);
  B_Low_Voltage_Fault = bit_info(R_data.data[2], B_LOW_VOLT_STATUS_BIT);
  MOTOR_CONTROL = bit_info(R_data.data[2], MOTOR_CONTROL_BIT);
  FAULT_CONTROL = bit_info(R_data.data[2], FAULT_CONTROL_BIT);
  PZEM_ENABLE = bit_info(R_data.data[2], PZEM_CONTROL_BIT);

  PREVENTER_ENABLE = bit_info(R_data.data[3], PREVENTOR_CONTROL_BIT);
  //PERIODIC_REPLY_ENABLE = bit_info(R_data.data[3], PERIODIC_REPLY_CONTROL_BIT);
  VOLTAGE_UNBALANCE = bit_info(R_data.data[3], VOLTAGE_UNBALANCE_CONTROL_BIT);
  CURRENT_UNBALANCE = bit_info(R_data.data[3], CURRENT_UNBALANCE_CONTROL_BIT);
  OVER_VOLTAGE = bit_info(R_data.data[3], HIGH_VOLTAGE_CONTROL_BIT);
  LOW_VOLTAGE = bit_info(R_data.data[3], LOW_VOLTAGE_CONTROL_BIT);
  OVER_CURRENT = bit_info(R_data.data[3], OVER_LOAD_CONTROL_BIT);
  DRY_RUN_CURRENT = bit_info(R_data.data[3], DRY_RUN_CONTROL_BIT);


  battery_charge = R_data.data[4] ;
  R_voltage = R_data.data[5] * 2 ; //R volt
  Y_voltage = R_data.data[6] * 2 ; //Y
  B_voltage = R_data.data[7] * 2 ; //B
  R_current = R_data.data[8] ; 
  Y_current = R_data.data[9] ; 
  B_current = R_data.data[10] ; 


}

void store_general_pkt_2(MSG_DATA R_data)
{

  Voltage           = R_data.data[0] * 2;
  Adj_Voltage       = R_data.data[1] ;
  High_Voltage      = R_data.data[2] * 2;
  Low_Voltage       = R_data.data[3] * 2;
  Current           = R_data.data[4] ;
  Adj_Current       = R_data.data[5] ;  
  Over_Current      = R_data.data[6] ;
  Dry_Run_Current   = R_data.data[7] ;
  PERIODIC_REPLY_ENABLE = R_data.data[8] ;
  MOTOR_ON_DELAY_TIME   = R_data.data[9] ;
}


void Store_received_values(MSG_DATA R_data)
{
  if(bit_info(R_data.pkt_status, REQUEST_RESPONCE_BIT) == 1) //Responce
  {
    if(R_data.pkt == GENERAL_PKT)
    {
      store_general_pkt(R_data);
    }
    else if(R_data.pkt == GENERAL_PKT_2)
    {
      store_general_pkt_2(R_data);
    }
    else if(R_data.pkt == MOTOR_ON_OFF_PKT)
    {
      Motor_ON_OFF = R_data.data[0] ;
    }
    else if(R_data.pkt == AUTO_ON_OFF_PKT)
    {
      AUTO = R_data.data[0] ;
    }
    else if(R_data.pkt == FAULT_CONTROL_ENABLE_DIASBLE_PKT)
    {
      FAULT_CONTROL = R_data.data[0] ;
    }
    else if(R_data.pkt == PREVENTOR_ENABLE_DISABLE_PKT)
    {
      PREVENTER_ENABLE = R_data.data[0] ;
    }







  }

}









#endif //_DATA_PACKET_H