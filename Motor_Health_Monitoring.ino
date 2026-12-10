#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Motor_1"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_INA219.h>
#include <math.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// Sensor pins
#define ONE_WIRE_BUS 4
#define SDA_PIN 21
#define SCL_PIN 22

// Relay pin
#define RELAY_PIN 23

// Assumption: active-LOW relay
#define RELAY_ON LOW
#define RELAY_OFF HIGH

// Sensor objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

Adafruit_MPU6050 mpu;
Adafruit_INA219 ina219;

BlynkTimer timer;

// Sensor availability
bool mpuAvailable = false;
bool inaAvailable = false;

// Motor state
bool motorOn = false;

// Thresholds - calibrate after testing
const float MAX_TEMP = 70.0;
const float MAX_VIBRATION = 2.0;
const float MAX_CURRENT = 2.0;


// --------------------------------
// MOTOR CONTROL
// --------------------------------

void setMotor(bool state)
{
  motorOn = state;

  digitalWrite(
    RELAY_PIN,
    motorOn ? RELAY_ON : RELAY_OFF
  );

  Serial.println(
    motorOn ? "MOTOR ON" : "MOTOR OFF"
  );

  if (Blynk.connected()) {
    Blynk.virtualWrite(V4, motorOn ? 1 : 0);
  }
}


// Blynk mobile switch - V4
BLYNK_WRITE(V4)
{
  int command = param.asInt();

  setMotor(command == 1);
}


// Always keep motor OFF after connection/reconnection
BLYNK_CONNECTED()
{
  setMotor(false);
}


// --------------------------------
// SENSOR DATA
// --------------------------------

void sendSensorData()
{
  // 1. TEMPERATURE

  tempSensor.requestTemperatures();

  float temperature =
    tempSensor.getTempCByIndex(0);

  bool tempValid =
    temperature != DEVICE_DISCONNECTED_C &&
    temperature >= -55.0 &&
    temperature <= 125.0;

  if (tempValid) {

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Blynk.virtualWrite(V0, temperature);
  }
  else {
    Serial.println("Temperature sensor error");
  }


  // 2. VIBRATION - MPU6050

  float vibration = 0;
  bool vibrationValid = false;

  if (mpuAvailable) {

    sensors_event_t a, g, temp;

    mpu.getEvent(&a, &g, &temp);

    float ax = a.acceleration.x;
    float ay = a.acceleration.y;
    float az = a.acceleration.z;

    float magnitude = sqrt(
      ax * ax + ay * ay + az * az
    );

    // Approximate deviation from gravity
    vibration = fabs(magnitude - 9.81) / 9.81;

    vibrationValid = true;

    Serial.print("Vibration: ");
    Serial.print(vibration);
    Serial.println(" g");

    Blynk.virtualWrite(V1, vibration);
  }
  else {
    Serial.println("MPU6050 unavailable");
  }


  // 3. CURRENT - INA219

  float currentA = 0;
  bool currentValid = false;

  if (inaAvailable) {

    float current_mA = ina219.getCurrent_mA();

    currentA = fabs(current_mA) / 1000.0;

    if (isfinite(currentA)) {

      currentValid = true;

      Serial.print("Motor Current: ");
      Serial.print(currentA);
      Serial.println(" A");

      Blynk.virtualWrite(V2, currentA);
    }
  }
  else {
    Serial.println("INA219 unavailable");
  }


  // 4. MOTOR HEALTH STATUS

  String motorStatus;

  if (!tempValid ||
      !vibrationValid ||
      !currentValid) {

    motorStatus = "SENSOR ERROR";
  }
  else if (!motorOn) {

    motorStatus = "MOTOR OFF";
  }
  else if (
    temperature > MAX_TEMP ||
    vibration > MAX_VIBRATION ||
    currentA > MAX_CURRENT
  ) {

    motorStatus = "WARNING";
  }
  else {

    motorStatus = "NORMAL";
  }

  Serial.print("Motor Status: ");
  Serial.println(motorStatus);

  Blynk.virtualWrite(V3, motorStatus);
}


// --------------------------------
// SETUP
// --------------------------------

void setup()
{
  Serial.begin(115200);

  delay(1000);

  Serial.println(
    "Motor Health Monitoring System"
  );

  // Initialize relay safely
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize temperature sensor
  tempSensor.begin();
  tempSensor.setResolution(10);

  // Initialize MPU6050
  if (mpu.begin()) {

    mpuAvailable = true;

    mpu.setAccelerometerRange(
      MPU6050_RANGE_8_G
    );

    mpu.setGyroRange(
      MPU6050_RANGE_500_DEG
    );

    mpu.setFilterBandwidth(
      MPU6050_BAND_21_HZ
    );

    Serial.println("MPU6050 connected");
  }
  else {
    Serial.println("MPU6050 not detected");
  }

  // Initialize INA219
  if (ina219.begin()) {

    inaAvailable = true;

    Serial.println("INA219 connected");
  }
  else {
    Serial.println("INA219 not detected");
  }

  // Connect to Blynk
  Serial.println("Connecting to Blynk...");

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  Serial.println("Blynk connected!");

  // Sensor readings every 2 seconds
  timer.setInterval(
    2000L,
    sendSensorData
  );
}


// --------------------------------
// MAIN LOOP
// --------------------------------

void loop()
{
  Blynk.run();

  timer.run();
}
