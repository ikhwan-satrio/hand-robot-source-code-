#include <AccelStepper.h>
#include <ESP32Servo.h>

// ===== KONEKSI SERIAL KE ARDUINO =====
// RX2 = GPIO 16 (Hubungkan ke TX pin 1 Arduino Uno)
// TX2 = GPIO 17 (Opsional, jika butuh kirim balik ke Arduino)
#define RX_PIN 16
#define TX_PIN 17

// ===== DEFINISI PIN 4 MOTOR STEPPER (Langsung ke ULN2003) =====
// Stepper 1
const int m1_p1 = 12, m1_p2 = 14, m1_p3 = 27, m1_p4 = 26;
// Stepper 2
const int m2_p1 = 25, m2_p2 = 33, m2_p3 = 32, m2_p4 = 4;
// Stepper 3
const int m3_p1 = 18, m3_p2 = 19, m3_p3 = 21, m3_p4 = 22;
// Stepper 4 (Pin output aman di ESP32)
const int m4_p1 = 23, m4_p2 = 5,  m4_p3 = 2,  m4_p4 = 15;

// ===== DEFINISI PIN SERVO =====
Servo myServo;
const int servoPin = 13;

// Instance AccelStepper (Mode FULL4WIRE standar, urutan pin IN1, IN3, IN2, IN4 untuk ULN2003)
AccelStepper stepper1(AccelStepper::FULL4WIRE, m1_p1, m1_p3, m1_p2, m1_p4);
AccelStepper stepper2(AccelStepper::FULL4WIRE, m2_p1, m2_p3, m2_p2, m2_p4);
AccelStepper stepper3(AccelStepper::FULL4WIRE, m3_p1, m3_p3, m3_p2, m3_p4);
AccelStepper stepper4(AccelStepper::FULL4WIRE, m4_p1, m4_p3, m4_p2, m4_p4);

void setup() {
  Serial.begin(115200);                               // Serial Monitor untuk debugging ESP32
  Serial2.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);    // Komunikasi Serial dengan Arduino Uno

  // Setup Servo (alokasikan timer PWM ESP32 jika perlu)
  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50); // Standar servo 50Hz
  myServo.attach(servoPin, 500, 2400);

  // Konfigurasi Kecepatan & Akselerasi Stepper
  stepper1.setMaxSpeed(800.0); stepper1.setAcceleration(400.0);
  stepper2.setMaxSpeed(800.0); stepper2.setAcceleration(400.0);
  stepper3.setMaxSpeed(800.0); stepper3.setAcceleration(400.0);
  stepper4.setMaxSpeed(800.0); stepper4.setAcceleration(400.0);

  Serial.println("ESP32 Ready, waiting for Arduino data...");
}

void loop() {
  // 1. Cek apakah ada data masuk dari Arduino Uno via Serial2
  if (Serial2.available()) {
    String incomingData = Serial2.readStringUntil('\n');
    incomingData.trim(); // Bersihkan karakter newline/spasi

    // Parsing string format CSV: "val1,val2,val3,val4,valServo"
    // Jika Arduino masih mengirim 4 nilai ("val1,val2,val3,val4"), nilai ke-5 otomatis 0
    int vals[5] = {0, 0, 0, 0, 0};
    int startIdx = 0;
    for (int i = 0; i < 5; i++) {
      int commaIdx = incomingData.indexOf(',', startIdx);
      if (commaIdx == -1) {
        vals[i] = incomingData.substring(startIdx).toInt();
        break;
      } else {
        vals[i] = incomingData.substring(startIdx, commaIdx).toInt();
        startIdx = commaIdx + 1;
      }
    }

    int pot1     = vals[0];
    int pot2     = vals[1];
    int pot3     = vals[2];
    int pot4     = vals[3];
    int potServo = vals[4];

    // Mapping nilai potensiometer Arduino (0-1023) ke Target Aktuator
    long target1     = map(pot1, 0, 1023, 0, 4096);     // Stepper 1 (1 putaran penuh)
    long target2     = map(pot2, 0, 1023, 0, 4096);     // Stepper 2 (1 putaran penuh)
    long target3     = map(pot3, 0, 1023, 0, 4096);     // Stepper 3 (1 putaran penuh)
    long target4     = map(pot4, 0, 1023, 0, 4096);     // Stepper 4 (1 putaran penuh)
    int  targetServo = map(potServo, 0, 1023, 0, 180);  // Servo (0 - 180 derajat)

    // Set target perpindahan motor & servo
    stepper1.moveTo(target1);
    stepper2.moveTo(target2);
    stepper3.moveTo(target3);
    stepper4.moveTo(target4);
    myServo.write(targetServo);
  }

  // 2. Jalankan pergerakan stepper secara non-blocking
  stepper1.run();
  stepper2.run();
  stepper3.run();
  stepper4.run();
}
