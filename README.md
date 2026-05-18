# if1210-2026-tubes-template

Template Tugas Besar IF1210 Algoritma dan Pemrograman 1 2026

## Struktur Folder

```text
.
├── config/             # Konfigurasi atau file data
├── doc/                # Dokumentasi proyek
├── src/                # File utama source code
│   ├── c/              # Modul-modul (.c) seperti tab-history.c, menu.c, dll.
│   ├── header/         # File definisi modul (.h)
│   ├── main.c          # Entry point utama program
│   └── Makefile        # Script kompilasi
└── README.md           # Panduan proyek
```

## Persyaratan

Pastikan sistem Anda sudah terinstal:
- **gcc** (GNU Compiler Collection) - untuk kompilasi program C
- **make** - untuk automasi build process

Untuk mengecek apakah sudah terinstal, jalankan:
```bash
gcc --version
make --version
```

## How to Run

### Build Program
Untuk mengkompilasi program:
```bash
make build
```
atau cukup:
```bash
make
```

### Run Program
Untuk build dan menjalankan program:
```bash
make run
```

### Clean Build
Untuk menghapus hasil kompilasi:
```bash
make clean
```
