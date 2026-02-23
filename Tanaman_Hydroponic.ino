#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <ESP32Servo.h>

// Definisi pin dan variabel
const int ph_Pin = 34;  // GPIO34 for ESP32 ADC input
const int servo_Pin = 9;  // Pin untuk servo
float Po = 0;
float PH_step;
int nilai_analog_PH;
double TeganganPh;

// Kalibrasi
float PH4 = 3.4;
float PH7 = 2.5;

// Inisialisasi LCD I2C (alamat I2C biasanya 0x27 atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myservo;

void setup() {
  pinMode(ph_Pin, INPUT);
  Serial.begin(115200);  // Higher baud rate for ESP32
  lcd.begin(16, 2);
  lcd.init();
  lcd.backlight();
  myservo.attach(servo_Pin);  // Menghubungkan servo ke pin yang sesuai
}

void loop() {
  nilai_analog_PH = analogRead(ph_Pin);
  
  Serial.print("Nilai ADC Ph: ");
  Serial.println(nilai_analog_PH);
  
  TeganganPh = 3.3 / 4095.0 * nilai_analog_PH;  // ESP32 uses 3.3V reference and 12-bit ADC (0-4095)
  Serial.print("Tegangan PH: ");
  Serial.println(TeganganPh, 3);
  
  PH_step = (PH4 - PH7) / 3;
  Po = 7.00 + ((PH7 - TeganganPh) / PH_step);
  
  Serial.print("Nilai PH Cairan: ");
  Serial.println(Po, 2);
  
  // Tampilkan pada LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nilai ADC: ");
  lcd.print(nilai_analog_PH);
  lcd.setCursor(0, 1);
  lcd.print("PH: ");
  lcd.print(Po, 2);

  // Kontrol servo untuk mengatur pH
  if (Po < 6.5) {
    // pH terlalu asam, tambahkan alkali
    myservo.write(90);  // Posisikan servo untuk menambahkan alkali
  } else if (Po > 7.5) {
    // pH terlalu basa, tambahkan asam
    myservo.write(180);  // Posisikan servo untuk menambahkan asam
  } else {
    // pH dalam rentang yang baik
    myservo.write(0);  // Posisikan servo ke posisi netral
  }

  delay(3000);  // Tunggu selama 3 detik sebelum pembacaan berikutnya
}
