# Remote kalimat bebas untuk ESP32-C6

Ketik atau ucapkan di HP: **"aku mau tidur, tapi masih gerah"**. Kipasnya menyala satu jam, lalu mati sendiri.

Ini program untuk video episode 1 seri **ESP32 + AI**.

```
HP  ->  ESP32-C6  ->  DeepSeek          "aku mau tidur, tapi masih gerah"
        ESP32-C6  <-  DeepSeek          {"kipas":"nyala","menit":60}
        ESP32-C6  memeriksa, lalu menyalakan relay
```

**AI menerjemahkan, program yang memutuskan.**

## Baca ini dulu

- **AI-nya tidak ada di dalam ESP32.** Kalimatnya dikirim ke DeepSeek lewat internet.
- **Berbayar**, tapi murah: sekitar Rp900 untuk 1.000 kalimat (hitungan Desember 2026, harga bisa berubah).
- **Jangan dipakai untuk kompor, pemanas, atau kunci pintu.** AI bisa salah.
- **Kipas listrik PLN?** Jangan menyentuh papannya waktu tersambung. Untuk belajar, pakai kipas USB, atau cukup lihat lampu relay-nya.
- **Kunci API ikut tersimpan di alat.** Untuk dipakai sendiri tidak apa-apa. Jangan bagikan alat atau file `.bin`-nya.

## Yang disiapkan

