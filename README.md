# Remote kalimat bebas untuk ESP32-C6

![Remote Kipas di HP](docs/gambar/remote-kalimat.png)

Remote kipas yang diperintah dengan kalimat biasa dari browser HP, misalnya "aku mau tidur, tapi masih gerah". DeepSeek menerjemahkan kalimatnya, lalu ESP32-C6 memeriksa jawabannya sebelum menyalakan relay.

**Tutorial lengkap: https://hendrieepis.github.io/esp32-remote-kalimat/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

1. Salin `include/secrets.example.h` menjadi `include/secrets.h`, lalu isi Wi-Fi dan kunci DeepSeek.
2. Jalankan `pio run -t upload`, lalu `pio device monitor`.
3. Buka alamat yang muncul di monitor dari HP di Wi-Fi yang sama.

Baru pertama kali? Ikuti [langkah demi langkah](https://hendrieepis.github.io/esp32-remote-kalimat/langkah/).

**Jangan dipakai untuk kompor, pemanas, atau kunci pintu.** AI bisa salah.

Video: [episode 1 seri ESP32 + AI](https://youtu.be/YQdRQP-s2IA). Lisensi: [MIT](LICENSE).
