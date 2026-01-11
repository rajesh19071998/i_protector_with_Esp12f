#ifndef _ESP_NOW_H
#define _ESP_NOW_H

#include "ESP_Now_var.h"

#ifdef _E32_LORA_H
  #include "E32_lora_var.h"
#endif  
#define _ESP_NOW_DEBUG

void send_msg_to_lora()
{
#ifdef _E32_LORA_H  
  add_lora_data_q(now_R_data); // need to check
#endif  
}

void esp_now_pkt_send()
{
  bool sent = 0;

  sent = ack_now_send(); // first priority is ack sending

  if(sent == 0)
  {
    sent = now_msg_send(); // if no ack pending , then send data
  }
}


/*
#ifdef _ENABLE_I_PROTECTOR
void send_periodic_replay_pkt_as_reponce()
{
  MSG_DATA R_data;
  MSG_DATA S_data;
  clear_pkt(&S_data);
  clear_pkt(&R_data);
  R_data.pkt = GENERAL_PKT ;
  process_reveived_msg_data(R_data, &S_data);
  add_now_data_q(S_data);
}
#endif
*/


void ESP_now_loop() {    
    // Send message via ESP-NOW
  bool ack = 0;  
  esp_now_pkt_send();
  if(now_pkt_received_flag == 1)
  {
#ifdef _LORA_ESP_NOW_COMBO    
    Esp_Now_Lora_pkt_exchange();
#else // _ENABLE_I_PROTECTOR
    process_received_now_msg();
#endif    
    now_pkt_received_flag = 0;
  }

}



#endif // _ESP_NOW_H