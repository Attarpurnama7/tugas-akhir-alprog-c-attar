#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define KAPASITAS 20
#define MIN_DURASI 15
#define MAX_DURASI 180

typedef struct {
    int id;
    char namaTim[60];
    char game[40];
    int hari;
    int jam;
    int menit;
    int durasi;
} SesiScrim;

static const char *NAMA_HARI[8] = {
    "-", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"
};

static SesiScrim data[KAPASITAS];
static int n = 0;
static int idBerikutnya = 1;

static void inisialisasiDataContoh(void) {
    static const SesiScrim contoh[] = {
        {0, "Void Reapers", "Valorant",    1, 19, 0,  120},
        {0, "Neon Wolves",  "Valorant",    1, 21, 0,  90},
        {0, "Cobalt Five",  "MLBB",        2, 18, 0,  150},
        {0, "Void Reapers", "MLBB",        3, 19, 0,  120},
        {0, "Neon Wolves",  "PUBG Mobile", 4, 20, 0,  180},
        {0, "Cobalt Five",  "Valorant",    5, 18, 0,  90},
    };
    int jumlah = (int)(sizeof(contoh) / sizeof(contoh[0]));
    int i;
    for (i = 0; i < jumlah; i++) {
        data[n] = contoh[i];
        data[n].id = idBerikutnya++;
        n++;
    }
}

static void akhirInput(void) {
    printf("\nInput ditutup. Program berakhir.\n");
    exit(0);
}

static int bacaString(const char *prompt, char *tujuan, int ukuran) {
    printf("%s", prompt);
    if (fgets(tujuan, ukuran, stdin) == NULL) akhirInput();
    tujuan[strcspn(tujuan, "\n")] = '\0';
    return tujuan[0] != '\0';
}

