# Project Big Challenge

Project akhir mata kuliah **Pemrograman** — Universitas Syiah Kuala, Semester Ganjil 2026/2027.

---

## About the Project

Big Challenge adalah program berbasis bahasa C yang dibuat untuk membaca dan mengolah data teks dalam jumlah besar.

Program ini mengambil isi artikel dari file teks, membersihkan kata-kata yang tidak diperlukan, lalu menghitung berapa kali setiap kata muncul. Hasilnya dikelompokkan berdasarkan huruf awal (A–Z), diurutkan berdasarkan frekuensi kemunculan, dan disimpan dalam file binary.

Proyek ini juga menjadi kesempatan untuk menerapkan beberapa konsep yang dipelajari selama perkuliahan, mulai dari pengolahan string, array, struct, pointer, dynamic memory allocation, sorting, hingga file handling.

## What Can It Do?

Beberapa fitur yang tersedia dalam program ini:

- **Read Text File** — Membaca file teks baris demi baris.
- **Text Processing** — Mengambil isi dari tag `<body>`, menghapus tanda baca dan angka, serta mengubah huruf menjadi lowercase.
- **Word Filtering** — Mengabaikan kata yang panjangnya kurang dari 4 huruf.
- **Frequency Counting** — Menghitung jumlah kemunculan setiap kata.
- **Alphabet Grouping** — Mengelompokkan kata berdasarkan huruf awal A sampai Z.
- **Word Sorting** — Mengurutkan kata berdasarkan frekuensi, panjang kata, dan urutan alfabet.
- **Binary File** — Menyimpan dan membaca kembali hasil pengolahan dalam format binary.
- **Word Search** — Mencari kata sekaligus menampilkan frekuensi dan peringkatnya.

## How the Program Works

Secara sederhana, alur programnya seperti ini:

```text
Input Text File
      |
      v
Read File Line by Line
      |
      v
Extract <body> Content
      |
      v
Clean and Process Words
      |
      v
Tokenization
      |
      v
Count Word Frequency
      |
      v
Group Words (A-Z)
      |
      v
Sort Words
      |
      v
Save to Binary File
      |
      v
Display / Search
```

## Project Structure

```text
Big-Challenge/
│
├── data/
│   └── Data-25K.txt
│
├── include/
│   ├── data.h
│   ├── input.h
│   ├── processing.h
│   ├── sorting.h
│   ├── binary.h
│   ├── display.h
│   └── search.h
│
├── src/
│   ├── main.c
│   ├── input.c
│   ├── processing.c
│   ├── sorting.c
│   ├── binary.c
│   ├── display.c
│   └── search.c
│
├── build/
├── Makefile
├── .gitignore
└── README.md
```

## Getting Started

### Requirements

Pastikan perangkat sudah memiliki:

- GCC Compiler
- MinGW (untuk Windows)
- GNU Make / MinGW Make
- Git (opsional, untuk mengelola repository)

### Compile the Program

Clone repository:

```bash
git clone https://github.com/farrr18/Big-Challenge.git
```

Masuk ke folder proyek:

```bash
cd Big-Challenge
```

Compile program menggunakan Makefile:

```bash
mingw32-make
```

Jika proses kompilasi berhasil, file executable `BigChallenge.exe` akan dibuat.

### Run the Program

Jalankan program melalui terminal:

```powershell
.\BigChallenge.exe
```

Masukkan lokasi file input ketika diminta:

```text
data/Data-25K.txt
```

## Main Menu

Program menyediakan empat pilihan utama:

| Menu | Function |
|---|---|
| 1 | Save output to binary file |
| 2 | Display top N words for each alphabet |
| 3 | Search for a word |
| 4 | Exit program |

Pada menu display, pengguna dapat menentukan jumlah kata yang ingin ditampilkan, dengan batas 1 sampai 20 kata untuk setiap kelompok huruf.

Hasil pengurutan menggunakan aturan:
1. Frekuensi terbesar ditampilkan lebih dahulu.
2. Jika frekuensinya sama, kata yang lebih panjang didahulukan.
3. Jika frekuensi dan panjang sama, kata dengan urutan alfabet lebih kecil didahulukan.

## Built With

Teknologi dan konsep yang digunakan dalam proyek ini:

- **C Programming Language**
- Standard C Library
- `stdio.h` — File handling dan input/output.
- `stdlib.h` — Dynamic memory allocation.
- `string.h` — String processing dan tokenization.
- `ctype.h` — Character processing.
- `Makefile` — Build automation.
- Git & GitHub — Version control dan kolaborasi.

## The Team

Proyek ini dikerjakan bersama dengan pembagian tugas sebagai berikut:

| No. | Nama Anggota | Pembagian Tugas |
|:---:|---|---|
| 1. | **Muhammad Azfar Syukri (260810701100035)** | Struktur data, pembacaan file teks, pemrosesan kata, perhitungan frekuensi, sorting, dan integrasi program utama. |
| 2. | **Cut Riska Dewi (260810701100057)** | Implementasi penyimpanan dan pembacaan file binary, fitur display, serta fitur pencarian kata (search). |

---