#ifndef _APPLICATION_DATA_H
#define _APPLICATION_DATA_H

#include "data_pkt.h"



#ifdef _ENABLE_I_PROTECTOR

#include "MOTOR_Control.h"

void motor_on_pkt_responce_fill(MSG_DATA *S_data) 
{

  S_data->data[0] = Motor_Status();  // motor status
  if ((Current_Fault_flag) || (Voltage_Fault_flag)) {
    S_data->data[1] = 1;  // fault status
  }
  S_data->data[2] = Power;  // power status
  S_data->data[3] = MOTOR_ON_DELAY_TIME ;   //motor ON delay time in sec
}

void fill_control_pkt_responce(byte pkt, byte control, MSG_DATA *S_data) {
  switch (pkt) {
    case MOTOR_ON_OFF_PKT:
      if (control == MOTOR_CONTROL_OFF) {
        S_data->data[0] = Motor_ON_OFF;
      } else if (control == MOTOR_CONTROL_ON) {
        motor_on_pkt_responce_fill(S_data);
      }else if (control == MOTOR_CONTROL_FORCE_ON) {
        motor_on_pkt_responce_fill(S_data);
      }
      break;
  }
}


void motor_on_off_control(byte control) {
  if (control == MOTOR_CONTROL_ON) { Motor_ON(); }  // no fault present RJV
  else if (control == MOTOR_CONTROL_OFF) {
    Motor_OFF();
  } else if (control == MOTOR_CONTROL_FORCE_ON) {
    Forced_Motor_ON();
  }
}

void auto_on_off_control(byte control, MSG_DATA *S_data) {
  if (control == AUTO_CONTROL_ON) {
    Motor_Auto_Set(1);
  } else if (control == AUTO_CONTROL_OFF) {
    Motor_Auto_Set(0);
  }
  S_data->data[0] = AUTO;
}

void fault_enable_disable_control(byte control, MSG_DATA *S_data) {
  if (control == FAULT_CONTROL_ENABLE) {
    fault_control_bit(1);
  } else if (control == FAULT_CONTROL_DISABLE) {
    fault_control_bit(0);
  }
  S_data->data[0] = FAULT_CONTROL ;
}

void preventor_enable_disable_control(byte control, MSG_DATA *S_data) {
  if (control == PREVENTOR_CONTROL_ENABLE) {
    preventer_control_bit(1);
  } else if (control == PREVENTOR_CONTROL_DISABLE) {
    preventer_control_bit(0);
  }
  S_data->data[0] = PREVENTER_ENABLE ;
}

void periodic_reply_enable_disable_control(byte min, MSG_DATA *S_data) {
  S_data->data[0] = periodic_replay_control_byte(min);
}

void load_set_control(byte control, MSG_DATA *S_data) {
  S_data->data[0] = Current_Set();  // pzem must enabled , motor must run , current more than 2 amps
  S_data->data[1] = PZEM_ENABLE ;
  S_data->data[2] = Motor_ON_OFF ;
  S_data->data[3] = Power ;
}

void adj_current_set_control(byte amps, MSG_DATA *S_data) {
  S_data->data[0] = Adj_Current_Set(amps);
}

void voltage_set_control(byte control, MSG_DATA *S_data) {
  int Volts = Voltage_Set();  // pzem must enabled , voltage more than 400 volts
  if(Volts == INVALID_DATA)
    S_data->data[0] = INVALID_DATA ;
  else
    S_data->data[0] = Volts / 2 ;

  S_data->data[1] = PZEM_ENABLE ;
  S_data->data[2] = Motor_ON_OFF ;
  S_data->data[3] = Power ;
}

void adj_voltage_set_control(byte volts, MSG_DATA *S_data) {
 S_data->data[0] = Adj_Voltage_Set(volts);
}

void clear_all_faults_control(byte control, MSG_DATA *S_data) {
  RYB_Current_Fault_Clear();
  RYB_Voltage_Fault_Clear();
  S_data->data[0] = 1; //Done
}

void motor_on_delay_set_control(byte sec, MSG_DATA *S_data) {
  // must more than 40 sec (default 40 sec) (max 254 sec = 4 min 14 sec)
  // if sec < 40 , or sec == 255 , then default set 40 sec
  S_data->data[0] = motor_on_delay_time_set(sec);
}

void voltage_unbalance_control(byte control, MSG_DATA *S_data) {
  if (control == VOLTAGE_UNBALENCE_ENABLE) {
    voltage_unbalance_control_bit(1);
  } else if (control == VOLTAGE_UNBALENCE_DISABLE) {
    voltage_unbalance_control_bit(0);
  }
  S_data->data[0] = VOLTAGE_UNBALANCE ;
}

