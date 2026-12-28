# Smart Cane · Arduino Uno

Prototipe tongkat bantu dengan dua peringatan suara. HC-SR04 mengukur jarak ke benda di depan. TCRT5000 membaca perubahan pantulan permukaan di bawah tongkat. Perbedaan nada membantu membedakan sumber peringatan.

**Status** — Firmware ini saya tulis ulang berdasarkan laporan proyek kelompok. Kode asli dan data mentah 292 sampel tidak disertakan. Hasil pengujian perangkat dalam laporan belum direplikasi dengan firmware ini. Gunakan untuk eksperimen di meja, bukan sebagai satu-satunya alat navigasi.

## Rangkaian

| Komponen | Pin Uno | Fungsi |
|---|---|---|
| HC-SR04 TRIG | D9 | Pulsa pemicu 10 µs |
| HC-SR04 ECHO | D10 | Durasi pantulan |
| TCRT5000 AO | A0 | Nilai analog 0–1023 |
| Sakelar | D2 ke GND | INPUT_PULLUP, aktif saat tertutup |
| Penguat untuk speaker pasif 0,5 W | D8 | Masukan sinyal audio ke penguat |
| LED bawaan | D13 | Indikator aktif |

Gunakan catu 5 V yang sesuai untuk kedua modul sensor dan satukan GND. Hubungkan speaker ke keluaran penguat. Sakelar D2 mengendalikan program, sedangkan daya papan tetap terhubung. Wadah elektronik pada prototipe berukuran 10 × 10 × 5 cm.

## Menjalankan

1. Buka [SmartCane.ino](SmartCane/SmartCane.ino) di Arduino IDE. Pilih **Arduino Uno** dan port USB, lalu tekan **Upload**.
2. Buka Serial Monitor pada **9600 baud**. Tutup sakelar D2. Amati jarak, nilai IR, kedua indikator deteksi, dan frekuensi setiap dua detik.
3. Alternatif dengan PlatformIO dari direktori utama, jalankan `pio run -e uno`, lalu `pio run -e uno -t upload`.

## Uji meja dan kalibrasi

| Masukan | Respons yang diharapkan |
|---|---|
| Jarak 150 cm atau lebih, IR ≤ 300 | Tanpa nada |
| Jarak 149 cm, IR ≤ 300 | 1000 Hz, makin rapat saat benda mendekat |
| IR 301 atau lebih | 400 Hz cepat, termasuk saat kedua sensor terpicu |
| Tidak ada pantulan ultrasonik | NO_ECHO, kondisi depan belum diketahui |
| Sakelar terbuka | Suara dan LED mati |

Uji dengan benda datar di depan sensor. Bandingkan pembacaan IR di atas permukaan terang, gelap, dan tepi meja tanpa menggerakkan pengguna. Nilai IR menunjukkan pantulan, bukan kedalaman lubang. Sesuaikan `IR_LIMIT` dan arah perbandingan bila karakter modul berbeda.

Laporan menetapkan pin, ambang, kedua nada, dan interval serial. Versi ini memilih prioritas peringatan permukaan, interval pengukuran 70 ms, batas tunggu echo 25 ms dan durasi nada 80 ms. Sensor detak jantung tidak disertakan karena integrasinya belum berhasil pada prototipe kelompok.
