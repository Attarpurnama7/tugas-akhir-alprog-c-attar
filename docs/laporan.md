# Laporan Tugas Akhir - Sistem Manajemen Sesi Scrim Tim Esports

## A. Analisis Masalah
Tim esports (misalnya tim yang berlatih Valorant/MLBB/PUBG Mobile) kesulitan mengatur jadwal sesi latihan/scrim yang padat. Jadwal latihan sering kali tersebar di chat manajer atau catatan pribadi yang berantakan, sehingga terjadi bentrok jadwal atau kelupaan jadwal latihan game tertentu. Tanpa pengaturan yang konsisten, pelatih/manajer kesulitan melihat ringkasan latihan per game maupun mengidentifikasi slot waktu yang masih kosong untuk sesi baru.

## B. Bukti Empathize
Pengguna sistem ini adalah pelatih atau manajer tim esports (kampus atau semi-profesional) yang mengelola 5-6 pemain dan perlu menjadwalkan sesi latihan rutin maupun scrim melawan tim lain. Untuk memahami masalah ini, saya mengamati dan berdiskusi dengan teman yang manajer tim esports kampus. Mereka mencatat jadwal di Google Sheets dan grup chat, tetapi sering terjadi double-booking saat dua game dijadwalkan di jam berdekatan, dan anggota tim sering lupa hari latihan game favoritnya. Solusi yang dibuat membantu memusatkan pencatatan, pengurutan, pencarian, dan rekap sesi dalam satu program terminal sederhana.

## C. Solusi dan Batasan
Solusi yang dibuat adalah program berbahasa C berbasis terminal (CLI) untuk mencatat sesi scrim, mengurutkan jadwal berdasarkan kriteria tertentu, mencari sesi berdasarkan ID atau nama game, serta menampilkan rekap statistik dan rekomendasi slot waktu kosong. Program menyimpan data sesi dalam array of struct dengan kapasitas maksimal 20 sesi, dan langsung dimulai dengan 6 data contoh untuk memudahkan pengujian.

Fitur yang tersedia pada program ini:
- Menambahkan sesi scrim baru dengan validasi input (nama tim, game, hari, waktu jam.menit, durasi).
- Menampilkan seluruh daftar sesi dalam bentuk tabel.
- Mengurutkan sesi berdasarkan ID, jadwal (hari dan waktu), atau durasi (terlama ke terpendek).
- Mencari sesi berdasarkan ID (pencarian biner) atau nama game (pencarian linier, case-insensitive).
- Menampilkan rekap statistik: total sesi, total durasi, rata-rata durasi, jumlah sesi per game, jumlah sesi per hari, serta rekomendasi hari paling padat dan paling sepi.

## D. Batasan Program
Program berjalan pada terminal tanpa antarmuka grafis (GUI), internet, maupun basis data. Kapasitas penyimpanan dibatasi maksimum 20 sesi (`KAPASITAS = 20`). Data hanya tersimpan sementara di memori (RAM) sehingga akan hilang ketika program ditutup. Program belum menyediakan fitur ubah data (edit), hapus data (delete), maupun penyimpanan ke file eksternal. Format waktu menggunakan format `jj.mm` (misal `19.30`) dengan validasi jam 0-23 dan menit 0-59. Durasi sesi dibatasi antara 15 hingga 180 menit.

## E. Alur Utama Program
Alur utama program adalah sebagai berikut:

Program menyiapkan array `data` berkapasitas 20, variabel `n = 0` dan `idBerikutnya = 1`, lalu mengisi 6 data contoh awal melalui fungsi `inisialisasiDataContoh()`. Menu utama ditampilkan di dalam perulangan `while (1)`, kemudian pengguna memasukkan angka pilihan menu. Program menjalankan fungsi yang sesuai menggunakan `switch`. Jika input bukan angka atau berada di luar pilihan 1 sampai 6, program menampilkan pesan kesalahan. Setelah satu fitur selesai dijalankan, program kembali menampilkan menu utama kecuali pengguna memilih 6 (keluar).

