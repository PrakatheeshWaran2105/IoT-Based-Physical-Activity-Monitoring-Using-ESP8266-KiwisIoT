
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <math.h>

// WiFi credentials
const char* WIFI_SSID = "wifiname";
const char* WIFI_PASSWORD = "wifipassword";

// KiwisIoT Dashboard Topic ID
const char* DASHBOARD_TOPIC_ID = "dash_ID";

// Hardware pins
#define BUZZER_PIN D5

// MPU6050 object
Adafruit_MPU6050 mpu;

// KiwisIoT object
KiwisIoT kiwisiot(
  WIFI_SSID,
  WIFI_PASSWORD,
  DASHBOARD_TOPIC_ID
);

// Activity settings
const float MOVEMENT_THRESHOLD = 1.2;
const float WALKING_THRESHOLD = 2.0;
const float HIGH_ACTIVITY_THRESHOLD = 4.0;

// Inactivity alert after 60 seconds
const unsigned long INACTIVITY_TIME = 60000;

// Cloud update interval
const unsigned long SEND_INTERVAL = 3000;

// Step detection settings
const unsigned long STEP_DELAY = 300;

unsigned long lastMovementTime = 0;
unsigned long lastCloudUpdate = 0;
unsigned long lastStepTime = 0;

float xAxis, yAxis, zAxis;
float movementIntensity;

int activityStatus = 0;
int stepCount = 0;

bool inactivityAlert = false;

// Activity status:
// 0 = Inactive
// 1 = Walking
// 2 = High Activity

void setup() {

  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize I2C
  Wire.begin(D2, D1);

  Serial.println();
  Serial.println("PHYSICAL ACTIVITY MONITORING");

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 NOT FOUND!");

    while (true) {
      digitalWrite(BUZZER_PIN, LOW);
      delay(1000);
    }
  }

  Serial.println("MPU6050 Connected!");

  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Initialize KiwisIoT
  kiwisiot.begin();

  lastMovementTime = millis();

  Serial.println("System Ready!");
}

void loop() {

  kiwisiot.run();

  // Read MPU6050
  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  mpu.getEvent(&accel, &gyro, &temp);

  xAxis = accel.acceleration.x;
  yAxis = accel.acceleration.y;
  zAxis = accel.acceleration.z;

  // Calculate total acceleration
  float magnitude = sqrt(
    xAxis * xAxis +
    yAxis * yAxis +
    zAxis * zAxis
  );

  // Remove gravity approximation
  movementIntensity = abs(magnitude - 9.81);

  // Detect movement
  if (movementIntensity > MOVEMENT_THRESHOLD) {

    lastMovementTime = millis();
    inactivityAlert = false;

  }

  // Activity classification
  if (movementIntensity < MOVEMENT_THRESHOLD) {

    activityStatus = 0;

  }
  else if (movementIntensity < HIGH_ACTIVITY_THRESHOLD) {

    activityStatus = 1;

  }
  else {

    activityStatus = 2;

  }

  // Simple walking step estimation
  if (movementIntensity > WALKING_THRESHOLD &&
      millis() - lastStepTime > STEP_DELAY) {

    stepCount++;
    lastStepTime = millis();

    Serial.println("Step Detected!");
  }

  // Inactivity detection
  if (millis() - lastMovementTime >= INACTIVITY_TIME) {

    inactivityAlert = true;

  }

  // Buzzer alert
  digitalWrite(
    BUZZER_PIN,
    inactivityAlert ? HIGH : LOW
  );

  // Send data every 3 seconds
  if (millis() - lastCloudUpdate >= SEND_INTERVAL) {

    lastCloudUpdate = millis();

    Serial.println();
    Serial.println("===== ACTIVITY MONITOR =====");

    Serial.print("X Acceleration: ");
    Serial.println(xAxis);

    Serial.print("Y Acceleration: ");
    Serial.println(yAxis);

    Serial.print("Z Acceleration: ");
    Serial.println(zAxis);

    Serial.print("Movement Intensity: ");
    Serial.println(movementIntensity);

    Serial.print("Step Count: ");
    Serial.println(stepCount);

    Serial.print("Activity: ");

    if (activityStatus == 0) {
      Serial.println("INACTIVE");
    }
    else if (activityStatus == 1) {
      Serial.println("WALKING");
    }
    else {
      Serial.println("HIGH ACTIVITY");
    }

    Serial.print("Inactivity Alert: ");
    Serial.println(inactivityAlert ? "YES" : "NO");

    Serial.println("============================");

    // Send data to KiwisIoT
    kiwisiot.send("0", String(xAxis, 2));
    kiwisiot.send("1", String(yAxis, 2));
    kiwisiot.send("2", String(zAxis, 2));
    kiwisiot.send("3", String(movementIntensity, 2));
    kiwisiot.send("4", String(activityStatus));
    kiwisiot.send("5", String(stepCount));
  }

  delay(50);
}
