# Sistem Manajemen & Penjadwalan Sesi Latihan / Scrim Tim Esports

**Nama:** Muhammad Attar Purnama 
**Nim:** 2603758
**Kelas:** 1B MKB

## Deskripsi Masalah
Pelatih/manajer tim esports kesulitan mengatur jadwal sesi latihan/scrim:
jadwal tersebar, sering bentrok, dan sulit melihat ringkasan per game.
Program ini membantu mencatat, mengurutkan, mencari, dan merekap sesi
latihan tim.

## Solusi & Batasan
Program terminal C dengan menu: tambah sesi, tampilkan, muat data contoh,
urutkan, cari, rekap & statistik (dengan rekomendasi hari padat/sepi).
Batasan: data hanya di memori, kapasitas 20 sesi, tanpa edit/hapus.

## Fitur & Pemetaan Konsep
| Konsep | Lokasi |
|---|---|
| Array of struct `SesiScrim` | `src/main.c` |
| Fungsi buatan sendiri (≥4) | `tambahSesi`, `tampilakanSesi`, `urutkanSesi`, `cariSesiId`, `cariSesiGame`, `rekapStatistik` |
| Sorting (bubble sort) | `urutkanSesi` |
| Searching (binary + linear) | `cariSesiId`, `cariSesiGame` |

## Cara Menjalankan
```
gcc -Wall -Wextra -o main src/main.c
./main        # Linux/macOS
main.exe      # Windows
```

## Dokumentasi
- `docs/usulan-masalah.md` — analisis masalah
- `docs/laporan.md` — laporan akhir
- `docs/pengujian.md` — kasus uji
- `docs/catatan-proses.md` — catatan proses
- `docs/penggunaan-ai.md` — pernyataan penggunaan AI
- `data/contoh-data.txt` — contoh data sesi

## Video
[Link video Presentasi : https://youtu.be/f4cKquoLjgo]

## Keterbatasan & Sumber
- Tidak ada library eksternal; hanya `stdio.h`, `string.h`, `stdlib.h`, `ctype.h`.
- Program belum menyimpan data ke file (opsional sesuai ketentuan).