Alur pada fitur utama program:
- Tambah sesi: memeriksa apakah kapasitas masih tersedia, membaca input nama tim, game, hari, waktu (format jj.mm), dan durasi dengan validasi perulangan, lalu menyimpannya ke `data[n]` dan menambah nilai `n`.
- Tampilkan sesi: mencetak seluruh isi array dalam bentuk tabel sambil menjumlahkan durasi untuk menghitung total durasi.
- Urutkan sesi: menjalankan bubble sort sesuai kriteria yang dipilih (ID, jadwal, atau durasi).
- Cari sesi: untuk pencarian ID, data diurutkan berdasarkan ID terlebih dahulu lalu dilakukan binary search; untuk pencarian game, dilakukan linear search case-insensitive.
- Rekap statistik: menghitung total sesi, total durasi, rata-rata durasi, jumlah sesi per game, jumlah sesi per hari, serta menentukan hari paling padat dan paling sepi.

## F. Rancangan Data
Program menggunakan satu `struct` utama yang disimpan di dalam array.

```c
typedef struct {
    int id;
    char namaTim[60];
    char game[40];
    int hari;
    int jam;
    int menit;
    int durasi;
} SesiScrim;
```

Struktur data tersebut digunakan untuk menyimpan:
- ID sesi (bilangan bulat unik, dihasilkan otomatis).
- Nama tim (maksimal 59 karakter).
- Nama game (maksimal 39 karakter).
- Hari latihan (1 = Senin, ..., 7 = Minggu).
- Jam mulai (0 - 23).
- Menit mulai (0 - 59).
- Durasi sesi dalam menit (15 - 180).

Seluruh data disimpan dalam array `SesiScrim data[KAPASITAS]` dengan `KAPASITAS = 20`. Variabel `n` mencatat banyaknya data yang sudah terisi, dan pada awal program langsung terisi 6 data contoh untuk memudahkan pengujian.

## G. Pembagian Fungsi

| Fungsi | Kegunaan |
| :--- | :--- |
| `akhirInput()` | Menangani kondisi ketika input ditutup (EOF) dan mengakhiri program dengan sopan. |
| `bacaString()` | Membaca input string dari pengguna dan menghapus karakter newline. |
| `bacaInt()` | Membaca input integer dengan validasi parse penuh (mencegah input parsial). |
| `bacaDurasi()` | Membaca input durasi yang dapat berupa angka saja atau angka diikuti teks (misal "45 menit"). |
| `bacaWaktu()` | Membaca input waktu dalam format `jj.mm` dengan validasi jam 0-23 dan menit 0-59. |
| `samaStringCI()` | Membandingkan dua string secara case-insensitive. |
| `cetakWaktu()` | Mencetak waktu dalam format `jj.mm`. |
| `tambahSesi()` | Membaca dan memvalidasi input sesi baru lalu menyimpannya ke dalam array. |
| `inisialisasiDataContoh()` | Mengisi 6 data sesi contoh saat program pertama kali dijalankan. |
| `tampilkanSesi()` | Menampilkan seluruh data sesi dalam bentuk tabel dan total durasi. |
| `bandingkan()` | Membandingkan dua sesi berdasarkan kriteria pengurutan (ID, jadwal, atau durasi). |
| `urutkanSesi()` | Mengurutkan data sesi menggunakan Bubble Sort sesuai kriteria yang dipilih. |
| `cariSesiId()` | Mencari sesi berdasarkan ID menggunakan Binary Search (data harus terurut berdasarkan ID). |
| `cariSesiGame()` | Mencari sesi berdasarkan nama game menggunakan Linear Search (case-insensitive). |
| `rekapStatistik()` | Menghitung dan menampilkan rekap statistik (total sesi, durasi, per game, per hari, rekomendasi). |
| `cetakMenu()` | Menampilkan menu utama program. |
| `main()` | Menampilkan menu utama dan mengatur alur pemilihan fitur program. |

## H. Pemilihan Algoritma Searching
Program menggunakan dua algoritma pencarian untuk dua kriteria berbeda:

