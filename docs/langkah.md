# Langkah demi langkah

Kerjakan berurutan. Tiap langkah ada tanda berhasilnya. Belum muncul? Jangan lanjut dulu, lihat [Kalau ada masalah](masalah.md).

| Langkah | Hasilnya |
|---|---|
| [0. Pasang alatnya](#0-pasang-alatnya-sekali-saja) | laptop siap |
| [1. Ambil programnya](#1-ambil-programnya) | kodenya ada di laptop |
| [2. Buat kunci DeepSeek](#2-buat-kunci-deepseek) | boleh bertanya ke AI |
| [3. Isi Wi-Fi dan kuncinya](#3-isi-wi-fi-dan-kuncinya) | alat bisa tersambung |
| [4. Upload](#4-upload) | program masuk ke papan |
| [5. Coba](#5-coba) | **klik! relay menyala** |
| [6. Tidak lewat AI](#6-tidak-lewat-ai) | tetap bisa tanpa internet |

## 0. Pasang alatnya, sekali saja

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

## 1. Ambil programnya

1. Di VS Code, tekan `Ctrl+Shift+P`, ketik `Git: Clone`, lalu tekan Enter.
2. Tempel alamat ini, lalu tekan Enter: `https://github.com/hendrieepis/esp32-remote-kalimat.git`
3. Pilih folder tempat menyimpannya, lalu klik **Open**.

**Berhasil kalau** di sisi kiri terlihat folder `include`, `src`, dan file `platformio.ini`. Kalau yang terlihat folder lain, yang terbuka folder yang salah.

## 2. Buat kunci DeepSeek

1. Daftar di [platform.deepseek.com](https://platform.deepseek.com/).
2. Isi saldo, sedikit saja dulu.
3. Buka **API keys**, lalu buat kunci baru.
4. Langsung salin kuncinya, karena biasanya cuma ditampilkan sekali.

**Kenapa perlu kunci?** Dari kunci itu DeepSeek tahu saldo siapa yang dipakai. Jadi kunci ini seperti dompet. Jangan masuk ke screenshot, chat, atau GitHub.

## 3. Isi Wi-Fi dan kuncinya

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

## 4. Upload

1. Sambungkan papan ke laptop dengan kabel USB.
2. Klik ikon PlatformIO, lalu buka **c6**, **General**, dan klik **Upload**. Yang pertama lama, karena mengunduh dulu.
3. Sudah selesai? Di tempat yang sama, klik **Monitor**.

Lebih suka mengetik? Buka terminal PlatformIO, lalu jalankan `pio run -t upload` dan `pio device monitor`.

**Berhasil kalau** ada tulisan `SUCCESS`, lalu di monitor muncul alamat seperti ini setiap 5 detik. Angkanya bisa berbeda:

```
Buka di HP: http://192.168.1.37
```

## 5. Coba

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

## 6. Tidak lewat AI

Internet mati? Tekan tombol **BOOT** di papan untuk menyalakan atau mematikan kipas.

**Kenapa perlu tombol?** Alat di rumah tidak boleh lumpuh cuma karena internetnya putus. AI itu tambahan, bukan satu-satunya jalan.

Sudah jalan? Lihat [cara kerjanya](cara-kerja.md), atau langsung coba [tantangannya](tantangan.md).