static int bacaInt(const char *prompt, int *hasil) {
    char buf[64], *end;
    long nilai;
    printf("%s", prompt);
    if (fgets(buf, sizeof buf, stdin) == NULL) akhirInput();
    nilai = strtol(buf, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (end == buf || (*end != '\n' && *end != '\0')) return 0;
    *hasil = (int)nilai;
    return 1;
}

static int bacaDurasi(const char *prompt, int *hasil) {
    char buf[64], *end;
    long nilai;
    printf("%s", prompt);
    if (fgets(buf, sizeof buf, stdin) == NULL) akhirInput();
    nilai = strtol(buf, &end, 10);
    if (end == buf) return 0;
    *hasil = (int)nilai;
    return 1;
}

static int bacaWaktu(const char *prompt, int *jam, int *menit) {
    char buf[32], *end;
    long j, m;
    printf("%s", prompt);
    if (fgets(buf, sizeof buf, stdin) == NULL) akhirInput();
    j = strtol(buf, &end, 10);
    if (*end != '.') return 0;
    if (!isdigit((unsigned char)end[1])) return 0;
    m = strtol(end + 1, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (end == buf || (*end != '\n' && *end != '\0')) return 0;
    if (j < 0 || j > 23 || m < 0 || m > 59) return 0;
    *jam = (int)j;
    *menit = (int)m;
    return 1;
}

static int samaStringCI(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static void cetakWaktu(int jam, int menit) {
    printf("%02d.%02d", jam, menit);
}

static void tambahSesi(void) {
    SesiScrim s;
    if (n >= KAPASITAS) {
        printf("Kapasitas penuh (%d sesi).\n", KAPASITAS);
        return;
    }
    printf("\n--- Tambah Sesi Scrim ---\n");
    while (!bacaString("Nama tim       : ", s.namaTim, sizeof s.namaTim))
        printf("Nama tim tidak boleh kosong.\n");
    while (!bacaString("Game           : ", s.game, sizeof s.game))
        printf("Game tidak boleh kosong.\n");
    while (1) {
        if (!bacaInt("Hari (1-7)     : ", &s.hari)) printf("Masukkan angka.\n");
        else if (s.hari < 1 || s.hari > 7) printf("Hari harus 1-7.\n");
        else break;
    }
    while (!bacaWaktu("Waktu (jj.mm)  : ", &s.jam, &s.menit))
        printf("Format jam.menit, contoh 19.30. Jam 0-23, menit 0-59.\n");
    while (1) {
        if (!bacaDurasi("Durasi (mnt)   : ", &s.durasi)) printf("Masukkan angka.\n");
        else if (s.durasi < MIN_DURASI || s.durasi > MAX_DURASI)
            printf("Durasi harus %d-%d menit.\n", MIN_DURASI, MAX_DURASI);
        else break;
    }
    s.id = idBerikutnya++;
    data[n++] = s;
    printf("Sesi ID %d berhasil ditambahkan.\n", s.id);
}

static void tampilkanSesi(void) {
    int i, total = 0;
    if (n == 0) {
        printf("Belum ada data sesi.\n");
        return;
    }
    printf("\n%-4s %-15s %-14s %-9s %-7s %s\n",
           "ID", "Tim", "Game", "Hari", "Waktu", "Durasi");
    printf("--------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        total += data[i].durasi;
        printf("%-4d %-15s %-14s %-9s ",
               data[i].id, data[i].namaTim, data[i].game,
               NAMA_HARI[data[i].hari]);
        cetakWaktu(data[i].jam, data[i].menit);
        printf(" %-4d menit\n", data[i].durasi);
    }
    printf("--------------------------------------------------------\n");
    printf("Total: %d sesi | %d menit\n", n, total);
}

static int bandingkan(const SesiScrim *a, const SesiScrim *b, int kriteria) {
    if (kriteria == 0) return (a->id > b->id) - (a->id < b->id);
    if (kriteria == 1) {
        if (a->hari != b->hari) return (a->hari > b->hari) - (a->hari < b->hari);
        if (a->jam != b->jam) return (a->jam > b->jam) - (a->jam < b->jam);
        return (a->menit > b->menit) - (a->menit < b->menit);
    }
    return (a->durasi < b->durasi) - (a->durasi > b->durasi);
}

static void urutkanSesi(int kriteria) {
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
    printf("Data berhasil diurutkan.\n");
}

static int cariSesiId(int id) {
    int lo = 0, hi = n - 1, mid;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (data[mid].id == id) return mid;
        if (data[mid].id < id) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

static int cariSesiGame(const char *game) {
    int i, ketemu = 0;
    printf("\nHasil pencarian \"%s\":\n", game);
    for (i = 0; i < n; i++) {
        if (samaStringCI(data[i].game, game)) {
            printf("  ID %d | %s | %s | %s ",
                   data[i].id, data[i].namaTim, data[i].game,
                   NAMA_HARI[data[i].hari]);
            cetakWaktu(data[i].jam, data[i].menit);
            printf(" | %d menit\n", data[i].durasi);
            ketemu++;
        }
    }
    if (!ketemu) printf("  Tidak ditemukan.\n");
    return ketemu;
}

static void rekapStatistik(void) {
    int i, j, total = 0;
    int perHari[8] = {0};
    char gameUnik[20][40];
    int perGame[20] = {0};
    int jumlahGame = 0, padat = 0, sepi = 0, maks = -1, min = KAPASITAS + 1;

    if (n == 0) {
        printf("Belum ada data untuk direkap.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        total += data[i].durasi;
        perHari[data[i].hari]++;
        for (j = 0; j < jumlahGame; j++) {
            if (samaStringCI(gameUnik[j], data[i].game)) {
                perGame[j]++;
                break;
            }
        }
        if (j == jumlahGame && jumlahGame < 20) {
            strncpy(gameUnik[jumlahGame], data[i].game, 39);
            gameUnik[jumlahGame][39] = '\0';
            perGame[jumlahGame] = 1;
            jumlahGame++;
        }
    }
    printf("\n===== REKAP =====\n");
    printf("Total sesi      : %d\n", n);
    printf("Total durasi    : %d menit (%.1f jam)\n", total, total / 60.0);
    printf("Rata-rata       : %.1f menit/sesi\n", (double)total / n);
    printf("\nPer game:\n");
    for (i = 0; i < jumlahGame; i++)
        printf("  - %s: %d sesi\n", gameUnik[i], perGame[i]);
    printf("\nPer hari:\n");
    for (i = 1; i <= 7; i++) {
        printf("  - %s: %d sesi\n", NAMA_HARI[i], perHari[i]);
        if (perHari[i] > maks) { maks = perHari[i]; padat = i; }
        if (perHari[i] < min) { min = perHari[i]; sepi = i; }
    }
    printf("\nRekomendasi:\n");
    printf("  Hari padat : %s (%d sesi)\n", NAMA_HARI[padat], maks);
    printf("  Hari sepi  : %s (%d sesi) -> kandidat slot baru\n",
           NAMA_HARI[sepi], min);
}

static void cetakMenu(void) {
    printf("\n========== Menu =========\n");
    printf("1. Tambah sesi\n");
    printf("2. Tampilkan semua sesi\n");
    printf("3. Urutkan sesi\n");
    printf("4. Cari sesi\n");
    printf("5. Rekap & statistik\n");
    printf("6. Keluar\n");
    printf("=========================\n");
    printf("Pilih menu: ");
}

int main(void) {
    int pilihan, kriteria, jenis, id, idx;
    char game[40];

    printf("Sistem Manajemen Sesi Scrim Tim Esports\n");
    inisialisasiDataContoh();

    while (1) {
        cetakMenu();
        if (!bacaInt("", &pilihan)) {
            printf("Masukkan angka menu yang valid.\n");
            continue;
        }
        switch (pilihan) {
        case 1:
            tambahSesi();
            break;
        case 2:
            tampilkanSesi();
            break;
        case 3:
            printf("Urutkan berdasarkan:\n");
            printf("1. ID\n2. Jadwal (hari & waktu)\n3. Durasi (terlama)\n4. Batal\nPilih: ");
            if (!bacaInt("", &kriteria)) {
                printf("Pilihan tidak valid.\n");
            } else if (kriteria >= 1 && kriteria <= 3) {
                urutkanSesi(kriteria - 1);
            } else if (kriteria != 4) {
                printf("Pilihan tidak valid.\n");
            }
            break;
        case 4:
            printf("Cari berdasarkan:\n1. ID sesi\n2. Nama game\n3. Batal\nPilih: ");
            if (!bacaInt("", &jenis)) {
                printf("Pilihan tidak valid.\n");
            } else if (jenis == 1) {
                if (n == 0) {
                    printf("Belum ada data.\n");
                } else {
                    printf("Data diurutkan berdasarkan ID terlebih dahulu.\n");
                    urutkanSesi(0);
                    while (1) {
                        if (!bacaInt("Masukkan ID: ", &id)) printf("Masukkan angka.\n");
                        else if (id < 1) printf("ID harus positif.\n");
                        else break;
                    }
                    idx = cariSesiId(id);
                    if (idx >= 0) {
                        printf("Ditemukan: ID %d | %s | %s | %s ",
                               data[idx].id, data[idx].namaTim, data[idx].game,
                               NAMA_HARI[data[idx].hari]);
                        cetakWaktu(data[idx].jam, data[idx].menit);
                        printf(" | %d menit\n", data[idx].durasi);
                    } else {
                        printf("ID %d tidak ditemukan.\n", id);
                    }
                }
            } else if (jenis == 2) {
                if (n == 0) {
                    printf("Belum ada data.\n");
                } else {
                    while (!bacaString("Masukkan nama game: ", game, sizeof game))
                        printf("Nama game tidak boleh kosong.\n");
                    cariSesiGame(game);
                }
            } else if (jenis != 3) {
                printf("Pilihan tidak valid.\n");
            }
            break;
        case 5:
            rekapStatistik();
            break;
        case 6:
            printf("Terima kasih.\n");
            return 0;
        default:
            printf("Pilihan menu tidak valid. Masukkan angka 1-6.\n");
            break;
        }
    }
}
