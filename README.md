# Sistem Manajemen Sesi Scrim Tim Esports

## Build dan jalankan di PowerShell

Dari folder utama proyek, kompilasi program:

```powershell
gcc .\src\main.c -o .\src\main.exe
```

Setelah kompilasi berhasil, jalankan dengan awalan `.\`:

```powershell
.\src\main.exe
```

Jika `gcc` tidak dikenali, pasang compiler GCC (misalnya MinGW-w64) dan pastikan lokasinya sudah ditambahkan ke `PATH`.