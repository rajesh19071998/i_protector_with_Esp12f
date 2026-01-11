#ifndef _E32_LORA_VAR_H
#define _E32_LORA_VAR_H

#include <SoftwareSerial.h>
#include "EBYTE.h"
#include "data_pkt.h"

String E32_lora_version = "\nLORA : V00.000.001";


#ifdef _LORA_ESP_NOW_COMBO
   #include "Battery_Fuel_Gauge.h"
#endif


#ifdef _ENABLE_ESP_NOW
   extern byte add_now_data_q(MSG_DATA Data);
#endif

#define _LORA_VAR_DEBUG


int lora_mode_delay_flag = 0;

void print_received_lora_msg();
void print_send_lora_msg();
void process_received_lora_msg();

void clear_lora_q_s_data(Q_LORA_MSG_DATA *Q_DATA);

bool lora_pkt_received_flag = 0;

SoftwareSerial ESerial(PIN_RX, PIN_TX);

// create the transceiver object, passing in the serial and pins
 EBYTE Transceiver(&ESerial, PIN_M0, PIN_M1, PIN_AX);

void clear_lora_Q() {
  byte i = 0;
  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    clear_lora_q_s_data(&lora_q_s_data[i]);
  }
}






void lora_receive_loop()
{

 if (ESerial.available()) {

    // i highly suggest you send data using structures and not
    // a parsed data--i've always had a hard time getting reliable data using
    // a parsing method

    Transceiver.GetStruct(&lora_R_data, sizeof(lora_R_data));

    // note, you only really need this library to program these EBYTE units
    // you can call readBytes directly on the EBYTE Serial object
 
    //ESerial.readBytes((uint8_t*)& lora_R_data, (uint8_t) sizeof(lora_R_data));

   lora_pkt_received_flag = 1;
  }

}

void lora_send_msg()
{
  Transceiver.SendStruct(&lora_S_data, sizeof(lora_S_data));
#ifdef _LORA_VAR_DEBUG
  print_send_lora_msg();
  Serial.println("LORA massage sent....!");
  Serial.println("-----------------------------------------------------");
  Serial.println();
#endif
}


void clear_lora_send_msg() {

  lora_S_data.dest_addr = 0;
  lora_S_data.pkt_status = 0;

  for (byte i = 0; i < LORA_MAX_DATA_LEN; i++) {
    lora_S_data.data[i] = 0;
  }
}


bool ack_lora_send() {
  bool ack = 0;
  byte i = 0;
  byte j = 0;

  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    if (lora_q_s_data[i].sent == LORA_Q_ACK) {
#ifdef _LORA_VAR_DEBUG
      Serial.println("Found ACK pkt to LORA send....!");
#endif
      clear_lora_send_msg();

      lora_S_data.dest_addr = LORA_DEST_BOARD_NUM;
      lora_S_data.pkt = lora_q_s_data[i].pkt;
      lora_S_data.pkt_status = lora_q_s_data[i].pkt_status;

      for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
        lora_S_data.data[j] = lora_q_s_data[i].data[j];
      }
      lora_send_msg();  // sending ACK
      clear_lora_q_s_data(&lora_q_s_data[i]);
      ack = 1;
      return ack;
    }
  }

  return ack;
}


bool lora_msg_send() {
  byte i = 0;
  byte j = 0;
  bool send = 0;

  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    if (lora_q_s_data[i].sent == LORA_Q_DATA_READY) {


      if (lora_q_s_data[i].counter < MAX_LORA_SEND_COUNT) {
#ifdef _LORA_VAR_DEBUG
        Serial.println("Found MSG pkt to LORA send....!");
#endif
        clear_lora_send_msg();

        lora_S_data.dest_addr = LORA_DEST_BOARD_NUM;
        lora_S_data.pkt = lora_q_s_data[i].pkt;
        lora_S_data.pkt_status = lora_q_s_data[i].pkt_status;

        for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
          lora_S_data.data[j] = lora_q_s_data[i].data[j];
        }
        lora_send_msg();
        lora_q_s_data[i].counter = lora_q_s_data[i].counter + 1;
        send = 1;
        return send;
      } else {
        clear_lora_q_s_data(&lora_q_s_data[i]);  // max send count was done so clear msg
      }
    }
  }

  return send;
}


