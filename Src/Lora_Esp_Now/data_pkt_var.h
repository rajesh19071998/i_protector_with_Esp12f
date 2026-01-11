#ifndef _DATA_PACKET_VAR_H
#define _DATA_PACKET_VAR_H

#define LORA_MAX_Q_SIZE 15 // it can store max mesages to send one by one
#define LORA_Q_SENT 0
#define LORA_Q_ACK 3
#define LORA_Q_DATA_READY 1
#define LORA_Q_INVALID 2
#define LORA_MAX_DATA_LEN 15

#ifdef _ENABLE_I_PROTECTOR
  #define MAX_LORA_SEND_COUNT 1 // 2
#else
  #define MAX_LORA_SEND_COUNT 1
#endif  

#define NOW_MAX_Q_SIZE LORA_MAX_Q_SIZE
#define NOW_Q_SENT 0
#define NOW_Q_ACK 3
#define NOW_Q_DATA_READY 1
#define NOW_Q_INVALID 2
#define NOW_MAX_DATA_LEN LORA_MAX_DATA_LEN
//#define MAX_ESP_NOW_SEND_COUNT 1
#define MAX_ESP_NOW_SEND_COUNT MAX_LORA_SEND_COUNT 



// pkt
#define ESP_POWER_ON_OFF_PKT 0
#define GENERAL_PKT          1
#define STATUS_PKT           2
#define MOTOR_ON_OFF_PKT     3
#define AUTO_ON_OFF_PKT      4
#define FAULT_CONTROL_ENABLE_DIASBLE_PKT  5
#define PREVENTOR_ENABLE_DISABLE_PKT      6
#define PERIODIC_REPLAY_ENABLE_DISABE_PKT 7 // 0 disabled , (1 to 254)(00:1 to 4:14 hr) Enabled (it will consider as mins) , 255 invalid 
#define LOAD_SET_PKT         8
#define ADJ_CURRENT_SET_PKT  9
#define VOLTAGE_SET_PKT     10
#define ADJ_VOLTAGE_SET_PKT 11
#define CLEAR_FAULT_PKT     12
#define MOTOR_ON_DELAY_SET_PKT  13
#define ESP1_RESET_PKT      14
#define ESP1_SLEEP_PKT      15
#define ESP2_RESET_PKT      16
#define ESP2_SLEEP_PKT      17
#define POWER_PKT           18
#define ENERGY_PKT          19
#define VOLTAGE_CURRENT_pKT 20
#define FREQ_PF_PKT         21
#define BATTERY_CONTROL_PKT 22
#define BATTERY_STATUS_PKT  23
#define FAULT_STATUS_PKT    24
#define OVER_VOLTAGE_CONTROL_PKT  25
#define UNDER_VOLTAGE_CONTROL_PKT 26
#define OVER_CURRENT_CONTROL_PKT  27
#define DRY_RUN_CONTROL_PKT       28
#define VOLTAGE_UNBALENCE_CONTROL_PKT 29
#define CURRENT_UNBALENCE_CONTROL_PKT 30
#define MOTOR_CONTROL_BIT_PKT 31
#define GENERAL_PKT_2         32

//pkt_status
#define REQUEST_RESPONCE_BIT 6 // 0 request 1 responce
#define MSG_ACK_BIT          7 // 0 msg 1 ack
#define INVALID_PKT_STATUS  255 

//data
//---------------

// status BYTE
#define MOTOR_ON_OFF_STATUS_BIT 0
#define AUTO_ON_OFF_STATUS_BIT 1
#define POWER_ON_OFF_STATUS_BIT 2
#define FAULT_ENABLE_DISABLE_STATUS_BIT 3
#define PREVENTOR_ON_OFF_STATUS_BIT 4
#define PERIODIC_REPLAY_ON_OFF_STATUS_BIT 5


