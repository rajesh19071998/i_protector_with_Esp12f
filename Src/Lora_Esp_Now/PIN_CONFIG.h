#ifndef _PIN_CONFIG_H
#define _PIN_CONFIG_H

#ifdef _ENABLE_I_PROTECTOR
#define MOTOR_ON_PIN  4
#define MOTOR_OFF_PIN 5    
#define PREVENTER_PIN 15
#define PZEM_RX_PIN   12 // D6
#define PZEM_TX_PIN   13  // D7
#define POWER_PIN     14 // INPUT_PULLUP
#endif


#ifdef _ENABLE_LORA // _APPL_LORA and ESP_NOW_AND_LORA_COMBO

#define PIN_RX 13          //D7 on the board (Connect this to the EBYTE TX pin)
#define PIN_TX 12          //D6 on the board (connect this to the EBYTE RX pin)
#define PIN_M0 D3 // 0    //D3 on the board (connect this to the EBYTE M0 pin)
#define PIN_M1 D4 // 2    //D4 on the board (connect this to the EBYTE M1 pin)
#define PIN_AX 16         //D0 on the board (connect this to the EBYTE AUX pin)

#endif

#ifdef _APPL_LORA

#define NIOPIXEL_LED_PIN        D1         // 5  Data pin to DIN on the ring

#define IC_74HC_165_DATA_PIN D2 /* D */    // 4 gpio
#define IC_74HC_165_CLOCK_PIN D5 /* CP */ // 14 gpio
#define IC_74HC_165_LATCH_PIN D8 /* PL */ // 15 gpio
/* IC_74HC_165_CE pin will connect to GND */

#endif




/*********************************************  ESP12F PINS *************************************************************************/
#if 0
/*
INPUT / OUTPUT PINS = 5
OUTPUT PINS         = 3
                    = 8 PINS
*/
#define ESP_D0 D0 // 16 HIGH at BOOT (No interuppts) (WAKUP PIN) Mostly don't use
#define ESP_D1 D1 // 5   SCL (INPUT / OUTPUT) (I2C) Safe
#define ESP_D2 D2 // 4   SDA (INPUT / OUTPUT) (I2C) Safe
#define ESP_D3 D3 // 0  OUTPUT only (BOOT fails if pulled Input LOW)
#define ESP_D4 D4 // 2  OUTPUT only (BOOT fails if pulled Input LOW) (ESP BOARD LED)
#define ESP_D5 D5 // 14 CLK  (INPUT / OUTPUT) (SPI) Safe
#define ESP_D6 D6 // 12 MISO (INPUT / OUTPUT) (SPI) Safe
#define ESP_D7 D7 // 13 MOSI (INPUT / OUTPUT) (SPI) Safe
#define ESP_D8 D8 // 15 CS  OUTPUT only (BOOT fails if pulled HIGH ) (SPI chip select)

#define ESP_RX 3  // don't use this pin (HIGH at BOOT)
#define ESP_TX 1  // don't use this pin (HIGH at BOOT)

#endif
/**************************************************************************************************************************/

#endif //_PIN_CONFIG_H