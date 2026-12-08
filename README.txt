SiPus - Sistem Peminjaman Perpustakaan Mini (Tugas Besar Pemrograman dan Struktur Data, Kelas E)

Anggota kelompok:
  1. Ni Made Suindri Karaskanaka  (260530911006)  - Modul Buku (F1, F5, F6)
  2. Patricia Septiana br Bangun  (260530911091)  - Modul Anggota, Transaksi, Laporan (F2, F3, F4, F7, F8)

Berkas:
  sipus.h         definisi struct, konstanta, prototipe fungsi
  buku.cpp        modul buku: tambah/ubah/hapus/tampil, cari, urut, binary search & merge sort rekursif
  anggota.cpp     modul anggota
  transaksi.cpp   modul transaksi, tanggal, denda, rekursi total denda/riwayat, laporan rekap 2D
  penyimpanan.cpp fitur tambahan A: simpan/muat berkas teks (<fstream>)
  main.cpp        program utama berbasis menu
  uji.cpp         21 kasus uji otomatis (F1-F8, kasus batas, berkas, memori)

Kompilasi (C++17, tanpa error dan tanpa warning dengan -Wall -Wextra):
  g++ -std=c++17 -Wall -Wextra -o sipus main.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp
  g++ -std=c++17 -Wall -Wextra -o uji   uji.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp

Menjalankan:
  ./sipus      (Windows: sipus.exe)   program utama; data tersimpan di buku.txt, anggota.txt, transaksi.txt
  ./uji        pengujian otomatis (keluar dengan kode 0 jika semua LULUS)

Pengujian memori (AddressSanitizer):
  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o uji_asan uji.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp
  ./uji_asan
  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o sipus_asan main.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp
  ./sipus_asan

Fitur tambahan: (A) penyimpanan berkas <fstream>, (B) merge sort rekursif + perbandingan jumlah perbandingan dengan selection sort.
Catatan: hapusBuku menerima parameter tambahan DaftarTransaksi (const) agar aturan "buku yang masih dipinjam tidak boleh dihapus" dapat diperiksa.


----------- Pengujian Asan dari WSL Untuk AddressSanitizer-----------
masuk ke wsl dari vscode :
wsl

pasang compiler : 
sudo apt update && sudo apt install -y g++ valgrind

jalankan perintah asan :
g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o uji_asan uji.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp
./uji_asan

asan untuk program utama : 
g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o sipus_asan main.cpp buku.cpp anggota.cpp transaksi.cpp penyimpanan.cpp
./sipus_asan