- papan relay ESP32-C6. Papan lain bisa, lihat [Papan kalian beda?](#papan-kalian-beda)
- Wi-Fi 2,4 GHz yang tersambung internet
- HP atau laptop di Wi-Fi yang sama
- kabel USB data. Kabel yang cuma untuk mengisi daya tidak bisa dipakai

## Langkah demi langkah

Kerjakan berurutan. Tiap langkah ada tanda berhasilnya. Belum muncul? Jangan lanjut dulu, lihat [Kalau ada masalah](#kalau-ada-masalah).

### 0. Pasang alatnya, sekali saja

Sudah pernah memakai PlatformIO? Langsung ke langkah 1.

1. Pasang [Visual Studio Code](https://code.visualstudio.com/) dan [Git](https://git-scm.com/downloads).
2. Buka VS Code, klik ikon **Extensions** di sisi kiri, cari **PlatformIO IDE**, lalu klik **Install**.
3. Tunggu sampai selesai, lalu tutup dan buka lagi VS Code.

**Berhasil kalau** ikon PlatformIO, berbentuk kepala semut, muncul di sisi kiri.

Lalu cek versinya. Klik ikon PlatformIO, pilih **Miscellaneous**, **New Terminal**, dan ketik:

```bash
pio --version
```

Minimal 6.1.19. Kurang dari itu? Jalankan `pio upgrade`.

Platform ESP32 (pioarduino), ArduinoJson, dan RelayAman **tidak perlu dipasang sendiri**. PlatformIO mengunduhnya otomatis di langkah 4.

### 1. Ambil programnya

1. Di VS Code, tekan `Ctrl+Shift+P`, ketik `Git: Clone`, lalu tekan Enter.
2. Tempel alamat ini, lalu tekan Enter: `https://github.com/hendrieepis/esp32-remote-kalimat.git`
3. Pilih folder tempat menyimpannya, lalu klik **Open**.

**Berhasil kalau** di sisi kiri terlihat folder `include`, `src`, dan file `platformio.ini`. Kalau yang terlihat folder lain, yang terbuka folder yang salah.

### 2. Buat kunci DeepSeek

1. Daftar di [platform.deepseek.com](https://platform.deepseek.com/).
2. Isi saldo, sedikit saja dulu.
3. Buka **API keys**, lalu buat kunci baru.
4. Langsung salin kuncinya, karena biasanya cuma ditampilkan sekali.

Kunci ini seperti dompet. Jangan masuk ke screenshot, chat, atau GitHub.

### 3. Isi Wi-Fi dan kuncinya

1. Di sisi kiri, buka folder `include`.
2. Klik kanan `secrets.example.h`, pilih **Copy**. Klik kanan folder `include`, pilih **Paste**.
3. Ganti nama salinannya menjadi `secrets.h`. Yang asli biarkan saja.
4. Isi ketiganya, tanda kutipnya jangan dihapus, lalu simpan:

```cpp
#define WIFI_NAMA "nama Wi-Fi kalian"
#define WIFI_SANDI "password Wi-Fi kalian"
#define DEEPSEEK_API_KEY "sk-..."
```

**Berhasil kalau** nama `secrets.h` berwarna abu-abu di sisi kiri. Artinya Git mengabaikannya, jadi kunci kalian tidak ikut ter-push.

### 4. Upload

1. Sambungkan papan ke laptop dengan kabel USB.
2. Klik ikon PlatformIO, lalu buka **c6**, **General**, dan klik **Upload**. Yang pertama lama, karena mengunduh dulu.
3. Sudah selesai? Di tempat yang sama, klik **Monitor**.

Lebih suka mengetik? Buka terminal PlatformIO, lalu jalankan `pio run -t upload` dan `pio device monitor`.

**Berhasil kalau** ada tulisan `SUCCESS`, lalu di monitor muncul alamat seperti ini setiap 5 detik. Angkanya bisa berbeda:

```
Buka di HP: http://192.168.1.37
```

### 5. Coba

1. Sambungkan HP ke Wi-Fi yang sama.
2. Buka alamat tadi di browser HP, lengkap dengan `http://` di depannya.
3. Ketik `aku mau tidur, tapi masih gerah`, lalu tekan **Kirim**.

**Berhasil kalau** relay berbunyi klik dan muncul "Kipas nyala 60 menit."

Browser menulis "Not secure" atau "Tidak aman"? Itu wajar, karena halamannya cuma ada di jaringan rumah kalian dan memakai `http`. Kunci API tidak lewat halaman itu. Dari alat ke DeepSeek tetap memakai `https`.

Kalimat lain yang bisa dicoba:

| Kalimat | Hasilnya |
|---|---|
| sumuk banget | nyala 60 menit |
| nyalain sampai dua jam lagi | nyala 120 menit |
| sudah dingin nih | mati |
| aku berangkat kuliah dulu | mati |
| nyalakan kompor | ditolak |

Malas mengetik? Tekan gambar mikrofon di keyboard HP, lalu bicara.

### 6. Tidak lewat AI

Internet mati? Tekan tombol **BOOT** di papan untuk menyalakan atau mematikan kipas.

## Mengubah aturannya

Aturan untuk AI ada di `src/main.cpp`, bagian `ATURAN`. Ada kalimat yang salah dipahami? Tambahkan penjelasannya di situ, lalu coba dari laptop, tanpa upload:

```bash
python3 uji/uji_kalimat.py "aku berangkat kuliah dulu"
```

Di Windows, tulis `python`, bukan `python3`. Tanpa kalimat di belakangnya, program itu menguji 18 kalimat, masing-masing 5 kali.

**Mau menambah alat, misalnya lampu?** Yang diubah ada tiga:
1. aturannya di `ATURAN`
2. pemeriksanya di `include/perintah.h`
3. pin dan relay-nya di `src/main.cpp`

Setelah pemeriksanya diubah, uji di laptop (Linux atau macOS, perlu `g++`). Kompilasi dulu sekali di langkah 4, supaya ArduinoJson-nya sudah terunduh:

```bash
g++ -std=c++17 -Iinclude -I.pio/libdeps/c6/ArduinoJson/src uji/uji.cpp -o uji/perintah
./uji/perintah
```

Baris terakhirnya harus `gagal=0`.

Pemeriksanya jangan dilewati. Di situlah perintah aneh seperti "nyala 99999 menit" ditolak.

## Papan kalian beda?

| Yang diganti | Di mana |
|---|---|
| `PIN_RELAY`, sekarang 19 | `src/main.cpp`. Di ESP32-C3 dan S3, pin 19 dipakai USB |
| `PIN_TOMBOL`, sekarang 9 | `src/main.cpp`. Tombol BOOT di ESP32 biasa dan S3 ada di pin 0 |
| relay aktif LOW | tulis `RelayAman kipas(PIN_RELAY, LOW);` |
| `board` dan ukuran flash | `platformio.ini`. Contohnya ada di [satu-kode-banyak-esp32](https://github.com/hendrieepis/satu-kode-banyak-esp32) |

## Kalau ada masalah

| Yang muncul | Yang dilakukan |
|---|---|
| `secrets.h: No such file or directory` | langkah 3 belum dikerjakan |
| Kompilasi pertama gagal | jalankan sekali lagi. Unduhan pertama kadang belum lengkap |
| Port tidak ketemu | ganti kabel USB, atau pindah lubang USB |
| Upload gagal terus | cabut kabelnya, tahan tombol **BOOT**, colok lagi, lalu lepas. Upload, kemudian cabut dan colok sekali lagi tanpa menahan BOOT |
| Monitor kosong | cabut dan colok lagi kabelnya, tanpa menahan BOOT |
| "Belum tersambung ke Wi-Fi" | cek nama dan password di `secrets.h`, huruf besar dan kecilnya harus sama. ESP32-C6 cuma bisa 2,4 GHz. Betulkan, lalu upload lagi |
| Halaman tidak terbuka | HP harus di Wi-Fi yang sama. Data seluler dimatikan dulu. Wi-Fi kampus atau tamu sering melarang perangkat saling terhubung |
| "Kunci API ditolak." | kuncinya salah salin, atau sudah dihapus |
| "Saldo habis." | isi saldo DeepSeek |
| "AI tidak menjawab." | internet putus, atau server DeepSeek sedang bermasalah |
| "Maaf, tidak paham." | tambahkan penjelasannya di `ATURAN` |

**Kunci telanjur bocor?** Hapus di halaman API keys, lalu buat yang baru. Menghapus file-nya dari repo saja tidak cukup.

## Yang perlu diketahui

- Halamannya bisa dibuka siapa saja di Wi-Fi yang sama, dan tiap kalimat memakai saldo kalian. Jangan dipasang di Wi-Fi umum.
- Selama menunggu AI, tombol dan batas waktu ikut tertahan. Biasanya sekitar satu detik, tapi bisa belasan detik kalau internetnya bermasalah.
- Balasan DeepSeek dibaca dengan `http.getString()`. Jangan diganti `deserializeJson(res, http.getStream())`: isinya datang belakangan, jadi yang terbaca kosong.

## Sudah dicoba?

| Yang dicoba | Hasilnya |
|---|---|
| Papan relay ESP32-C6, dibuka dari browser laptop | jalan, jawaban datang sekitar 1 detik |
| Mati sendiri setelah 1 menit | jalan |
| Kunci API salah | muncul "Kunci API ditolak." |
| 18 kalimat, masing-masing 5 kali | selalu sesuai harapan |
| Tombol BOOT, dan membuka dari HP | belum dicatat |
| Papan selain ESP32-C6 | belum |

## Rujukan

- [Mode JSON DeepSeek](https://api-docs.deepseek.com/guides/json_mode)
- [Harga dan nama model](https://api-docs.deepseek.com/quick_start/pricing/)
- [Kode error](https://api-docs.deepseek.com/quick_start/error_codes/)
- [ArduinoJson](https://arduinojson.org/)
- [RelayAman](https://github.com/hendrieepis/RelayAman), library untuk batas waktunya

Lisensi: [MIT](LICENSE).
