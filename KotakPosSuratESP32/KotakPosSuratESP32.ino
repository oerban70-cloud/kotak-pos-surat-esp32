/*
 * Video YouTube (Short): https://youtube.com/shorts/h4xyhXAQpkM
 * Channel: Sagalana — https://www.youtube.com/@sagalana8347
 */

// KotakPosSuratESP32.ino
// Kotak pos bunyi saat ada surat masuk — ESP32 + sensor IR FC-51/KY-032 + buzzer aktif.
// Cara kerja: sensor IR dipasang di dalam kotak pos menghadap ke arah jatuhnya
// surat. Saat tidak ada surat, pantulan IR dari dinding kotak jauh / tidak ada,
// keluaran sensor HIGH. Begitu surat masuk dan menutupi sensor, keluaran
// berubah LOW. ESP32 mendeteksi transisi HIGH -> LOW itu, membunyikan buzzer
// tiga kali, menyalakan LED bawaan, dan menaikkan penghitung surat.
// Alat baru siaga lagi setelah sensor kembali HIGH (surat diambil dari kotak).
//
// Wiring (lihat schematic.png):
//   Sensor IR FC-51/KY-032 : VCC -> 3V3, GND -> GND, OUT -> GPIO 25
//   Buzzer aktif 5 V        : + -> kolektor 2N2222, - -> GND
//   Transistor 2N2222       : basis -> GPIO 26 lewat resistor 1 kOhm,
//                             emitor -> GND, kolektor -> buzzer (-)
//   Buzzer dicatu 5 V dari pin VIN ESP32 (5 V dari USB)
//   LED bawaan ESP32        : GPIO 2
//
// Hitungan transistor (lihat README): arus basis (3,3 - 0,7) / 1000 = 2,6 mA,
// cukup untuk menjenuhkan 2N2222 (hFE min ~100) pada beban buzzer ~30 mA.
// Jangan sambung buzzer langsung ke GPIO — arusnya melebihi batas pin ESP32.

const int PIN_SENSOR_IR = 25;   // OUT sensor IR (aktif LOW saat ada objek)
const int PIN_BUZZER    = 26;   // Basis transistor 2N2222 (HIGH = buzzer bunyi)
const int PIN_LED       = 2;    // LED bawaan ESP32

const int JUMLAH_BUNYI      = 3;     // Bunyi 3x tiap surat baru
const int DURASI_BUNYI_MS   = 150;   // Lama tiap bunyi
const int JEDA_BUNYI_MS     = 150;   // Jeda antar bunyi
const int DURASI_LED_MS     = 2000;  // LED menyala 2 detik tiap surat baru
const int WAKTU_BACA_MS     = 50;    // Jeda baca sensor (debounce sederhana)

unsigned long jumlahSurat = 0;  // Penghitung surat sejak alat dinyalakan
bool sensorSiaga = true;        // true = menunggu surat baru (sensor HIGH)
unsigned long ledMatiPada = 0;  // Waktu LED boleh dimatikan lagi

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SENSOR_IR, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_LED, LOW);
  Serial.println("Kotak pos surat siap. Menunggu surat masuk...");
}

void loop() {
  int sensor = digitalRead(PIN_SENSOR_IR);

  // Transisi HIGH -> LOW = surat baru masuk (sensor tertutup surat).
  if (sensor == LOW && sensorSiaga) {
    sensorSiaga = false;
    jumlahSurat++;
    bunyikanBuzzer();
    digitalWrite(PIN_LED, HIGH);
    ledMatiPada = millis() + DURASI_LED_MS;
    Serial.print("Surat masuk! Jumlah surat hari ini: ");
    Serial.println(jumlahSurat);
  }

  // Surat diambil (sensor kembali HIGH) = alat siaga lagi untuk surat berikut.
  if (sensor == HIGH && !sensorSiaga) {
    sensorSiaga = true;
    Serial.println("Kotak kosong lagi, siaga menunggu surat berikut.");
  }

  // Matikan LED setelah waktunya habis.
  if (digitalRead(PIN_LED) == HIGH && millis() >= ledMatiPada) {
    digitalWrite(PIN_LED, LOW);
  }

  delay(WAKTU_BACA_MS);
}

// Bunyi buzzer sebanyak JUMLAH_BUNYI kali (bip pendek berulang).
void bunyikanBuzzer() {
  for (int i = 0; i < JUMLAH_BUNYI; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(DURASI_BUNYI_MS);
    digitalWrite(PIN_BUZZER, LOW);
    delay(JEDA_BUNYI_MS);
  }
}
