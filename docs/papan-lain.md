# Papan kalian beda?

| Yang diganti | Di mana |
|---|---|
| `PIN_RELAY`, sekarang 19 | `src/main.cpp`. Di ESP32-C3 dan S3, pin 19 dipakai USB |
| `PIN_TOMBOL`, sekarang 9 | `src/main.cpp`. Tombol BOOT di ESP32 biasa dan S3 ada di pin 0 |
| relay aktif LOW | tulis `RelayAman kipas(PIN_RELAY, LOW);` |
| `board` dan ukuran flash | `platformio.ini`. Contohnya ada di [satu-kode-banyak-esp32](https://github.com/hendrieepis/satu-kode-banyak-esp32) |
