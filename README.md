# lake-pollution-detection
Monitoring system to detect pollution in lake water
using EC,ORP and turbidity sensor

## Sensors
Sensors->sense->measures->gives warning sign
EC (Electrical Conductivity)-detects changes in dissolved ions and salts. Increased dissolved salts or subatance.
ORP( Oxidation Reduction Potential)-measures redox potential of water .Monitoring changes in water chemistry.
Turbidity-Measures the cloudiness of water .Detects suspended particals.

## Hardware
-ESP32
-EC,ORP,Turbidity sensor modules
-LED,OLED,Buzzer,Resistor,Connecting wires

## How it works
1.The sensors take the reading from the water.
2.The board compares the sensor values with the set limit values.
3.If the limit exceeds then the LED indicates and buzzer is turned on for intimation.

## Setup
1.Connect the Sensor,Buzzer,LED and OLED to the board.
2.Open and upload the code in ESP32.
3.Calibrate the EC,ORP and Turbidity sensor to the standard solution.
4.Upload the code and open the serial monitor for readings.

 ## Limitations
 This system indicates the changes in water quality but cannot identify the specific pollutant. 
