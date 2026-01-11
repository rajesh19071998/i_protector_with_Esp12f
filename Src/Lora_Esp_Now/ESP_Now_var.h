#ifndef _ESP_NOW_VAR_H
#define _ESP_NOW_VAR_H

#include <espnow.h>
#include "data_pkt.h"

String ESPNOW_version = "\nESPNOW : V00.000.001";

#ifdef _ENABLE_LORA 
  extern byte add_lora_data_q(MSG_DATA Data);
#endif

#define _ESP_NOW_VAR_DEBUG

uint8_t broadcastAddress[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

void print_received_now_msg();
void print_send_now_msg();
void process_received_now_msg();

void clear_now_q_s_data(Q_NOW_MSG_DATA *Q_DATA);

bool now_pkt_received_flag = 0;

void clear_now_Q() {
  byte i = 0;
  for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
    clear_now_q_s_data(&now_q_s_data[i]);
  }
}

// Callback when data is sent
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  if (sendStatus == 0) {
#ifdef _ESP_NOW_VAR_DEBUG
    // Serial.println("Delivery success");
#endif
  } else {
#ifdef _ESP_NOW_VAR_DEBUG
    Serial.println("Delivery fail");
#endif
  }
}

// Callback when data is received
void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len) {

  memcpy(&now_R_data, incomingData, sizeof(now_R_data));
  now_pkt_received_flag = 1;
}

void clear_now_send_msg() {

  now_S_data.dest_addr = 0;
  now_S_data.pkt_status = 0;

  for (byte i = 0; i < NOW_MAX_DATA_LEN; i++) {
    now_S_data.data[i] = 0;
  }
}

void now_send_msg() {
  esp_now_send(broadcastAddress, (uint8_t *)&now_S_data, sizeof(now_S_data));
#ifdef _ESP_NOW_VAR_DEBUG
  print_send_now_msg();
  Serial.println("ESP_NOW massage sent....!");
#endif
}

bool ack_now_send() {
  bool ack = 0;
  byte i = 0;
  byte j = 0;

  for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
    if (now_q_s_data[i].sent == NOW_Q_ACK) {
#ifdef _ESP_NOW_VAR_DEBUG
      Serial.println("Found ACK pkt to ESP Now send....!");
#endif
      clear_now_send_msg();

      now_S_data.dest_addr = ESP_NOW_DEST_BOARD_NUM;
      now_S_data.pkt = now_q_s_data[i].pkt;
      now_S_data.pkt_status = now_q_s_data[i].pkt_status;

      for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
        now_S_data.data[j] = now_q_s_data[i].data[j];
      }
      now_send_msg();  // sending ACK
      clear_now_q_s_data(&now_q_s_data[i]);
      ack = 1;
      return ack;
    }
  }

  return ack;
}


bool now_msg_send() {
  byte i = 0;
  byte j = 0;
  bool send = 0;

  for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
    if (now_q_s_data[i].sent == NOW_Q_DATA_READY) {


      if (now_q_s_data[i].counter < MAX_ESP_NOW_SEND_COUNT) {
#ifdef _ESP_NOW_VAR_DEBUG
        Serial.println("Found MSG pkt to ESP Now send....!");
#endif
        clear_now_send_msg();

        now_S_data.dest_addr = ESP_NOW_DEST_BOARD_NUM;
        now_S_data.pkt = now_q_s_data[i].pkt;
        now_S_data.pkt_status = now_q_s_data[i].pkt_status;

        for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
          now_S_data.data[j] = now_q_s_data[i].data[j];
        }
        now_send_msg();
        now_q_s_data[i].counter = now_q_s_data[i].counter + 1;
        send = 1;
        return send;
      } else {
        clear_now_q_s_data(&now_q_s_data[i]);  // max send count was done so clear msg
      }
    }
  }

  return send;
}


