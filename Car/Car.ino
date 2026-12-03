#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please enable it in menuconfig.
#endif

BluetoothSerial SerialBT;

// L298N Motor Driver Pins (ESP32)
const int ENA_PIN = 14;
const int IN1_PIN = 27;
const int IN2_PIN = 26;
const int IN3_PIN = 25;
const int IN4_PIN = 33;
const int ENB_PIN = 32;

const int PWM_FREQ = 5000;
const int PWM_RES  = 8; // 0-255
int motorSpeed     = 200;

void setMotors(int leftForward, int leftBackward, int rightForward, int rightBackward) {
  digitalWrite(IN1_PIN, leftForward);
  digitalWrite(IN2_PIN, leftBackward);
  digitalWrite(IN3_PIN, rightForward);
  digitalWrite(IN4_PIN, rightBackward);
  ledcWrite(ENA_PIN, motorSpeed);
  ledcWrite(ENB_PIN, motorSpeed);
}

void moveForward()  { setMotors(HIGH, LOW, HIGH, LOW); }
void moveBackward() { setMotors(LOW, HIGH, LOW, HIGH); }
void turnLeft()     { setMotors(LOW, HIGH, HIGH, LOW); }
void turnRight()    { setMotors(HIGH, LOW, LOW, HIGH); }
void stopCar() {
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, LOW);
  ledcWrite(ENA_PIN, 0);
  ledcWrite(ENB_PIN, 0);
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);

  ledcAttach(ENA_PIN, PWM_FREQ, PWM_RES);
  ledcAttach(ENB_PIN, PWM_FREQ, PWM_RES);
  stopCar();

  SerialBT.begin("ESP32_Bluetooth_Car");
  Serial.println("Bluetooth Car ready. Pair with 'ESP32_Bluetooth_Car'.");
}

void loop() {
  if (SerialBT.available()) {
    char cmd = SerialBT.read();
    switch (cmd) {
      case 'F': moveForward();  break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft();     break;
      case 'R': turnRight();    break;
      case 'S': stopCar();      break;
      case '0': motorSpeed = 0;   break;
      case '1': motorSpeed = 80;  break;
      case '2': motorSpeed = 100; break;
      case '3': motorSpeed = 120; break;
      case '4': motorSpeed = 140; break;
      case '5': motorSpeed = 160; break;
      case '6': motorSpeed = 180; break;
      case '7': motorSpeed = 200; break;
      case '8': motorSpeed = 220; break;
      case '9': motorSpeed = 240; break;
      case 'q': motorSpeed = 255; break;
      default:  break;
    }
  }
}
