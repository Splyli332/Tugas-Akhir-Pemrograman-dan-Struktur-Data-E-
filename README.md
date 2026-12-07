# Tugas-Akhir-Pemrograman-dan-Struktur-Data-E-
=========================================================
SiPus: SISTEM PEMINJAMAN PERPUSTAKAAN MINI (MILESTONE 4)
=========================================================

Cara Kompilasi Program Utama:
g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus

Cara Kompilasi & Menjalankan 18 Kasus Uji Otomatis:
g++ -std=c++17 -Wall uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji
./uji

Cara Uji Memori dengan AddressSanitizer:
g++ -std=c++17 -Wall -g -fsanitize=address uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji_asan
./uji_asan

Cara update uji.exe setelah update uji.cpp
g++ uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji.exe -Wall
.\uji.exe