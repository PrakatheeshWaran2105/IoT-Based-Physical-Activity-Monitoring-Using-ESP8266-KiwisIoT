# IoT-Based Physical Activity Monitoring Using ESP8266 & KiwisIoT

An IoT-based physical activity monitoring system using NodeMCU ESP8266, MPU6050 accelerometer, and DHT11 sensor to monitor body movement, estimate activity levels, and track environmental conditions through the KiwisIoT cloud dashboard.

## About the Project

Physical activity monitoring helps individuals understand their daily movement patterns and activity levels.

This project uses an MPU6050 accelerometer and gyroscope sensor to detect body movement by measuring acceleration changes along three axes.

The DHT11 sensor measures the surrounding temperature and humidity.

The NodeMCU ESP8266 processes the sensor readings and classifies physical activity into three levels:

- LOW – Little or no movement detected.
- MODERATE – Regular body movement detected.
- HIGH – Strong or frequent movement detected.

The system can also estimate step counts by detecting repeated acceleration patterns.

All sensor readings and activity information are uploaded to the KiwisIoT cloud dashboard through Wi-Fi.

## Components Required

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| MPU6050 Accelerometer and Gyroscope Sensor | 1 |
| DHT11 Temperature and Humidity Sensor | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Component Connections

### MPU6050 to NodeMCU ESP8266

| MPU6050 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 (GPIO4) |
| SCL | D1 (GPIO5) |

### DHT11 to NodeMCU ESP8266

| DHT11 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| DATA | D4 (GPIO2) |
| GND | GND |

**Note:** If you are using a bare DHT11 sensor instead of a module, add the required pull-up resistor between DATA and VCC.

## Working Process

1. The MPU6050 sensor continuously measures acceleration along the X, Y, and Z axes.
2. The NodeMCU ESP8266 reads the sensor data through I2C communication.
3. The ESP8266 processes acceleration changes to calculate movement intensity.
4. The system classifies activity into LOW, MODERATE, and HIGH levels using configured thresholds.
5. Repeated acceleration peaks can be used to estimate the number of steps.
6. The DHT11 sensor measures surrounding temperature and humidity.
7. The ESP8266 connects to Wi-Fi and uploads the sensor readings and activity information to KiwisIoT.

## KiwisIoT Dashboard Output

The project uses the following dashboard channels:

| Channel | Parameter | Description |
|---|---|---|
| 0 | X Acceleration | Acceleration along the X-axis |
| 1 | Y Acceleration | Acceleration along the Y-axis |
| 2 | Z Acceleration | Acceleration along the Z-axis |
| 3 | Movement Intensity | Calculated movement level |
| 4 | Activity Status | 0 = LOW, 1 = MODERATE, 2 = HIGH |
| 5 | Estimated Step Count | Estimated number of steps |
| 6 | Temperature | Temperature in °C |
| 7 | Humidity | Relative humidity in % |

The KiwisIoT dashboard allows users to monitor movement intensity, activity status, estimated steps, temperature, and humidity remotely.

## Project Applications

- Daily physical activity monitoring prototypes.
- Personal movement tracking experiments.
- Fitness monitoring demonstrations.
- Wearable device development experiments.
- IoT-based activity monitoring.
- Embedded systems and educational projects.

## Conclusion

The IoT-Based Physical Activity Monitoring System demonstrates how NodeMCU ESP8266, MPU6050, and DHT11 sensors can be integrated to monitor physical movement and environmental conditions.

By integrating KiwisIoT cloud monitoring, users can remotely observe movement intensity, activity status, estimated step count, temperature, and humidity through a single dashboard.

This project provides a foundation for developing affordable IoT-based physical activity monitoring solutions.

**Note:** This is an educational monitoring prototype, not a medical device. Activity classification and step counts are estimates that depend on sensor placement, movement patterns, and calibration. DHT11 measures the surrounding environment, not body temperature.

## Project Link:https://www.hackster.io/prakatheesh2105/iot-based-physical-activity-monitoring-using-esp8266-kiwis-51342b

KiwisIoT Platform: https://kiwisiot.in/

## Learn More

Explore more IoT projects and hardware experiments:

https://github.com/Kiwistron/KiwisIoT-Projects

**Build. Connect. Monitor with KiwisIoT!**