void set_now_ack() {
  byte i;
  byte j;

  for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
    if (now_q_s_data[i].sent == NOW_Q_SENT) {
      now_q_s_data[i].dest_addr = ESP_NOW_DEST_BOARD_NUM;
      now_q_s_data[i].pkt = now_R_data.pkt;
      now_q_s_data[i].pkt_status = set_bit(now_R_data.pkt_status, MSG_ACK_BIT);  // set flag as ack
      now_q_s_data[i].sent = NOW_Q_ACK;
      now_q_s_data[i].counter = 0;

      for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
        now_q_s_data[i].data[j] = now_R_data.data[j];
      }
      return;
    }
  }
}



byte add_now_data_q(MSG_DATA Data) {
  byte i;
  byte j;

  for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
    if (now_q_s_data[i].sent == NOW_Q_SENT) {
      now_q_s_data[i].dest_addr = ESP_NOW_DEST_BOARD_NUM;
      now_q_s_data[i].pkt = Data.pkt;
      now_q_s_data[i].pkt_status = Data.pkt_status;
      now_q_s_data[i].counter = 0;

      if (bit_info(Data.pkt_status, MSG_ACK_BIT) == 1) {
        now_q_s_data[i].sent = NOW_Q_ACK;
      } else  // if it is data
      {
        now_q_s_data[i].sent = NOW_Q_DATA_READY;
      }

      for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
        now_q_s_data[i].data[j] = Data.data[j];
      }
      return 0; // success
    }
  }
  return 255; // failed to send
}





void clear_now_q_s_data(Q_NOW_MSG_DATA *Q_DATA) {
  byte j;
  Q_DATA->dest_addr = 0;
  Q_DATA->pkt = 0;
  Q_DATA->pkt_status = 0;
  Q_DATA->sent = NOW_Q_SENT;
  Q_DATA->counter = 0;
  for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
    Q_DATA->data[j] = 0;
  }
}



bool Is_it_now_ack() {
  byte i = 0;
  bool ack = 0;
  byte status = 0;
  byte pkt = 0;
  status = now_R_data.pkt_status;
  pkt = now_R_data.pkt;
  ack = bit_info(status, MSG_ACK_BIT);
  if (ack) {
#ifdef _ESP_NOW_VAR_DEBUG
    print_received_now_msg();
    Serial.println("Acknoledgement recieved...!");
#endif
    for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
      if (now_q_s_data[i].pkt == pkt) {
        clear_now_q_s_data(&now_q_s_data[i]);
      }
    }
  }

  return ack;
}

bool Is_it_now_responce()  // if you receive Responce , stop request msg
{
  byte i = 0;
  bool responce = 0;
  byte status = 0;
  byte pkt = 0;
  status = now_R_data.pkt_status;
  pkt = now_R_data.pkt;
  responce = bit_info(status, REQUEST_RESPONCE_BIT);
  if (responce) {
#ifdef _ESP_NOW_VAR_DEBUG
    Serial.println("Responce Recieved.....!");
#endif
    for (i = 0; i < LORA_MAX_Q_SIZE; i++) {
      if (now_q_s_data[i].pkt == pkt) {
        clear_now_q_s_data(&now_q_s_data[i]);
      }
    }
  }

  return responce;
}


void add_battery_data(MSG_DATA *R_data)
{
  if(R_data->pkt == GENERAL_PKT)
  {
    if(bit_info(R_data->pkt_status, REQUEST_RESPONCE_BIT) == 1) //Responce
    {
      R_data->data[4] = (byte)battery_soc;
    }
  }
}

void Esp_Now_Lora_pkt_exchange()
{
#ifdef _ESP_NOW_VAR_DEBUG
  Serial.println("Esp_Now_Lora_pkt_exchange...!");
#endif
  bool ack = 0;

  if (now_R_data.dest_addr == BOARD_NUM) {
    ack = Is_it_now_ack();
    if (ack) {
      return;  // ack
    }
    else  // msg or responce
    {

     if(Is_it_now_responce()) // store only responce
     {
      Store_received_values(now_R_data); 
     }
      
#ifdef _LORA_ESP_NOW_COMBO
      add_battery_data(&now_R_data);
      add_lora_data_q(now_R_data);
#endif

    
      
    }
  }
}


