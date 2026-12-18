#include <Servo.h>

// --- DEKLARASI PIN ---
// Sensor 1: Pembuka Tutup (Luar)
const int TRIG_LUAR = 2;
const int ECHO_LUAR = 3;

// Sensor 2: Pendeteksi Penuh (Dalam)
const int TRIG_DALAM = 4;
const int ECHO_DALAM = 5;

// Aktuator & Indikator
const int BUZZER_PIN = 8;
const int SERVO_PIN  = 9;

// --- AMBANG BATAS & KONFIGURASI (Bisa Disesuaikan) ---
const int JARAK_BUKA_CM  = 20; // Tutup terbuka jika tangan berjarak <=  cm
const int JARAK_PENUH_CM = 15;  // Buzzer berbunyi jika sampah mendekati sensor <=  cm
const int SUDUT_TUTUP    = 0;  // Posisi derajat servo saat tutup rapat
const int SUDUT_BUKA     = 120; // Posisi derajat servo saat tutup terbuka

Servo servoTutup;

void setup() {
  // Inisialisasi Serial Monitor untuk Pemantauan Data (Debugging)
  Serial.begin(9600);

  // Konfigurasi Pin Sensor 1
  pinMode(TRIG_LUAR, OUTPUT);
  pinMode(ECHO_LUAR, INPUT);

  // Konfigurasi Pin Sensor 2
  pinMode(TRIG_DALAM, OUTPUT);
  pinMode(ECHO_DALAM, INPUT);

  // Konfigurasi Pin Buzzer & Servo
  pinMode(BUZZER_PIN, OUTPUT);
  servoTutup.attach(SERVO_PIN);

  // Kondisi Awal Rangkaian
  servoTutup.write(SUDUT_TUTUP);
  digitalWrite(BUZZER_PIN, LOW);
  
  delay(1000); // Jeda awal stabilisasi sistem
}

void loop() {
  // 1. Baca Jarak Sensor Luar (Pembuka Tutup)
  long jarakLuar = hitungJarak(TRIG_LUAR, ECHO_LUAR);
  
  // Jeda 30ms untuk mencegah efek pantulan gelombang ultrasonik antar sensor (crosstalk)
  delay(30); 

  // 2. Baca Jarak Sensor Dalam (Pendeteksi Penuh)
  long jarakDalam = hitungJarak(TRIG_DALAM, ECHO_DALAM);

  // --- TAMPILKAN DATA KE SERIAL MONITOR ---
  Serial.print("Jarak Luar: ");
  Serial.print(jarakLuar);
  Serial.print(" cm | Jarak Dalam: ");
  Serial.print(jarakDalam);
  Serial.println(" cm");

  // --- LOGIKA 1: OTOMASI TUTUP SAMPAH (SERVO) ---
  if (jarakLuar > 0 && jarakLuar <= JARAK_BUKA_CM) {
    servoTutup.write(SUDUT_BUKA); // Buka tutup tempat sampah
    delay(3000);                  // Biarkan terbuka selama 3 detik
  } else {
    servoTutup.write(SUDUT_TUTUP); // Kembalikan ke posisi tertutup
  }

  // --- LOGIKA 2: PERINGATAN SAMPAH PENUH (BUZZER) ---
  if (jarakDalam > 0 && jarakDalam <= JARAK_PENUH_CM) {
    digitalWrite(BUZZER_PIN, HIGH); // Nyalakan alarm buzzer
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Matikan buzzer
  }

  delay(100); // Jeda pembacaan siklus berikutnya
}

// --- FUNGSI BANTUAN PENGHITUNG JARAK HC-SR04 ---
long hitungJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Mengukur durasi pantulan pulsa HIGH pada pin ECHO (timeout 30ms = max ~5 meter)
  long durasi = pulseIn(echoPin, HIGH, 30000);
  
  if (durasi == 0) {
    return 999; // Kembalikan angka tinggi jika sensor melampaui waktu ukur (timeout)
  }

  // Menghitung jarak dalam centimeter (kecepatan suara = 0.0343 cm/us dibagi 2)
  return durasi * 0.0343 / 2;
}