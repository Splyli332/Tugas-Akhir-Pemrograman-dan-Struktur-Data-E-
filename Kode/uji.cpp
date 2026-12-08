#include <iostream>
#include <cstdio>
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

    // 1-5: Uji Buku & Pembesaran Kapasitas (F1)
    cek(tambahBuku(db, {"BK-003", "Jaringan", "Ali", 2, 2021, 1, 0}), "01. Tambah buku pertama");
    cek(tambahBuku(db, {"BK-001", "Algoritma", "Budi", 0, 2023, 2, 0}), "02. Tambah buku kedua");
    cek(tambahBuku(db, {"BK-002", "Basis Data", "Sari", 1, 2022, 0, 0}) && db.kapasitas == 4, "03. Pembesaran kapasitas buku");
    cek(!tambahBuku(db, {"BK-001", "Ganda", "X", 0, 2020, 1, 0}), "04. Penolakan kode buku ganda");
    cek(ubahBuku(db, "BK-001", {"BK-001", "Algoritma Lanjut", "Budi", 0, 2024, 5, 0}), "05. Ubah data buku");

    // 6-7: Uji Anggota (F2)
    cek(tambahAnggota(da, {"AG-001", "Suindri", "TI", 0}), "06. Tambah anggota baru");
    cek(ubahAnggota(da, "AG-001", {"AG-001", "Ni Made Suindri", "Teknologi Informasi", 0}), "07. Ubah data anggota");

    // 8-12: Uji Peminjaman & Batas Kasus (F3)
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "08. Pinjam buku ke-1 berhasil");
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-002", {1, 11, 2026}), "09. Tolak pinjam buku stok 0");
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-003", {1, 11, 2026}), "10. Pinjam buku ke-2 berhasil");
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "11. Pinjam buku ke-3 berhasil");
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}), "12. Tolak pinjam buku ke-4 (batas maks 3)");

    // 13: Validasi aturan bisnis hapus buku yang sedang dipinjam
    cek(!hapusBuku(db, dt, "BK-001"), "13. Tolak hapus buku yang masih dipinjam");

    // 14-16: Uji Pengembalian, Denda & Rekursif (F4, F8)
    cek(kembalikanBuku(dt, db, da, 1, {5, 11, 2026}) && dt.data[0].denda == 0, "14. Pengembalian tepat waktu (denda 0)");
    cek(kembalikanBuku(dt, db, da, 2, {11, 11, 2026}) && dt.data[1].denda == 3000, "15. Pengembalian telat 3 hari (denda 3000)");
    cek(totalDendaRekursif(dt.data, dt.n) == 3000, "16. Fungsi totalDendaRekursif akurat");

    // 17-19: Uji Merge Sort Rekursif, Perbandingan & Binary Search Rekursif (F5, F6, Fitur B)
    long long compMerge = 0, compSel = 0;
    selectionSortKodeHitung(db.data, db.n, compSel);
    Buku tmp = db.data[0]; db.data[0] = db.data[2]; db.data[2] = tmp;
    mergeSortKodeRekursif(db.data, 0, db.n - 1, compMerge);
    cek(db.data[0].kode == "BK-001" && db.data[2].kode == "BK-003" && compMerge <= compSel,
        "17. Merge sort rekursif terurut & jumlah perbandingan tercatat");
    cek(binarySearchKode(db.data, 0, db.n - 1, "BK-002") == 1, "18. Binary search rekursif menemukan indeks");
    cek(binarySearchKode(db.data, 0, db.n - 1, "BK-999") == -1, "19. Binary search rekursif kode tidak ada");

    // 20: Uji Penyimpanan & Pemuatan Berkas (Fitur A)
    bool tersimpan = simpanSemuaData(db, da, dt, "uji_b.txt", "uji_a.txt", "uji_t.txt");
    DaftarBuku dbMuat; DaftarAnggota daMuat; DaftarTransaksi dtMuat;
    inisialisasi(dbMuat, 2); inisialisasi(daMuat, 2); inisialisasi(dtMuat, 2);
    bool termuat = muatSemuaData(dbMuat, daMuat, dtMuat, "uji_b.txt", "uji_a.txt", "uji_t.txt");
    cek(tersimpan && termuat && dbMuat.n == db.n && daMuat.n == da.n && dtMuat.n == dt.n &&
        dbMuat.data[0].judul == "Algoritma Lanjut", "20. Simpan dan muat data dari berkas akurat");
    remove("uji_b.txt"); remove("uji_a.txt"); remove("uji_t.txt");

    // 21: Bebaskan semua memori
    bebaskan(db); bebaskan(da); bebaskan(dt);
    bebaskan(dbMuat); bebaskan(daMuat); bebaskan(dtMuat);
    cek(db.data == nullptr && dbMuat.data == nullptr, "21. Seluruh memori dibebaskan tanpa leak");

    cout << "\nRINGKASAN UJI: " << lulus << " LULUS, " << gagal << " GAGAL\n";
    return gagal == 0 ? 0 : 1;
}