void current_unbalance_control(byte control, MSG_DATA *S_data) {
  if (control == CURRENT_UNBALENCE_ENABLE) {
    current_unbalance_control_bit(1);
  } else if (control == CURRENT_UNBALENCE_DISABLE) {
    current_unbalance_control_bit(0);
  }
  S_data->data[0] = CURRENT_UNBALANCE ;
}

void over_voltage_control(byte control, MSG_DATA *S_data) {
  if (control == OVER_VOLTAGE_CONTROL_ENABLE) {
    over_voltage_control_bit(1);
  } else if (control == OVER_VOLTAGE_CONTROL_DISABLE) {
    over_voltage_control_bit(0);
  }
  S_data->data[0] = OVER_VOLTAGE ;
}

void under_voltage_control(byte control, MSG_DATA *S_data) {
  if (control == UNDER_VOLTAGE_CONTROL_ENABLE) {
    low_voltage_control_bit(1);
  } else if (control == UNDER_VOLTAGE_CONTROL_DISABLE) {
    low_voltage_control_bit(0);
  }
  S_data->data[0] = LOW_VOLTAGE ;
}

void over_current_control(byte control, MSG_DATA *S_data) {
  if (control == OVER_CURRENT_CONTROL_ENABLE) {
    over_current_control_bit(1);
  } else if (control == OVER_CURRENT_CONTROL_DISABLE) {
    over_current_control_bit(0);
  }
  S_data->data[0] = OVER_CURRENT ;
}

void dry_run_control(byte control, MSG_DATA *S_data) {
  if (control == DRY_RUN_CONTROL_ENABLE) {
    dry_run_control_bit(1);
  } else if (control == DRY_RUN_CONTROL_DISABLE) {
    dry_run_control_bit(0);
  }
  S_data->data[0] = DRY_RUN_CURRENT ;
}

void motor_control_bit_set(byte control, MSG_DATA *S_data) {
    if (control == MOTOR_CONTROL_BIT_ENABLE) {
    motor_control_bit(1);
  } else if (control == MOTOR_CONTROL_BIT_DISABLE) {
    motor_control_bit(0);
  }
  S_data->data[0] = MOTOR_CONTROL ;
}




void control_and_appliction_pkt_process(MSG_DATA R_data, MSG_DATA *S_data) {
  byte pkt = R_data.pkt;
  byte control = R_data.data[0];

  switch (pkt) {
    case MOTOR_ON_OFF_PKT: motor_on_off_control(control); fill_control_pkt_responce(pkt, control, S_data); break;
    case AUTO_ON_OFF_PKT: auto_on_off_control(control, S_data); break;
    case FAULT_CONTROL_ENABLE_DIASBLE_PKT: fault_enable_disable_control(control, S_data); break;
    case PREVENTOR_ENABLE_DISABLE_PKT: preventor_enable_disable_control(control, S_data); break;
    case PERIODIC_REPLAY_ENABLE_DISABE_PKT: periodic_reply_enable_disable_control(control, S_data); break;
    case LOAD_SET_PKT: load_set_control(control, S_data); break;
    case ADJ_CURRENT_SET_PKT: adj_current_set_control(control, S_data); break;
    case VOLTAGE_SET_PKT: voltage_set_control(control, S_data); break;
    case ADJ_VOLTAGE_SET_PKT: adj_voltage_set_control(control, S_data); break;
    case CLEAR_FAULT_PKT: clear_all_faults_control(control, S_data); break;
    case MOTOR_ON_DELAY_SET_PKT: motor_on_delay_set_control(control, S_data); break;
    case VOLTAGE_UNBALENCE_CONTROL_PKT: voltage_unbalance_control(control, S_data); break;
    case CURRENT_UNBALENCE_CONTROL_PKT: current_unbalance_control(control, S_data); break;
    case OVER_VOLTAGE_CONTROL_PKT: over_voltage_control(control, S_data); break;
    case UNDER_VOLTAGE_CONTROL_PKT: under_voltage_control(control, S_data); break;
    case OVER_CURRENT_CONTROL_PKT: over_current_control(control, S_data); break;
    case DRY_RUN_CONTROL_PKT: dry_run_control(control, S_data); break;
    case MOTOR_CONTROL_BIT_PKT: motor_control_bit_set(control, S_data); break;
   // PZEM CONTROL
  }

}

#endif

void motor_data_check_loop() {
}






#endif  //_APPLICATION_DATA_H