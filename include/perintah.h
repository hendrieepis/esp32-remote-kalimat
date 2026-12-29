// Memeriksa jawaban AI. Tidak menyentuh pin, jadi bisa diuji di laptop.
#pragma once
#include <ArduinoJson.h>
#include <string.h>

enum Aksi { TOLAK, NYALA, MATI };
struct Perintah {
  Aksi aksi = TOLAK;
  int menit = 0;
};

const int MENIT_TERLAMA = 480;  // 8 jam

inline Perintah periksa(const char *teks) {
  Perintah p;
  JsonDocument j;
  if (deserializeJson(j, teks)) return p;            // bukan JSON
  const char *kipas = j["kipas"] | "";
  if (!strcmp(kipas, "mati")) { p.aksi = MATI; return p; }
  if (strcmp(kipas, "nyala")) return p;              // tidak dikenal
  if (!j["menit"].is<int>()) return p;               // harus angka bulat
  int menit = j["menit"];
  if (menit < 1 || menit > MENIT_TERLAMA) return p;  // tidak masuk akal
  p.aksi = NYALA;
  p.menit = menit;
  return p;
}
