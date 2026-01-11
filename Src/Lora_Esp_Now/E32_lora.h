#ifndef _E32_LORA_H
#define _E32_LORA_H

#include "E32_lora_var.h"
#ifdef _ESP_NOW_VAR_H
  #include "ESP_Now_var.h"
#endif  

bool lora_mode = 0;

void lora_pkt_send() {
  bool sent = 0;

  sent = ack_lora_send();  // first priority is ack sending

  if (sent == 0) {
    sent = lora_msg_send();  // if no ack pending , then send data
  }
}

void send_msg_to_esp_now() {
#ifdef _ESP_NOW_VAR_H  
   add_now_data_q(lora_R_data);
#endif   
}


void lora_loop() {

  if (lora_mode_delay_flag) {
    if (lora_mode == 0) {
      lora_receive_loop();
      lora_mode = 1;
    } else if (lora_mode == 1) {
      lora_pkt_send();
      lora_mode = 0;
    }

    lora_mode_delay_flag = 0;
  }

  if (lora_pkt_received_flag == 1) {
#ifdef _LORA_ESP_NOW_COMBO
     Lora_Esp_Now_pkt_exchange();
#else // _APPL_LORA
    process_received_lora_msg();
#endif
    lora_pkt_received_flag = 0;
  }


}






#endif  //_E32_LORA_H