# Ketik "gerah", kipasnya langsung nyala

![HP mengirim kalimat "aku mau tidur, tapi masih gerah", lalu kipas menyala](gambar/remote-kalimat.png)

Coba perhatikan kalimat ini: **"aku mau tidur, tapi masih gerah"**.

Tidak ada kata "kipas". Tidak ada kata "nyala". Tapi kipasnya menyala satu jam, lalu mati sendiri waktu kalian sudah tidur.

Kok ESP32 bisa paham?

## Kenapa ini menarik?

- **Tidak ada perintah yang harus dihafal.** Orang serumah bisa langsung memakainya, dengan bahasa sehari-hari.
- **Tidak perlu memasang aplikasi.** Cukup browser di HP. Malas mengetik? Pakai mikrofon di keyboard.
- **Murah.** Sekitar Rp900 untuk 1.000 kalimat (hitungan Desember 2026, harga bisa berubah).
- **Polanya bisa dipakai lagi.** Hari ini kipas, besok lampu. Cara kerjanya sama.

## Masalahnya: manusia tidak bicara seperti program

Cara yang pertama terpikir biasanya `if`:

```cpp
// contoh saja, tidak dipakai di proyek ini
if (kalimat.indexOf("nyala") >= 0) nyalakan(60);
```

Sekarang coba tiga kalimat ini:

| Kalimat | Maksudnya | Yang dilakukan `if` |
|---|---|---|
| sumuk banget | nyalakan | diam saja, tidak ada kata "nyala" |
| jangan dinyalakan | jangan nyala | **malah menyala**, karena ada kata "nyala" |
| nyalain sampai dua jam lagi | nyala 120 menit | nyala 60 menit, lamanya tidak terbaca |

Bisa ditambal dengan `if` lagi. Lalu ada yang mengetik "panas", "hareudang", "setengah jam aja", dan daftarnya tidak pernah selesai.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Tombol di halaman web, atau kirim `1` dan `0` | cepat, gratis, tidak bisa salah paham | cuma bisa yang ada tombolnya |
| Kata kunci lewat Telegram atau MQTT | bisa dari luar rumah | perintahnya harus persis, dan lewat server orang lain |
| Aplikasi IoT siap pakai | tampilannya sudah jadi | harus ikut aplikasi dan aturan layanannya |
| Speaker pintar | bisa diajak bicara | perlu beli alatnya, dan perangkat kalian harus didukung |

Jujur saja: **kalau kalian cuma perlu nyala dan mati, pakai tombol.** Lebih cepat dan gratis. Proyek ini berguna kalau kalimatnya bebas, dan maksudnya harus ditebak dulu.

## Idenya: AI menerjemahkan, program yang memutuskan

```mermaid
flowchart LR
  A["HP<br/>aku mau tidur,<br/>tapi masih gerah"] -->|Wi-Fi| B["ESP32-C6"]
  B -->|internet| C["DeepSeek<br/>menerjemahkan"]
  C -->|"kipas: nyala, menit: 60"| D["ESP32-C6<br/>memeriksa"]
  D -->|masuk akal| E["Relay nyala<br/>60 menit"]
  D -->|aneh| F["Ditolak<br/>kipas tidak diubah"]
```

1. Kalian menulis kalimat bebas di HP.
2. ESP32-C6 mengirimnya ke DeepSeek. **AI-nya tidak ada di dalam ESP32.**
3. DeepSeek membalas data pendek: `{"kipas":"nyala","menit":60}`.
4. ESP32-C6 memeriksa balasan itu. Masuk akal? Baru relay dinyalakan.

Langkah 4 yang paling penting. AI bisa salah, jadi AI tidak pernah menyentuh relay secara langsung.

Penasaran? Ayo kita buat.

## Yang disiapkan

