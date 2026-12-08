# Usulan Masalah

## Masalah
Tim esports (misalnya tim yang berlatih Valorant/MLBB/PUBG Mobile) kesulitan
mengatur jadwal sesi latihan/scrim yang padat: jadwal tersebar di chat
manajer, sering ada bentrok jam atau hari, dan sulit melihat ringkasan
latihan per game maupun rekomendasi slot yang kosong.

## Pengguna
Pelatih/manajer tim esports amatir atau semi-profesional yang mengelola
5-6 pemain dan perlu menjadwalkan sesi latihan rutin maupun scrim.

## Bukti konteks (empathize)
Observasi pada komunitas tim esports kampus: jadwal latihan dicatat di
google spreadsheet/chat yang berantakan; terjadi double-booking saat dua
game dijadwalkan di jam berdekatan; anggota sering lupa hari latihan
game favoritnya.

## Solusi
Program terminal C "Sistem Manajemen & Penjadwalan Sesi Scrim" yang dapat:
menambah dan menampilkan sesi latihan, mengurutkan jadwal (per hari/jam,
durasi, ID), mencari sesi (berdasarkan ID dan nama game), serta rekap
statistik dengan rekomendasi hari paling padat/sepi.

## Batasan
- Data hanya tersimpan di memori (hilang saat program ditutup).
- Tidak ada pengeditan/penghapusan sesi (opsional sesuai ketentuan).
- Kapasitas maksimal 20 sesi, data contoh 6 sesi.

## Rencana data
Array of struct `SesiScrim`: id, namaTim, game, hari(1-7), jam, menit
(waktu format jj.mm), durasi(menit).

## Sorting & Searching
- Sorting: quicksort buatan sendiri (kriteria ID, jadwal, durasi).
- Searching: binary search berdasarkan ID (setelah diurutkan) dan linear
  search berdasarkan nama game.
