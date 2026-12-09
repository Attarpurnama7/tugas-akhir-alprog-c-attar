Di tugas ini saya mengunakan AI dalam tugas ini. Bantuan yang Peroleh adalah sebagai sarana belajar untuk memahami konsep-konsep bahasa C yang sebelumnya masih membingungkan, terutama tentang penggunaan struct, cara menangani input yang sering bermasalah, serta implementasi algoritma pengurutan. Selain itu, AI juga membantu saya merapikan penulisan file dokumentasi berformat Markdown. Meskipun begitu, saya tetap menuliskan seluruh kode program sendiri dan mencoba memahami alur kerja program secara utuh.

Bagian yang mendapat pengaruh bantuan AI terutama pada penyusunan dokumentasi dan beberapa fungsi kode, khususnya yang berkaitan dengan pembacaan input dan proses pengurutan data. Saya mendiskusikan konsep-konsep tersebut dengan AI agar pembuatan program lebih efisien dan saya lebih paham cara kerjanya.

Kontribusi saya sendiri adalah mengetik seluruh file dokumentasi dan kode program dengan sebaik-baiknya. Ketika muncul error saat debugging, saya bertanya kepada AI untuk memahami penyebabnya, lalu saya perbaiki sendiri.

Cara saya memverifikasi hasil adalah dengan menunjukkan potongan kode yang bermasalah kepada AI dan menanyakan apa yang salah tanpa meminta AI langsung memperbaiki kodenya. Dengan begitu, saya hanya mendapatkan penjelasan masalahnya, lalu saya berusaha memperbaikinya sendiri.

---

## Contoh Interaksi dengan AI yang Paling Membantu

### 1. Bagaimana cara menggunakan struct dan array of struct di bahasa C?

AI menjelaskan bahwa struct adalah tipe data buatan yang bisa menggabungkan beberapa variabel dengan tipe berbeda dalam satu kesatuan. Struct juga bisa disimpan dalam array untuk menyimpan banyak data dengan struktur yang sama.

Berangkat dari penjelasan tersebut, saya membuat struct `SesiScrim` dan menyimpannya dalam array di program saya:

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

SesiScrim data[20];  
int n = 0;           
```

### 2. Kenapa saat saya input angka lalu lanjut input teks, teksnya langsung terlewati?

Menurut AI, hal ini terjadi karena sisa karakter newline (`\n`) masih tertinggal di input buffer setelah kita membaca angka. Saat program lanjut ke pembacaan teks, fungsi tersebut langsung membaca sisa newline tadi dan menganggap input sudah selesai.

Solusi yang saya terapkan berdasarkan saran AI adalah menggunakan `fgets` untuk membaca input string dan menghapus karakter newline di akhirnya. Saya membuat fungsi `bacaString` di program saya:

```c
int bacaString(const char *prompt, char *tujuan, int ukuran) {
    printf("%s", prompt);
    if (fgets(tujuan, ukuran, stdin) == NULL) return 0;
    tujuan[strcspn(tujuan, "\n")] = '\0';  
    return tujuan[0] != '\0';
}
```

### 3. Bagaimana cara implementasikan Bubble Sort untuk mengurutkan data struct berdasarkan beberapa kriteria?

AI menjelaskan bahwa Bubble Sort bekerja dengan membandingkan dua elemen bersebelahan dan menukarnya jika urutannya salah. Proses ini diulang hingga semua elemen terurut. Untuk struct, kita perlu fungsi pembantu untuk membandingkan berdasarkan kriteria tertentu.

Berdasarkan penjelasan tersebut, saya mengimplementasikan fungsi `urutkanSesi` dan `bandingkan` di program saya:

```c
int bandingkan(const SesiScrim *a, const SesiScrim *b, int kriteria) {
    if (kriteria == 0) {
        return (a->id > b->id) - (a->id < b->id); 
    } else if (kriteria == 1) {
        if (a->hari != b->hari)
            return (a->hari > b->hari) - (a->hari < b->hari);
        if (a->jam != b->jam)
            return (a->jam > b->jam) - (a->jam < b->jam);
        return (a->menit > b->menit) - (a->menit < b->menit); 
    } else {
        return (a->durasi < b->durasi) - (a->durasi > b->durasi);  
    }
}

void urutkanSesi(int kriteria) {
    int i, j;
    SesiScrim tmp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (bandingkan(&data[j], &data[j + 1], kriteria) > 0) {
                tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
        }
    }
}
```
