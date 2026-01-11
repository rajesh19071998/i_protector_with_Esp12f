#ifndef _NIO_PIXEL_LEDS_H
#define _NIO_PIXEL_LEDS_H

#include <Adafruit_NeoPixel.h>
String Neopixel_version = "\nNEOPIXEL : V00.000.001";

// #define NIOPIXEL_LED_PIN        D1          // Data pin to DIN on the ring
#define NUMPIXELS  8          // 8-bit ring

#define MOTOR_ON_OFF_LED 0
#define POWER_LED        1
#define FAULT_LED        2
#define AUTOMATIC_LED    3
#define STATUS_LED_MIN   4  // from 4
#define STATUS_LED_MAX   7  // to   7

Adafruit_NeoPixel ring(NUMPIXELS, NIOPIXEL_LED_PIN, NEO_GRB + NEO_KHZ800);

byte BRIGHTNESS = 10 ;         // 0-255

uint32_t no_color = ring.Color(0, 0, 0) ; // no color
uint32_t red_color = ring.Color(255, 0, 0) ; // RED
uint32_t green_color = ring.Color(0, 255, 0) ; // GREEN
uint32_t blue_color = ring.Color(0, 0, 255) ; // BLUE
uint32_t white_color = ring.Color(255, 255, 255) ; // white

uint32_t yellow_color = ring.Color(255, 217,0) ; // yellow
uint32_t purple_color = ring.Color(255, 0, 255) ; // purple
uint32_t orange_color = ring.Color(255, 163, 0) ; // orange

void niopixel_led_setup() {
  SW_versions = SW_versions + Neopixel_version ;
  Timer[NIOPIXEL_LED_DELAY_TIMER].delayMillis = 2000; // 2 sec
  Timer_activate(NIOPIXEL_LED_DELAY_TIMER);

  ring.begin();
  ring.setBrightness(BRIGHTNESS);

  for( byte i = 0 ; i <= STATUS_LED_MAX; i++ ) {
    ring.setPixelColor( i , purple_color);
  }
  ring.show(); // Initialize all pixels to 'off'
  Serial.println("Neo Pixel setup was Done...!");
}



void motor_runing_leds() {
   static byte rotation = STATUS_LED_MIN;
  
   ring.setPixelColor(rotation, green_color);

    rotation = rotation + 1;

    if(rotation > STATUS_LED_MAX)
    {
      rotation = STATUS_LED_MIN ;
    } 
}

void fault_leds()
{

  for( byte i = STATUS_LED_MIN ; i <= STATUS_LED_MAX; i++ ) {
    ring.setPixelColor( i , red_color);
   }

}

void power_leds()
{

  for( byte i = STATUS_LED_MIN ; i <= STATUS_LED_MAX; i++ ) {
    ring.setPixelColor( i , blue_color);
   }

}


void automatic_leds()
{
  
  for( byte i = STATUS_LED_MIN ; i <= STATUS_LED_MAX; i++ ) {
    ring.setPixelColor( i , yellow_color);
   }

}

void status_leds()
{
  // motot , power , auto , fault status

  if( Current_Fault_flag || Voltage_Fault_flag )
  {
    ring.setPixelColor( FAULT_LED , red_color);
  }

  if( Motor_ON_OFF == 1)
  {
    ring.setPixelColor( MOTOR_ON_OFF_LED , green_color);
  }
   if( Power == 1 )
  {
    ring.setPixelColor( POWER_LED , blue_color);
  }
    if(AUTO == 1)
  {
    ring.setPixelColor( AUTOMATIC_LED , yellow_color);
  }


}



void niopixel_led_monitoring()
{
  byte prioriry = 0; // no priority
  ring.clear();
  
  status_leds();

  if( Current_Fault_flag || Voltage_Fault_flag )
  {
    fault_leds();
    prioriry = 1 ; // high priority
  }

  if( (Motor_ON_OFF == 1) && (prioriry != 1))
  {
    motor_runing_leds();
    prioriry = 2;
  }
   if( (Power == 1) && (( prioriry == 0 ) || ( prioriry > 2 )) )
  {
    power_leds();
    prioriry = 3;
  }
    if( (AUTO == 1) && (prioriry == 0 ) )
  {
    automatic_leds();
    prioriry = 4;
  }
   
   ring.show();
}




void pixel_test()
{
  for( byte i = 0 ; i <= STATUS_LED_MAX; i++ ) {
    ring.setPixelColor( i , purple_color);
  }
  ring.show();
}


void niopixel_led_loop() {

  if(Timer[NIOPIXEL_LED_DELAY_TIMER].timeout == 1)
    {
      //pixel_test();
      niopixel_led_monitoring();
      Timer[NIOPIXEL_LED_DELAY_TIMER].timeout = 0 ;
      Serial.println("Neopixel loop....!");
    }

  


}





#endif // _NIO_PIXEL_LEDS_H