# Catatan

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

Videonya: [episode 1 seri ESP32 + AI](https://youtu.be/aIhMRlLbAsE).
