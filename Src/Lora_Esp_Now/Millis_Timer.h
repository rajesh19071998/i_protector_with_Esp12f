#ifndef _MILLIS_TIMER_H
#define _MILLIS_TIMER_H



//#define MAX_TIMERS 10 // refer Application_var.h file
//#define _TIMER_DEBUG


typedef struct
{
  unsigned long previousMillis;
  unsigned long delayMillis;

  bool timeout;
  bool active;
}MillisTimer;
/*
String timer_version = "\nTIMER : V00.000.001";
SW_versions = SW_versions + timer_version ;
*/
MillisTimer Timer[MAX_TIMERS] = {0};

void set_timer_delay_sec(byte timer_num , unsigned long seconds )
{
  unsigned long millis = ( seconds * 1000 ) ; // 1000 millis = 1 second
  Timer[timer_num].delayMillis = millis;
}

bool is_timer_timeout(byte timer_num)
{
  bool timeout_status = 0; // 0 No , 1 YES
  if(Timer[timer_num].timeout == 1)
  {
    timeout_status = 1;
    Timer[timer_num].timeout = 0;    
  }
  return timeout_status ;
}



void Timer_activate(byte timer_num)
{
  Timer[timer_num].active = 1;
  Timer[timer_num].timeout = 0;
  Timer[timer_num].previousMillis = millis();
#ifdef _TIMER_DEBUG
    Serial.println(Timer[timer_num].previousMillis);
    Serial.print("Timer Activated in Millis Timer = ");
    Serial.println(timer_num);
#endif 
}

void Timer_deactivate(byte timer_num)
{
  Timer[timer_num].active = 0;
  Timer[timer_num].timeout = 0;
#ifdef _TIMER_DEBUG
    Serial.print("Timer Deactivated in Millis Timer = ");
    Serial.println(timer_num);
#endif
}

void Timer_loop()
{
  for(byte i = 0 ; i < MAX_TIMERS ; i++)
  {
    
    if(Timer[i].active == 1)
    {
      if( ( Timer[i].previousMillis + Timer[i].delayMillis ) <= millis() )
      {
        Timer[i].timeout = 1;
        Timer[i].previousMillis = millis();

#ifdef _TIMER_DEBUG
          unsigned long current_millis = millis(); // remove this
          Serial.println(Timer[i].delayMillis);
          Serial.println(Timer[i].previousMillis);
          Serial.println(current_millis);
        
          Serial.print("Timer : ");
          Serial.print(i);
          Serial.println(" Expired..!");
#endif
      }
    }

  }



}


















#endif //_MILLIS_TIMER_H
