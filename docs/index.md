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

![Blok diagram: HP, ESP32-C6, DeepSeek, lalu relay](gambar/alur.svg)

1. Kalian menulis kalimat bebas di HP.
2. ESP32-C6 mengirimnya ke DeepSeek. **AI-nya tidak ada di dalam ESP32.**
3. DeepSeek membalas data pendek: `{"kipas":"nyala","menit":60}`.
4. ESP32-C6 memeriksa balasan itu. Masuk akal? Baru relay dinyalakan.

Langkah 4 yang paling penting. AI bisa salah, jadi AI tidak pernah menyentuh relay secara langsung.

Penasaran? Ayo kita buat.

[Mulai dari yang disiapkan](persiapan.md){ .tombol }