1. **Binary Search** (fungsi `cariSesiId`): digunakan untuk mencari sesi berdasarkan ID. Algoritma ini bekerja dengan membagi array menjadi dua bagian secara berulang, membandingkan ID yang dicari dengan elemen tengah, lalu menyempitkan pencarian ke bagian kiri atau kanan. Algoritma ini dipilih karena data ID bersifat unik dan terurut (karena ID dihasilkan secara berurutan), sehingga Binary Search lebih efisien (O(log n)) dibanding Linear Search. Sebelum pencarian dilakukan, program secara otomatis mengurutkan data berdasarkan ID terlebih dahulu.

2. **Linear Search** (fungsi `cariSesiGame`): digunakan untuk mencari sesi berdasarkan nama game. Algoritma ini memeriksa data sesi satu per satu secara berurutan dari indeks pertama (`0`) sampai indeks terakhir (`n - 1`). Pada setiap elemen, fungsi `samaStringCI()` digunakan untuk mengecek apakah nama game yang diketik pengguna cocok (case-insensitive). Algoritma ini dipilih karena data game tidak terurut dalam array, sehingga Binary Search tidak dapat langsung digunakan tanpa pengurutan nama game terlebih dahulu. Selain itu, Linear Search yang digabungkan dengan pencocokan case-insensitive mudah diimplementasikan dan cukup cepat untuk kapasitas maksimal 20 data.

## I. Pemilihan Algoritma Sorting
Fitur pengurutan terdapat pada fungsi `urutkanSesi()` dan menggunakan algoritma Bubble Sort untuk mengurutkan data sesi.

Proses pengurutan dilakukan dengan membandingkan dua data yang bersebelahan pada indeks `j` dan `j + 1`. Fungsi `bandingkan()` menentukan urutan berdasarkan kriteria yang dipilih:
- **ID**: mengurutkan dari ID terkecil ke terbesar (ascending).
- **Jadwal**: mengurutkan berdasarkan hari (Senin - Minggu), lalu jam, lalu menit.
- **Durasi**: mengurutkan dari durasi terlama ke terpendek (descending).

Jika urutan tidak sesuai, posisi kedua data tersebut ditukar menggunakan variabel sementara `SesiScrim tmp`. Proses ini diulang hingga seluruh elemen berada pada urutan yang benar.

Bubble Sort dipilih karena:
- Alurnya sederhana dan mudah dijelaskan langkah demi langkah.
- Pertukaran elemen `struct SesiScrim` dapat dilakukan secara utuh dalam satu kali penukaran tanpa khawatir data antar-atribut tertukar.
- Performanya sangat memadai karena jumlah maksimal data hanya 20 elemen (kompleksitas O(n²) masih dapat diterima untuk n kecil).

## J. Pengujian
Pengujian dilakukan di terminal dengan menggunakan 6 data contoh awal serta penambahan data baru. Pengujian mencakup beberapa kasus, yaitu:
- Menjalankan alur menu normal dengan masukan valid.
- Menampilkan daftar sesi dan rekap statistik.
- Menambah sesi baru dengan validasi input (hari, jam, menit, durasi).
- Mengurutkan data berdasarkan ID, jadwal, dan durasi.
- Mencari sesi berdasarkan ID yang ditemukan dan tidak ditemukan.
- Mencari sesi berdasarkan nama game (case-insensitive).
- Keluar dari program.

Seluruh hasil pengujian berjalan sesuai harapan.

Untuk hasil pengujian lebih detail dapat dilihat pada [pengujian.md](pengujian.md).

## K. Kesimpulan
Program Sistem Manajemen Sesi Scrim Tim Esports berhasil menyediakan solusi sederhana berbasis terminal untuk membantu pelatih/manajer tim esports mengatur jadwal sesi latihan/scrim. Program mampu menyimpan data sesi, mengurutkan jadwal berdasarkan beberapa kriteria, mencari sesi berdasarkan ID atau nama game, serta menampilkan rekap statistik dengan rekomendasi slot waktu kosong.

Program ini masih memiliki beberapa keterbatasan, yaitu data belum tersimpan ke dalam file eksternal sehingga hilang saat program ditutup, belum tersedia fitur ubah dan hapus data sesi, serta kapasitas maksimal hanya 20 sesi. Untuk pengembangan berikutnya, program dapat ditambahkan fitur penyimpanan ke file (`.txt` atau `.csv`), fitur edit dan hapus data sesi, serta peningkatan kapasitas penyimpanan.
