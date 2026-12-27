#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  mpu.begin(); //uno has built-in I2C part, and it's wired to A4 and A5 permanently. so once on begin it will trigger the wires to use the A4 and 5 automatically
}

void loop() {
  // put your main code here, to run repeatedly:
   sensors_event_t accelerator, gyro, temp; //struct from the Adafruit_mpu
   mpu.getEvent(&accelerator,&gyro, &temp); //get the values 

    /* Print out the values */
//    Serial.print("Acceleration X: ");
//      Serial.print(accelerator.acceleration.x);
//    Serial.print(", Y: ");
//    Serial.print(accelerator.acceleration.y);
//    Serial.print(", Z: ");
//    Serial.print(accelerator.acceleration.z);
//    Serial.println(" m/s^2");
//    
//    Serial.print("Rotation X: ");
//    Serial.print(gyro.gyro.x);
//    Serial.print(", Y: ");
//    Serial.print(gyro.gyro.y);
//    Serial.print(", Z: ");
//    Serial.print(gyro.gyro.z);
//    Serial.println(" rad/s");
//  
//    Serial.print("Temperature: ");
//    Serial.print(temp.temperature);
//    Serial.println(" degC");
//  
//    Serial.println("");

    Serial.print(accelerator.acceleration.x);   // CHANGED: one line, "x,y,z"
    Serial.print(",");
    Serial.print(accelerator.acceleration.y);
    Serial.print(",");
    Serial.println(accelerator.acceleration.z);
    delay(500);
}
