# Kotak Pos Bunyi Saat Ada Surat — ESP32 + Sensor IR + Buzzer

Surat datang ke kotak pos, kamu tahunya tiga hari kemudian? Kotak pos ini
bunyi sendiri begitu ada surat masuk — kamu dengar dari dalam rumah, tanpa
harus bolak-balik mengecek kotak.

Video Short: https://youtube.com/shorts/h4xyhXAQpkM

## Cara kerja

Sensor inframerah FC-51 (KY-032) dipasang di dalam kotak pos, menghadap ke
arah jatuhnya surat. Saat kotak kosong, keluaran sensor HIGH. Begitu surat
masuk dan menutupi sensor, keluarannya berubah LOW. ESP32 mendeteksi
transisi HIGH ke LOW itu, lalu:

1. Membunyikan buzzer aktif 3 kali (masing-masing 150 ms).
2. Menyalakan LED bawaan ESP32 (GPIO2) selama 2 detik.
3. Menaikkan penghitung surat dan mencetak jumlahnya ke Serial (115200).

Karena surat yang sudah masuk tetap menutupi sensor, alat baru siaga lagi
setelah sensor kembali HIGH — yaitu setelah surat diambil dari kotak.
Jadi satu surat hanya dibunyikan satu kali, tidak berulang-ulang.

## Wiring

| Komponen | Pin komponen | Pin ESP32 | Keterangan |
|---|---|---|---|
| Sensor IR FC-51 | VCC | 3V3 | Catu 3,3 V |
| Sensor IR FC-51 | GND | GND | |
| Sensor IR FC-51 | OUT | GPIO25 | Aktif LOW saat ada objek |
| Buzzer aktif 5 V | + | VIN (5 V) | Lewat kolektor 2N2222, bukan langsung GPIO |
| Buzzer aktif 5 V | − | Kolektor 2N2222 | |
| Transistor 2N2222 | Basis | GPIO26 via resistor 1 kΩ | |
| Transistor 2N2222 | Emitor | GND | |
| LED bawaan | — | GPIO2 | Menyala 2 detik tiap surat baru |

Skema lengkap: [schematic.png](schematic.png)

## Hitungan

- **Jarak deteksi sensor:** 2–30 cm, diatur lewat trimpot di modul FC-51.
  Pasang sensor menghadap ke arah jatuhnya surat, dalam jarak itu.
- **Resistor basis transistor:** buzzer aktif 5 V menarik arus sekitar
  30 mA — terlalu besar untuk pin GPIO ESP32 (batas sekitar 12 mA per
  pin), jadi buzzer disaklar lewat transistor NPN 2N2222. Arus basis
  (3,3 − 0,7) / 1000 = **2,6 mA**; dengan hFE minimum 2N2222 sekitar
  100, transistor mampu mengalirkan sampai sekitar 260 mA — jauh di
  atas beban buzzer 30 mA.
- **Waktu deteksi:** surat yang masuk kotak ketahuan dalam waktu kurang
  dari 1 detik (baca sensor tiap 50 ms).

## Konfigurasi

Tidak ada konfigurasi yang perlu diubah. Yang bisa disesuaikan di
`KotakPosSuratESP32.ino`:

- `JUMLAH_BUNYI` (3) — berapa kali buzzer berbunyi tiap surat baru.
- `DURASI_BUNYI_MS` (150) dan `JEDA_BUNYI_MS` (150) — panjang dan jeda
  tiap bunyi.
- `DURASI_LED_MS` (2000) — berapa lama LED bawaan menyala.

## Cara pakai

1. Rangkai sesuai skema, lalu upload sketch ke ESP32 DevKit.
2. Buka Serial Monitor (115200) — muncul "Kotak pos surat siap."
3. Pasang sensor di dalam kotak pos, menghadap ke arah jatuhnya surat.
4. Masukkan surat: buzzer berbunyi 3 kali, LED menyala, Serial
   mencetak "Surat masuk! Jumlah surat hari ini: 1".
5. Ambil suratnya: alat siaga lagi untuk surat berikutnya.

## Peringatan

- **Jangan sambung buzzer langsung ke pin GPIO** — arusnya sekitar
  30 mA, melebihi batas pin ESP32 dan bisa merusak mikrokontroler.
  Selalu lewat transistor seperti di skema.
- Sensor IR bekerja dengan pantulan cahaya inframerah: surat yang
  sangat gelap atau mengkilap bisa terdeteksi lebih dekat dari
  biasanya — atur trimpot sampai deteksinya stabil.
- Jangan pasang sensor menghadap langsung ke sinar matahari — cahaya
  matahari mengandung inframerah kuat dan bisa mengacaukan deteksi.
- Kalau surat kedua masuk sebelum surat pertama diambil, surat kedua
  tidak dibunyikan lagi (sensor masih tertutup) — ambil dulu suratnya
  supaya alat siaga kembali.

## Angka compile (terverifikasi)

- Board: ESP32 DevKit (esp32:esp32:esp32), ESP32 core 4.0.0,
  arduino-cli 1.6.0.
- Sketch memakai 291.913 byte (22%) dari program storage
  (maksimum 1.310.720 byte).
- Variabel global memakai 23.216 byte (7%) dari dynamic memory
  (maksimum 327.680 byte).
- Tidak memakai library eksternal.

## Lisensi

MIT — lihat [LICENSE](LICENSE).