| Barang | Keterangan |
|---|---|
| Papan relay ESP32-C6 | relay-nya di pin 19, sudah menyatu di papan. Papan lain bisa, lihat [Papan kalian beda?](#papan-kalian-beda) |
| Kabel USB data | kabel yang cuma untuk mengisi daya tidak bisa dipakai |
| Wi-Fi 2,4 GHz | tersambung internet. ESP32-C6 tidak bisa 5 GHz |
| HP atau laptop | di Wi-Fi yang sama |
| Akun DeepSeek | berbayar, isi sedikit saja. Dibuat di langkah 2 |
| Kipas USB | boleh menyusul. Lampu relay di papan sudah cukup untuk belajar |

**Tidak perlu merakit apa-apa dulu.** Kerjakan sampai relay-nya berbunyi klik, baru pasang kipas.

> [!WARNING]
> - **Jangan dipakai untuk kompor, pemanas, atau kunci pintu.** AI bisa salah.
> - **Kipas listrik PLN?** Jangan menyentuh papannya waktu tersambung. Untuk belajar, pakai kipas USB.
> - **Kunci API ikut tersimpan di alat.** Untuk dipakai sendiri tidak apa-apa. Jangan bagikan alat atau file `.bin`-nya.

## Langkah demi langkah

Kerjakan berurutan. Tiap langkah ada tanda berhasilnya. Belum muncul? Jangan lanjut dulu, lihat [Kalau ada masalah](#kalau-ada-masalah).

| Langkah | Hasilnya |
|---|---|
| [0. Pasang alatnya](#0-pasang-alatnya-sekali-saja) | laptop siap |
| [1. Ambil programnya](#1-ambil-programnya) | kodenya ada di laptop |
| [2. Buat kunci DeepSeek](#2-buat-kunci-deepseek) | boleh bertanya ke AI |
| [3. Isi Wi-Fi dan kuncinya](#3-isi-wi-fi-dan-kuncinya) | alat bisa tersambung |
| [4. Upload](#4-upload) | program masuk ke papan |
| [5. Coba](#5-coba) | **klik! relay menyala** |
| [6. Tidak lewat AI](#6-tidak-lewat-ai) | tetap bisa tanpa internet |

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

**Kenapa perlu kunci?** Dari kunci itu DeepSeek tahu saldo siapa yang dipakai. Jadi kunci ini seperti dompet. Jangan masuk ke screenshot, chat, atau GitHub.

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

**Berhasil kalau** nama `secrets.h` berwarna abu-abu di sisi kiri. Artinya Git mengabaikannya.

**Kenapa di file terpisah?** Supaya programnya boleh kalian bagikan di GitHub, tapi password dan kuncinya tetap tinggal di laptop.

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

**Tidak berhasil?** Dua yang paling sering:
- Halamannya tidak terbuka: HP masih memakai data seluler, atau di Wi-Fi yang berbeda.
- Muncul "Saldo habis.": saldo DeepSeek belum diisi.

Browser menulis "Not secure" atau "Tidak aman"? Itu wajar, karena halamannya cuma ada di jaringan rumah kalian dan memakai `http`. Kunci API tidak lewat halaman itu. Dari alat ke DeepSeek tetap memakai `https`.

Kalimat lain yang bisa dicoba:

| Kalimat | Hasilnya |
|---|---|
| gerah | nyala 60 menit |
| sumuk banget | nyala 60 menit |
| nyalain sampai dua jam lagi | nyala 120 menit |
| sudah dingin nih | mati |
| aku berangkat kuliah dulu | mati |
| jangan dinyalakan | mati |
| nyalakan kompor | ditolak |

Malas mengetik? Tekan gambar mikrofon di keyboard HP, lalu bicara.

### 6. Tidak lewat AI

Internet mati? Tekan tombol **BOOT** di papan untuk menyalakan atau mematikan kipas.

**Kenapa perlu tombol?** Alat di rumah tidak boleh lumpuh cuma karena internetnya putus. AI itu tambahan, bukan satu-satunya jalan.

## Bagaimana cara kerjanya?

Sudah jalan? Sekarang lihat isinya. Ada empat bagian yang penting.

### Aturan untuk AI

Di `src/main.cpp`, bagian `ATURAN`. Ini potongannya:

```
Gerah, panas, atau sumuk berarti nyala. Dingin, atau orangnya pergi, berarti mati.
Kalau kalimatnya tidak berhubungan dengan kipas atau udara kamar, jawab {"kipas":"tolak"}.
```

**Kenapa ada "tolak"?** Supaya AI punya jawaban untuk kalimat yang tidak nyambung. Tanpa itu, AI terpaksa memilih antara nyala dan mati.

### Permintaan ke DeepSeek

```cpp
req["response_format"]["type"] = "json_object";
req["temperature"] = 0;
req["max_tokens"] = 60;
```

| Baris | Kenapa ditulis begitu |
|---|---|
| `json_object` | jawabannya berupa data, bukan "Baik, kipas saya nyalakan". Program lebih mudah membacanya |
| `temperature` 0 | kalimat yang sama dijawab sebisa mungkin sama |
| `max_tokens` 60 | jawabannya memang pendek, jadi biayanya ikut dibatasi |

### Pemeriksa jawaban

Di `include/perintah.h`:

```cpp
if (!j["menit"].is<int>()) return p;               // harus angka bulat
int menit = j["menit"];
if (menit < 1 || menit > MENIT_TERLAMA) return p;  // tidak masuk akal
```

**Kenapa diperiksa lagi, padahal aturannya sudah jelas?** Karena aturan untuk AI itu permintaan, bukan jaminan. Kalau AI menjawab "nyala 99999 menit", di sinilah jawaban itu berhenti.

### Batas waktu

```cpp
kipas.mati();  // supaya hitungannya mulai dari nol
kipas.batas(menit * 60UL);
kipas.nyala();
```

**Kenapa waktunya dihitung di ESP32, bukan di AI?** AI cuma dipanggil sekali, waktu kalimatnya dikirim. Sesudah itu internet boleh putus, kipasnya tetap mati tepat waktu.

## Tantangan: jadikan punya kalian

### 1. Ajari bahasa daerah kalian (mudah)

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

### 2. Tambah lampu (sedang)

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

### 3. Tambah sensor suhu (sulit)

Kirim suhu kamar bersama kalimatnya, misalnya `suhu 31 derajat. aku mau tidur`. Lalu tulis di `ATURAN` apa yang harus dilakukan dengan angka itu.

Berhasil membuat sesuatu? Ceritakan di [Issues](https://github.com/hendrieepis/esp32-remote-kalimat/issues). Aku mau lihat.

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
| Satu kata "gerah", 4 kali | selalu menyala 60 menit |
| Tombol BOOT, dan membuka dari HP | belum dicatat |
| Papan selain ESP32-C6 | belum |

## Rujukan

- [Mode JSON DeepSeek](https://api-docs.deepseek.com/guides/json_mode)
- [Harga dan nama model](https://api-docs.deepseek.com/quick_start/pricing/)
- [Kode error](https://api-docs.deepseek.com/quick_start/error_codes/)
- [ArduinoJson](https://arduinojson.org/)
- [RelayAman](https://github.com/hendrieepis/RelayAman), library untuk batas waktunya

Ini program untuk video episode 1 seri **ESP32 + AI**.

Lisensi: [MIT](LICENSE).
