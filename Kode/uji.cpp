#include <iostream>
#include "sipus.h"

using namespace std;

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

int main() {
    DaftarBuku db; DaftarAnggota da; DaftarTransaksi dt;
    inisialisasi(db, 2); inisialisasi(da, 2); inisialisasi(dt, 2);

    // 1-3: Uji Buku & Pembesaran Kapasitas (F1)
    cek(tambahBuku(db, {"BK-003", "Jaringan", "Ali", 2, 2021, 1, 0}), "01. Tambah buku pertama");
    cek(tambahBuku(db, {"BK-001", "Algoritma", "Budi", 0, 2023, 2, 0}), "02. Tambah buku kedua");
    cek(tambahBuku(db, {"BK-002", "Basis Data", "Sari", 1, 2022, 0, 0}) && db.kapasitas == 4, "03. Pembesaran kapasitas buku");
    cek(!tambahBuku(db, {"BK-001", "Ganda", "X", 0, 2020, 1, 0}), "04. Penolakan kode buku ganda");
    cek(ubahBuku(db, "BK-001", {"BK-001", "Algoritma Lanjut", "Budi", 0, 2024, 5, 0}), "05. Ubah data buku");

    // 1-5: Tambah data buku awal untuk keperluan pengujian
    tambahBuku(db, {"BK-001", "Algoritma C++", "Budi", 0, 2023, 2, 0});
    tambahBuku(db, {"BK-002", "Basis Data", "Sari", 1, 2022, 0, 0}); // Stok 0
    tambahBuku(db, {"BK-003", "Struktur Data", "Wati", 0, 2024, 2, 0});

    // 6-7: Uji Anggota (F2)
    cek(tambahAnggota(da, {"AG-001", "Suindri", "TI", 0}), "06. Tambah anggota baru");
    cek(ubahAnggota(da, "AG-001", {"AG-001", "Ni Made Suindri", "Teknologi Informasi", 0}), "07. Ubah data anggota");

    // 8-12: Uji Peminjaman & Batas Kasus (F3)
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "08. Pinjam buku ke-1 berhasil");
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-002", {1, 11, 2026}), "09. Tolak pinjam buku stok 0");
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-003", {1, 11, 2026}), "10. Pinjam buku ke-2 berhasil");
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "11. Pinjam buku ke-3 berhasil");
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "12. Tolak pinjam buku ke-4 (batas maks 3)");

    // 13-15: Uji Pengembalian, Denda & Rekursif (F4, F8)
    cek(kembalikanBuku(dt, db, da, 1, {5, 11, 2026}) && dt.data[0].denda == 0, "13. Pengembalian tepat waktu (denda 0)");
    cek(kembalikanBuku(dt, db, da, 2, {11, 11, 2026}) && dt.data[1].denda == 3000, "14. Pengembalian telat 3 hari (denda 3000)");
    cek(totalDendaRekursif(dt.data, dt.n) == 3000, "15. Fungsi totalDendaRekursif akurat");

    // 16-17: Uji Sorting & Binary Search Rekursif (F5, F6)
    urutkanKode(db);
    cek(binarySearchKode(db.data, 0, db.n - 1, "BK-002") == 1, "16. Binary search rekursif menemukan indeks");
    cek(binarySearchKode(db.data, 0, db.n - 1, "BK-999") == -1, "17. Binary search rekursif kode tidak ada");
    
    // Bebaskan memori dinamis
    bebaskan(db);
    bebaskan(da);
    bebaskan(dt);

    cout << "\n" << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}