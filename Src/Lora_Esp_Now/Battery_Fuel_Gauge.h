#ifndef _BATTERY_FUEL_GAUGE_H
#define _BATTERY_FUEL_GAUGE_H
String Battery_version = "\nBattery : V00.000.001";


#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

float Battery_Full_SOC_Voltage = 4.20; // 100% battery Voltage

// float battery_voltage = 0 , battery_soc = 0;


void battery_fuel_setup() 
{
  SW_versions = SW_versions + Battery_version ;
  Timer[BATTERY_SOC_READ_DELAY_TIMER].delayMillis = 60000; // 60 sec 1 min
  Timer_activate(BATTERY_SOC_READ_DELAY_TIMER);

  Serial.println("Hello!");
  
  // Initialize the INA219.
  // By default the initialization will use the largest range (32V, 2A).  However
  // you can call a setCalibration function to change this range (see comments).
  for(int i = 0 ; i < 10 ; i++)
  {
  if (! ina219.begin()) {
    Serial.println("Failed to find INA219 chip");
    Battery_HW_Found = 0;
    delay(500);
  }
  else {
   Serial.println("INA219 battery voltage module setup Done...!");
   Battery_HW_Found = 2;
   break;
  }
  }
  // To use a slightly lower 32V, 1A range (higher precision on amps):
  //ina219.setCalibration_32V_1A();
  // Or to use a lower 16V, 400mA range (higher precision on volts and amps):
  //ina219.setCalibration_16V_400mA();

  Serial.println("Measuring voltage and current with INA219 ...");
}

float readVoltage()
{
  float shuntvoltage = 0;
  float busvoltage = 0;
  float current_mA = 0;
  float loadvoltage = 0;
  float power_mW = 0;
if(Battery_HW_Found > 0)
{
  shuntvoltage = ina219.getShuntVoltage_mV() ;
  busvoltage = ( ina219.getBusVoltage_V() - 0.08);
  current_mA = ina219.getCurrent_mA();
  power_mW = ina219.getPower_mW();
  loadvoltage = busvoltage + (shuntvoltage / 1000);
} 
#if 0
  Serial.print("Bus Voltage:   "); Serial.print(busvoltage); Serial.println(" V");
  Serial.print("Shunt Voltage: "); Serial.print(shuntvoltage); Serial.println(" mV");
  Serial.print("Load Voltage:  "); Serial.print(loadvoltage); Serial.println(" V");
  Serial.print("Current:       "); Serial.print(current_mA); Serial.println(" mA");
  Serial.print("Power:         "); Serial.print(power_mW); Serial.println(" mW");
#endif

  return busvoltage;
}

float readSOC(float B_Voltage)
{
   float Battery_SOC = 0.0;
   Battery_SOC = ( B_Voltage / Battery_Full_SOC_Voltage ) * 100 ;

   if(Battery_SOC > 100)
   {
    Battery_SOC = 100 ;
   }
#if 0
   Serial.print("Bateery SOC : ");
   Serial.println(Battery_SOC);
   Serial.println("");
#endif
   return Battery_SOC;
}

void battery_fuel_loop() 
{
 
 if( Timer[BATTERY_SOC_READ_DELAY_TIMER].timeout == 1 )
 {
   battery_voltage = readVoltage();
   battery_soc = readSOC(battery_voltage);
   Timer[BATTERY_SOC_READ_DELAY_TIMER].timeout = 0;
 }

}



























/*****************************************************************************************************************************************************************/

#if 0

#include <Wire.h>

#define MAX17048_ADDRESS 0x36 // I2C address for MAX17048

unsigned long int battery_delay = 0;
//unsigned long int max_battery_delay = (30300 * 60); // *60 = 60sec

unsigned long int max_battery_delay = (30300 * 6); // *60 = 60sec 

// float battery_voltage = 0 , battery_soc = 0;


bool initMAX17048() {
  Wire.beginTransmission(MAX17048_ADDRESS);
  Wire.write(0x06); // Send reset command (optional)
  Wire.endTransmission();

  delay(100); // Allow some time for the sensor to initialize

  return true; // Assuming initialization is always successful
}

float readVoltage() {
  Wire.beginTransmission(MAX17048_ADDRESS);
  Wire.write(0x02); // Voltage register address
  Wire.endTransmission(false);

  Wire.requestFrom(MAX17048_ADDRESS, 2);
  if (Wire.available() == 2) {
    uint16_t rawVoltage = (Wire.read() << 8) | Wire.read();
    return rawVoltage * 0.078125 / 1000; // Convert to volts
  }

  return -1; // Error in reading
}

float readSOC() {
  Wire.beginTransmission(MAX17048_ADDRESS);
  Wire.write(0x04); // SOC register address
  Wire.endTransmission(false);

  Wire.requestFrom(MAX17048_ADDRESS, 2);
  if (Wire.available() == 2) {
    uint16_t rawSOC = (Wire.read() << 8) | Wire.read();
    return rawSOC / 256.0; // Convert to percentage
  }

  return -1; // Error in reading
}




void battery_fuel_setup() {
  Wire.begin();
  Serial.println("Battery Fuel Gauge setup..! ");

  if (!initMAX17048()) {
    Serial.println("Failed to initialize MAX17048. Check connections.");
   delay(100);
  }
  else {
     Serial.println("Battery Fuel Gauge setup was Done..! ");
  }
}

void battery_fuel_loop() {

 battery_delay = battery_delay + 1 ;

 if(battery_delay > max_battery_delay)
 {
  battery_voltage = readVoltage();
  battery_soc = readSOC();
  battery_delay = 0;
 

#if 1

  Serial.print("Battery Voltage: ");
  Serial.print(battery_voltage);
  Serial.println(" V");

  Serial.print("State of Charge: ");
  Serial.print(battery_soc);
  Serial.println(" %");

  //delay(2000); // Wait 1 second before the next reading
  Serial.println("------------------------------");

#endif

 }

}
#endif


#endif //_BATTERY_FUEL_GAUGE_H