void set_lora_ack() {
  byte i;
  byte j;

  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    if (lora_q_s_data[i].sent == LORA_Q_SENT) {
      lora_q_s_data[i].dest_addr = LORA_DEST_BOARD_NUM;
      lora_q_s_data[i].pkt = lora_R_data.pkt;
      lora_q_s_data[i].pkt_status = set_bit(lora_R_data.pkt_status, MSG_ACK_BIT);  // set flag as ack
      lora_q_s_data[i].sent = LORA_Q_ACK;
      lora_q_s_data[i].counter = 0;

      for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
        lora_q_s_data[i].data[j] = lora_R_data.data[j];
      }
      return;
    }
  }
}



byte add_lora_data_q(MSG_DATA Data) {
  byte i;
  byte j;

  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    if (lora_q_s_data[i].sent == LORA_Q_SENT) {
      lora_q_s_data[i].dest_addr = LORA_DEST_BOARD_NUM;
      lora_q_s_data[i].pkt = Data.pkt;
      lora_q_s_data[i].pkt_status = Data.pkt_status;
      lora_q_s_data[i].counter = 0;

      if (bit_info(Data.pkt_status, MSG_ACK_BIT) == 1) {
        lora_q_s_data[i].sent = LORA_Q_ACK;
      } else  // if it is data
      {
        lora_q_s_data[i].sent = LORA_Q_DATA_READY;
      }

      for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
        lora_q_s_data[i].data[j] = Data.data[j];
      }
      return 0; // success
    }
  }
  return 255 ; // failed
}





void clear_lora_q_s_data(Q_LORA_MSG_DATA *Q_DATA) {
  byte j;
  Q_DATA->dest_addr = 0;
  Q_DATA->pkt = 0;
  Q_DATA->pkt_status = 0;
  Q_DATA->sent = LORA_Q_SENT;
  Q_DATA->counter = 0;
  for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
    Q_DATA->data[j] = 0;
  }
}



bool Is_it_lora_ack() {
  byte i = 0;
  bool ack = 0;
  byte status = 0;
  byte pkt = 0;
  status = lora_R_data.pkt_status;
  pkt = lora_R_data.pkt;
  ack = bit_info(status, MSG_ACK_BIT);
  if (ack) {
#ifdef _LORA_VAR_DEBUG
    print_received_lora_msg();
    Serial.println("Acknoledgement recieved...!");
#endif
    for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
      if (lora_q_s_data[i].pkt == pkt) {
        clear_lora_q_s_data(&lora_q_s_data[i]);
      }
    }
  }

  return ack;
}

bool Is_it_lora_responce()  // if you receive Responce , stop request msg
{
  byte i = 0;
  bool responce = 0;
  byte status = 0;
  byte pkt = 0;
  status = lora_R_data.pkt_status;
  pkt = lora_R_data.pkt;
  responce = bit_info(status, REQUEST_RESPONCE_BIT);
  if (responce) {
#ifdef _LORA_VAR_DEBUG
    Serial.println("Responce Recieved.....!");
#endif
    for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
      if (lora_q_s_data[i].pkt == pkt) {
        clear_lora_q_s_data(&lora_q_s_data[i]);
      }
    }
  }

  return responce;
}

#ifdef _LORA_ESP_NOW_COMBO

void Lora_Esp_Now_pkt_exchange() //_LORA_ESP_NOW_COMBO   ( Lora to ESP now)
{
#ifdef _LORA_VAR_DEBUG
  Serial.println("Lora_Esp_Now_pkt_exchange...!");
#endif
  bool ack = 0;

  if (lora_R_data.dest_addr == BOARD_NUM) {
    ack = Is_it_lora_ack();
    if (ack) {
      return;  // ack
    }
    else  // request or responce it will send to eso now
    {
      
      add_now_data_q(lora_R_data);
      
    }
  }
}
#endif

