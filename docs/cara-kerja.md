# Bagaimana cara kerjanya?

Sudah jalan? Sekarang lihat isinya. Ada empat bagian yang penting.

## Aturan untuk AI

Di `src/main.cpp`, bagian `ATURAN`. Ini potongannya:

```
Gerah, panas, atau sumuk berarti nyala. Dingin, atau orangnya pergi, berarti mati.
Kalau kalimatnya tidak berhubungan dengan kipas atau udara kamar, jawab {"kipas":"tolak"}.
```

**Kenapa ada "tolak"?** Supaya AI punya jawaban untuk kalimat yang tidak nyambung. Tanpa itu, AI terpaksa memilih antara nyala dan mati.

## Permintaan ke DeepSeek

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

## Pemeriksa jawaban

Di `include/perintah.h`:

```cpp
if (!j["menit"].is<int>()) return p;               // harus angka bulat
int menit = j["menit"];
if (menit < 1 || menit > MENIT_TERLAMA) return p;  // tidak masuk akal
```

**Kenapa diperiksa lagi, padahal aturannya sudah jelas?** Karena aturan untuk AI itu permintaan, bukan jaminan. Kalau AI menjawab "nyala 99999 menit", di sinilah jawaban itu berhenti.

## Batas waktu

```cpp
kipas.mati();  // supaya hitungannya mulai dari nol
kipas.batas(menit * 60UL);
kipas.nyala();
```

**Kenapa waktunya dihitung di ESP32, bukan di AI?** AI cuma dipanggil sekali, waktu kalimatnya dikirim. Sesudah itu internet boleh putus, kipasnya tetap mati tepat waktu.