void process_received_now_msg() { // _ENABLE_I_PROTECTOR
#ifdef _ESP_NOW_VAR_DEBUG
  Serial.println("Process Received esp now data pkt...!");
#endif
  bool ack = 0;
  bool responce = 0;
  if (now_R_data.dest_addr == BOARD_NUM) {
    ack = Is_it_now_ack();
    if (ack) {
      return;  // ack
    }

    responce = Is_it_now_responce();

    if (responce == 1)  // responce
    {
#ifdef _ESP_NOW_VAR_DEBUG
      print_received_now_msg();
      Serial.println("Responce Received...!");
#endif
/*
#ifndef _ENABLE_I_PROTECTOR
     Store_received_values(now_R_data);
#endif
*/
      set_now_ack();
      return;
    } else if (responce == 0)  // request
    {
#ifdef _ESP_NOW_VAR_DEBUG
      print_received_now_msg();
#endif
      process_reveived_msg_data(now_R_data, &now_S_data);
      add_now_data_q(now_S_data);
      return;
    }
  }

  else {
#ifdef _ESP_NOW_VAR_DEBUG
    Serial.println("INVALID BOARD NUMBER Request...!");
#endif
  }
  return;
}


void now_request_data_pkt(byte pkt) { //application will use

  byte i;
  byte j;

  for (i = 0; i < NOW_MAX_Q_SIZE; i++) {
    if (now_q_s_data[i].sent == NOW_Q_SENT) {
#ifdef _ESP_NOW_VAR_DEBUG
      Serial.println("Filling Q for Request pkt ...!");
#endif
      now_q_s_data[i].dest_addr = ESP_NOW_DEST_BOARD_NUM;
      now_q_s_data[i].pkt = pkt;
      now_q_s_data[i].pkt_status = 0;  // msg and request
      now_q_s_data[i].sent = NOW_Q_DATA_READY;
      now_q_s_data[i].counter = 0;

      for (j = 0; j < NOW_MAX_DATA_LEN; j++) {
        now_q_s_data[i].data[j] = 0;
      }
      return;
    }
  }
}




void now_send_pkt_without_request(byte pkt) // application will use
{

  clear_pkt(&now_R_data);
  now_R_data.pkt_status = 0; // request ( like user is requesting , it is filling request rx pkt)
  now_R_data.pkt = pkt;

  process_reveived_msg_data(now_R_data, &now_S_data);
  add_now_data_q(now_S_data); // it will send responce

  return;
}





void print_received_now_msg() {
#ifdef _ESP_NOW_VAR_DEBUG
  Serial.println();
  Serial.print("dest_addr : ");
  Serial.println(now_R_data.dest_addr);
  Serial.print("pkt_type : ");
  Serial.println(now_R_data.pkt);
  Serial.print("data_status : ");
  Serial.println(now_R_data.pkt_status);

  Serial.print("DATA : ");
  for (int i = 0; i < NOW_MAX_DATA_LEN; i++) {
    Serial.print(now_R_data.data[i]);
    Serial.print(" ");
  }
  Serial.println();
#endif
}



void print_send_now_msg() {
#ifdef _ESP_NOW_VAR_DEBUG
  Serial.println();
  Serial.print("dest_addr : ");
  Serial.println(now_S_data.dest_addr);
  Serial.print("pkt_type : ");
  Serial.println(now_S_data.pkt);

  Serial.print("data_status : ");
  Serial.println(now_S_data.pkt_status);

  Serial.print("DATA : ");
  for (int i = 0; i < NOW_MAX_DATA_LEN; i++) {
    Serial.print(now_S_data.data[i]);
    Serial.print(" ");
  }
  Serial.println();
#endif
}




void ESP_Now_setup() {

SW_versions = SW_versions + ESPNOW_version ;
  clear_now_Q();
  
  // Init ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("ESP_NOW setup was FAILED..!");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);

  esp_now_register_send_cb(OnDataSent);

  // Register peer
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_COMBO, 1, NULL, 0);

  // Register for a callback function that will be called when data is received
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println(" ESP_NOW setup was Done.....! ");
}












#endif  // _ESP_NOW_VAR_H