// CONTROL BYTE
#define INVALID_DATA     255  // for all control pkts
#define MOTOR_CONTROL_ON 1
#define MOTOR_CONTROL_OFF 0
#define MOTOR_CONTROL_FORCE_ON 2
#define AUTO_CONTROL_ON 1
#define AUTO_CONTROL_OFF 0
#define FAULT_CONTROL_ENABLE 1
#define FAULT_CONTROL_DISABLE 0
#define PREVENTOR_CONTROL_ENABLE 1
#define PREVENTOR_CONTROL_DISABLE 0
#define VOLTAGE_UNBALENCE_ENABLE 1
#define VOLTAGE_UNBALENCE_DISABLE 0
#define CURRENT_UNBALENCE_ENABLE 1
#define CURRENT_UNBALENCE_DISABLE 0
#define OVER_VOLTAGE_CONTROL_ENABLE      1
#define OVER_VOLTAGE_CONTROL_DISABLE     0
#define UNDER_VOLTAGE_CONTROL_ENABLE      1
#define UNDER_VOLTAGE_CONTROL_DISABLE     0
#define OVER_CURRENT_CONTROL_ENABLE      1
#define OVER_CURRENT_CONTROL_DISABLE     0
#define DRY_RUN_CONTROL_ENABLE      1
#define DRY_RUN_CONTROL_DISABLE     0
#define MOTOR_CONTROL_BIT_ENABLE 1
#define MOTOR_CONTROL_BIT_DISABLE 0



// FAULT BYTE  remove
#define R_VOLTAGE_FAULT_BIT 0
#define Y_VOLTAGE_FAULT_BIT 1
#define B_VOLTAGE_FAULT_BIT 2
#define R_CURRENT_FAULT_BIT 3
#define Y_CURRENT_FAULT_BIT 4
#define B_CURRENT_FAULT_BIT 5



//GENERAL PKT STATUS
//data[0]
#define MOTOR_STATUS_BIT         0
#define AUTO_STATUS_BIT          1
#define POWER_STATUS_BIT         2
//data[1]
#define R_DRY_RUN_STATUS_BIT     0
#define R_OVER_LOAD_STATUS_BIT   1
#define R_HIGH_VOLT_STATUS_BIT   2
#define R_LOW_VOLT_STATUS_BIT    3
#define Y_DRY_RUN_STATUS_BIT     4
#define Y_OVER_LOAD_STATUS_BIT   5
#define Y_HIGH_VOLT_STATUS_BIT   6
#define Y_LOW_VOLT_STATUS_BIT    7
//data[2]
#define B_DRY_RUN_STATUS_BIT     0
#define B_OVER_LOAD_STATUS_BIT   1
#define B_HIGH_VOLT_STATUS_BIT   2
#define B_LOW_VOLT_STATUS_BIT    3
#define MOTOR_CONTROL_BIT        4
#define FAULT_CONTROL_BIT        5
#define PZEM_CONTROL_BIT         6
//data[3]
#define PREVENTOR_CONTROL_BIT         0
#define PERIODIC_REPLY_CONTROL_BIT    1
#define VOLTAGE_UNBALANCE_CONTROL_BIT 2
#define CURRENT_UNBALANCE_CONTROL_BIT 3
#define HIGH_VOLTAGE_CONTROL_BIT      4
#define LOW_VOLTAGE_CONTROL_BIT       5
#define OVER_LOAD_CONTROL_BIT         6
#define DRY_RUN_CONTROL_BIT           7







/*

R Voltage byte -> 415/2
Y Voltage byte
B Voltage byte

R current decimal byte -> 7
R Current float  byte   -> .56
Y current decimal byte
Y Current float  byte
B current decimal byte
B Current float  byte


TOTAL 18 bytes
------------
*/

struct MSG_DATA {
  byte dest_addr;
  byte pkt; // pkt type
  byte pkt_status; 
  unsigned char data[LORA_MAX_DATA_LEN];
};

struct Q_LORA_MSG_DATA {
  byte dest_addr;
  byte pkt;
  byte pkt_status; // 7th bit 0 msg ; 1 ack / 6th bit 1 request , 0 responce
  unsigned char data[LORA_MAX_DATA_LEN];
  byte sent; // 0 -> sent / 1 -> data_ready / 2 -> invalid data
  byte counter;
};


struct Q_NOW_MSG_DATA {
  byte dest_addr;
  byte pkt;
  byte pkt_status; // 7th bit 0 msg ; 1 ack 
  unsigned char data[LORA_MAX_DATA_LEN];
  byte sent; // 0 -> sent / 1 -> data_ready / 2 -> invalid data
  byte counter;
};

//LORA

MSG_DATA lora_R_data;
MSG_DATA lora_S_data;
Q_LORA_MSG_DATA lora_q_s_data[LORA_MAX_Q_SIZE];

// now -> ESP_NOW
MSG_DATA now_R_data;
MSG_DATA now_S_data;
Q_NOW_MSG_DATA now_q_s_data[NOW_MAX_Q_SIZE];

/*
byte BOARD_NUM = 16;
byte LORA_DEST_BOARD_NUM = 16;
byte ESP_NOW_DEST_BOARD_NUM = 16;
*/


#endif //_DATA_PACKET_VAR_H