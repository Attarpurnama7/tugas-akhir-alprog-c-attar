# Rancangan dan Progres

## Flowchart

![Flowchart](image/Flowchart%20Tugas%20Akhir%20Alpro.drawio.png)

Gambar Flowchart Lebih Jelas di : https://drive.google.com/drive/folders/1W_2DVjGLDcwX1U4AJsjA0MwZmyuXdK9T?usp=drive_link

---

Penggunaan `struct` dalam program ini berfungsi untuk mengelompokkan berbagai atribut sesi scrim (ID, nama tim, game, hari, jam, menit, dan durasi) ke dalam satu tipe data yang terpadu. Dengan struct, pengelolaan data sesi menjadi lebih terstruktur dan kode lebih mudah dibaca.

Program yang saya rancang memiliki beberapa fungsi utama selain `main`, yaitu:
1. Menampilkan seluruh daftar sesi dalam bentuk tabel beserta total durasi,
2. Menambah sesi baru dari input pengguna dengan validasi,
3. Mengurutkan sesi berdasarkan ID, jadwal, atau durasi (menggunakan Bubble Sort),
4. Mencari sesi berdasarkan ID (Binary Search) atau nama game (Linear Search),
5. Menginisialisasi 6 data contoh saat program pertama kali dijalankan,
6. Menampilkan rekap statistik (total sesi, durasi, per game, per hari, rekomendasi),
7. Menangani input string, integer, waktu, dan durasi dengan validasi lengkap.

---

## Kode NON FINAL

```c
#include <stdio.h>
#include <string.h>

#define KAPASITAS 20

typedef struct {
    int id;
    char namaTim[60];
    char game[40];
    int hari;
    int jam;
    int menit;
    int durasi;
} SesiScrim;

void tampilkanSesi(SesiScrim data[], int n) {
    if (n == 0) {
        printf("\nBelum ada data sesi.\n");
        return;
    }

    printf("\n%-4s %-15s %-14s %-9s %-6s %s\n",
           "ID", "Tim", "Game", "Hari", "Waktu", "Durasi");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-4d %-15s %-14s %-9s %02d.%02d %d menit\n",
               data[i].id, data[i].namaTim, data[i].game,
               NAMA_HARI[data[i].hari], data[i].jam, data[i].menit, data[i].durasi);
    }
}

void tambahSesi(SesiScrim data[], int *n) {
    if (*n >= KAPASITAS) {
        printf("\nKapasitas penuh!\n");
        return;
    }

    SesiScrim baru;
    printf("\nNama tim: ");
    fgets(baru.namaTim, sizeof(baru.namaTim), stdin);
    baru.namaTim[strcspn(baru.namaTim, "\n")] = '\0';

    printf("Game: ");
    fgets(baru.game, sizeof(baru.game), stdin);
    baru.game[strcspn(baru.game, "\n")] = '\0';

    printf("Hari (1-7): ");
    scanf("%d", &baru.hari);

    printf("Jam (0-23): ");
    scanf("%d", &baru.jam);

    printf("Durasi (menit): ");
    scanf("%d", &baru.durasi);

    baru.id = *n + 1;
    data[*n] = baru;
    (*n)++;
    printf("Sesi ID %d berhasil ditambahkan!\n", baru.id);
}

int main() {
    SesiScrim data[KAPASITAS];
    int n = 0;
    int pilihan;

    do {
        printf("\nSISTEM MANAJEMEN SESI SCRIM\n");
        printf("1. Tampilkan Semua Sesi\n");
        printf("2. Tambah Sesi\n");
        printf("3. Urutkan Sesi\n");
        printf("4. Cari Sesi\n");
        printf("5. Rekap & Statistik\n");
        printf("0. Keluar\n");
        printf("Pilih (0-5): ");
        scanf("%d", &pilihan);

        switch (pilihan) {
        case 1:
            tampilkanSesi(data, n);
            break;
        case 2:
            tambahSesi(data, &n);
            break;
        case 3:
        case 4:
        case 5:
            printf("Fitur ini belum diimplementasikan.\n");
            break;
        case 0:
            printf("Terima kasih!\n");
            break;
        default:
            printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}
```

---

## Kendala dan Upaya Perbaikan

Pada kode non-final di atas, validasi input masih sangat minim. Jika pengguna memasukkan huruf saat diminta angka, program dapat mengalami perilaku tak terduga atau data tidak valid. Selain itu, input waktu masih dipisah antara jam dan menit, serta belum ada pengecekan rentang nilai (misalnya hari di luar 1-7 atau jam di luar 0-23).

1. **Menambahkan fungsi input dengan validasi lengkap:** Membuat fungsi `bacaInt`, `bacaString`, dan `bacaWaktu` yang memeriksa apakah input valid dan berada dalam rentang yang benar. Jika input salah, program meminta pengguna menginput ulang tanpa crash.

2. **Menggabungkan input jam dan menit dalam satu format:** Mengubah input waktu menjadi format `jj.mm` (misal `19.30`) untuk lebih mudah dan lebih natural bagi pengguna. Validasi dilakukan dengan memastikan format benar (ada titik) dan nilai jam/menit dalam rentang yang sah.

3. **Menambahkan validasi rentang pada setiap input:** Memastikan hari 1-7, jam 0-23, menit 0-59, dan durasi 15-180 menit. Input di luar rentang akan ditolak dan program meminta input ulang.

4. **Menangani sisa karakter di input buffer:** Setelah membaca angka dengan `scanf`, sisa newline dibersihkan agar tidak mengganggu input berikutnya, terutama saat berganti dari input angka ke input string.
