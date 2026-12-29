# Kalau ada masalah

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
