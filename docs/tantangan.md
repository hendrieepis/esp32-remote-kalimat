# Tantangan: jadikan punya kalian

## 1. Ajari bahasa daerah kalian (mudah)

"Hareudang euy" ternyata sudah dipahami. Tapi waktu kucoba "ongkep", jawabannya malah ditolak. Coba sendiri dari laptop, tanpa upload:

```bash
python3 uji/uji_kalimat.py "ongkep"
```

```
{"kipas":"tolak"}
```

Di Windows, tulis `python`, bukan `python3`.

Sekarang buka `ATURAN` di `src/main.cpp`, lalu tambahkan katanya:

```
Gerah, panas, sumuk, atau ongkep berarti nyala.
```

Simpan, lalu jalankan lagi perintah tadi. Jawabannya berubah menjadi `{"kipas":"nyala","menit":60}`. Cuma menambah satu kata, bukan menambah `if`. Kalau sudah benar, baru upload.

Di rumah kalian bilangnya apa?

Tanpa kalimat di belakangnya, program itu menguji 18 kalimat, masing-masing 5 kali. Jalankan setiap habis mengubah aturan, supaya kalimat lama tidak ikut rusak.

## 2. Tambah lampu (sedang)

Yang diubah ada tiga:

1. aturannya di `ATURAN`
2. pemeriksanya di `include/perintah.h`
3. pin dan relay-nya di `src/main.cpp`

Setelah pemeriksanya diubah, uji di laptop (Linux atau macOS, perlu `g++`). Kompilasi dulu sekali di langkah 4, supaya ArduinoJson-nya sudah terunduh:

```bash
g++ -std=c++17 -Iinclude -I.pio/libdeps/c6/ArduinoJson/src uji/uji.cpp -o uji/perintah
./uji/perintah
```

Baris terakhirnya harus `gagal=0`. Pemeriksanya jangan dilewati.

## 3. Tambah sensor suhu (sulit)

Kirim suhu kamar bersama kalimatnya, misalnya `suhu 31 derajat. aku mau tidur`. Lalu tulis di `ATURAN` apa yang harus dilakukan dengan angka itu.

Berhasil membuat sesuatu? Ceritakan di [Issues](https://github.com/hendrieepis/esp32-remote-kalimat/issues). Aku mau lihat.