void process_received_lora_msg() {  //_APPL_LORA
#ifdef _LORA_VAR_DEBUG
  Serial.println("Process Received lora data pkt...!");
#endif
  bool ack = 0;
  bool responce = 0;
  if (lora_R_data.dest_addr == BOARD_NUM) {
    ack = Is_it_lora_ack();
    if (ack) {
      return;  // ack
    }

    responce = Is_it_lora_responce();

    if (responce == 1)  // responce
    {
#ifdef _APPL_LORA
      Store_received_values(lora_R_data);
#endif      

#ifdef _LORA_VAR_DEBUG
      print_received_lora_msg();
      Serial.println("Responce Received...!");
#endif
      set_lora_ack();
      return;

    } 
    
    else if (responce == 0)  // request
    {
#ifdef _LORA_VAR_DEBUG
      print_received_lora_msg();
#endif
      process_reveived_msg_data(lora_R_data, &lora_S_data);
      add_lora_data_q(lora_S_data);
      return;
    }


  }

  else {
#ifdef _LORA_VAR_DEBUG
    Serial.println("INVALID BOARD NUMBER Request...!");
#endif
  }
  return;
}


void lora_request_data_pkt(byte pkt) {

  byte i;
  byte j;

  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    if (lora_q_s_data[i].sent == LORA_Q_SENT) {
#ifdef _LORA_VAR_DEBUG
      Serial.println("Filling Q for Request pkt ...!");
#endif
      lora_q_s_data[i].dest_addr = LORA_DEST_BOARD_NUM;
      lora_q_s_data[i].pkt = pkt;
      lora_q_s_data[i].pkt_status = 0;  // msg and request
      lora_q_s_data[i].sent = LORA_Q_DATA_READY;
      lora_q_s_data[i].counter = 0;

      for (j = 0; j < LORA_MAX_DATA_LEN; j++) {
        lora_q_s_data[i].data[j] = 0;
      }
      return;
    }
  }
}


void lora_send_pkt_without_request(byte pkt) // application will use
{
  clear_pkt(&lora_R_data);
  lora_R_data.pkt_status = 0; // request
  lora_R_data.pkt = pkt;

  process_reveived_msg_data(lora_R_data, &lora_S_data);
  add_lora_data_q(lora_S_data);

  return;
}







void print_received_lora_msg() {
#ifdef _LORA_VAR_DEBUG
  Serial.println();
  Serial.print("dest_addr : ");
  Serial.println(lora_R_data.dest_addr);
  Serial.print("pkt_type : ");
  Serial.println(lora_R_data.pkt);
  Serial.print("data_status : ");
  Serial.println(lora_R_data.pkt_status);

  Serial.print("DATA : ");
  for (int i = 0; i < LORA_MAX_DATA_LEN; i++) {
    Serial.print(lora_R_data.data[i]);
    Serial.print(" ");
  }
  Serial.println();
#endif
}



void print_send_lora_msg() {
#ifdef _LORA_VAR_DEBUG
  Serial.println();
  Serial.print("dest_addr : ");
  Serial.println(lora_S_data.dest_addr);
  Serial.print("pkt_type : ");
  Serial.println(lora_S_data.pkt);

  Serial.print("data_status : ");
  Serial.println(lora_S_data.pkt_status);

  Serial.print("DATA : ");
  for (int i = 0; i < LORA_MAX_DATA_LEN; i++) {
    Serial.print(lora_S_data.data[i]);
    Serial.print(" ");
  }
  Serial.println();
#endif
}




void lora_setup() {
SW_versions = SW_versions + E32_lora_version ;
  clear_lora_Q(); 
  ESerial.begin(9600);

  Serial.println("Starting LORA setup Sender and Reciever...!");
  // this init will set the pinModes for you
  Transceiver.init();

  // Serial.println(Transceiver.init());

  // all these calls are optional but shown to give examples of what you can do

  Lora_HW_Found = Transceiver.GetAirDataRate();
  Serial.println();
  Serial.print("LORA_HW_FOUND = ");
  Serial.println(Lora_HW_Found); //2
  Serial.println();
  // Serial.println(Transceiver.GetChannel());
  // Transceiver.SetAddressH(1);
  // Transceiver.SetAddressL(1);
  // Chan = 15
  // Transceiver.SetChannel(Chan);
  // save the parameters to the unit,
  // Transceiver.SetPullupMode(1);
  // Transceiver.SaveParameters(PERMANENT);

  // you can print all parameters and is good for debugging
  // if your units will not communicate, print the parameters
  // for both sender and receiver and make sure air rates, channel
  // and address is the same
  Transceiver.PrintParameters();

  Timer[LORA_SEND_RECEIVE_TIMER].delayMillis = 2000; // 2 sec
  Timer_activate(LORA_SEND_RECEIVE_TIMER);

Serial.println("LORA setup was Done...!");
}








#endif  // _LORA_NOW_VAR_H