// uji.cpp - pengujian otomatis SiPus: 21 kasus yang mencakup F1-F8, kasus batas,
// fitur tambahan A (berkas) dan B (merge sort), serta pembebasan memori.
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

    // ---- F1: Kelola buku ----
    cek(tambahBuku(db, {"BK-003", "Jaringan", "Ali", 2, 2021, 1, 0}) &&
        tambahBuku(db, {"BK-001", "Algoritma", "Budi", 0, 2023, 2, 0}) &&
        tambahBuku(db, {"BK-002", "Basis Data", "Sari", 1, 2022, 0, 0}) &&
        db.n == 3 && db.kapasitas == 4,
        "01. F1 Tambah 3 buku, kapasitas membesar 2 -> 4");
    cek(!tambahBuku(db, {"BK-001", "Ganda", "X", 0, 2020, 1, 0}) &&
        !tambahBuku(db, {"XX-001", "Format Salah", "X", 0, 2020, 1, 0}) &&
        !tambahBuku(db, {"BK-010", "Kategori Salah", "X", 9, 2020, 1, 0}) &&
        !tambahBuku(db, {"BK-011", "Stok Negatif", "X", 0, 2020, -1, 0}),
        "02. F1 Tolak kode ganda, format kode, kategori, dan stok tidak valid");
    cek(ubahBuku(db, "BK-001", {"BK-001", "Algoritma Lanjut", "Budi", 0, 2024, 5, 0}) &&
        cariKode(db, "BK-001")->judul == "Algoritma Lanjut" &&
        !ubahBuku(db, "BK-999", {"BK-999", "X", "Y", 0, 2020, 1, 0}),
        "03. F1 Ubah buku berhasil; ubah buku yang tidak ada ditolak");

    // ---- F2: Kelola anggota ----
    cek(tambahAnggota(da, {"AG-001", "Suindri", "TI", 0}) &&
        tambahAnggota(da, {"AG-002", "Patricia", "TI", 0}) &&
        tambahAnggota(da, {"AG-003", "Wayan", "TI", 0}) && da.kapasitas == 4 &&
        ubahAnggota(da, "AG-001", {"AG-001", "Ni Made Suindri", "Teknologi Informasi", 0}) &&
        cariAnggota(da, "AG-001")->nama == "Ni Made Suindri" &&
        !tambahAnggota(da, {"AG-001", "Ganda", "TI", 0}) && !tambahAnggota(da, {"A-1", "Salah", "TI", 0}),
        "04. F2 Tambah/ubah anggota, kapasitas membesar, tolak ID ganda/salah format");

    // ---- F3: Peminjaman dan kasus batas ----
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}) &&
        pinjamBuku(dt, db, da, "AG-001", "BK-003", {1, 11, 2026}) &&
        pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}) &&
        cariAnggota(da, "AG-001")->sedangPinjam == 3 && cariKode(db, "BK-001")->stok == 3 &&
        cariKode(db, "BK-003")->stok == 0,
        "05. F3 Pinjam 3 buku: stok berkurang, sedangPinjam = 3");
    cek(!pinjamBuku(dt, db, da, "AG-002", "BK-002", {1, 11, 2026}),
        "06. F3 Tolak pinjam buku stok 0 (BK-002)");
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}),
        "07. F3 Tolak pinjam buku ke-4 (batas MAKS_PINJAM = 3, stok masih ada)");
    cek(!pinjamBuku(dt, db, da, "AG-777", "BK-001", {1, 11, 2026}) &&
        !pinjamBuku(dt, db, da, "AG-002", "BK-777", {1, 11, 2026}) &&
        !pinjamBuku(dt, db, da, "AG-002", "BK-001", {31, 2, 2026}),
        "08. F3 Tolak anggota/buku tidak terdaftar dan tanggal tidak valid");
    cek(!hapusBuku(db, dt, "BK-001"), "09. F1 Tolak hapus buku yang masih dipinjam");

    // ---- F4: Pengembalian, denda, tanggal ----
    cek(kembalikanBuku(dt, db, da, 1, {5, 11, 2026}) && dt.data[0].denda == 0,
        "10. F4 Pengembalian tepat waktu (4 hari), denda 0");
    cek(kembalikanBuku(dt, db, da, 2, {11, 11, 2026}) && dt.data[1].denda == 3000,
        "11. F4 Pengembalian terlambat 3 hari (10 hari), denda 3000");
    cek(!kembalikanBuku(dt, db, da, 2, {12, 11, 2026}) && !kembalikanBuku(dt, db, da, 99, {12, 11, 2026}) &&
        !kembalikanBuku(dt, db, da, 3, {1, 10, 2026}),
        "12. F4 Tolak kembali: sudah selesai, tidak ada, atau sebelum tanggal pinjam");
    Tanggal batas = tambahHari({3, 11, 2026}, 7);
    cek(selisihHari({31, 1, 2026}, {1, 2, 2026}) == 1 && selisihHari({28, 2, 2028}, {1, 3, 2028}) == 2 &&
        selisihHari({30, 12, 2026}, {2, 1, 2027}) == 3 &&
        batas.hari == 10 && batas.bulan == 11 && batas.tahun == 2026,
        "13. F4 Selisih hari kalender (lintas bulan, kabisat, tahun) dan batas kembali +7 hari");

    // ---- F8 dan F7: Rekursi dan rekap 2D ----
    cek(totalDendaRekursif(dt.data, dt.n) == 3000 && totalDendaRekursif(dt.data, 0) == 0,
        "14. F8 totalDendaRekursif: total 3000 dan data kosong 0");
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(dt, db, rekap);
    cek(rekap[0][10] == 2 && rekap[2][10] == 1 && rekap[1][10] == 0 && rekap[0][0] == 0,
        "15. F7 isiRekap: 3 transaksi November masuk sel kategori x bulan yang benar");

    // ---- F1: Hapus buku ----
    cek(kembalikanBuku(dt, db, da, 3, {2, 11, 2026}) && hapusBuku(db, dt, "BK-002") &&
        db.n == 2 && cariKode(db, "BK-002") == nullptr,
        "16. F1 Hapus buku yang tidak dipinjam berhasil");

    // ---- Fitur B dan F5: Merge sort, binary search ----
    bool siap = tambahBuku(db, {"BK-002", "Basis Data", "Sari", 1, 2022, 4, 0}); // db = BK-003, BK-001, BK-002
    Buku salin[3];
    for (int i = 0; i < 3; i++) salin[i] = db.data[i];
    long long compMerge = 0, compSel = 0;
    selectionSortKodeHitung(salin, 3, compSel);
    mergeSortKodeRekursif(db.data, 0, db.n - 1, compMerge);
    cek(siap && db.data[0].kode == "BK-001" && db.data[1].kode == "BK-002" && db.data[2].kode == "BK-003" &&
        salin[0].kode == db.data[0].kode && salin[2].kode == db.data[2].kode && compMerge > 0 && compSel == 3,
        "17. Fitur B Merge sort rekursif terurut, sama dengan selection sort, perbandingan tercatat");
    cek(binarySearchKode(db.data, 0, db.n - 1, "BK-002") == 1 &&
        binarySearchKode(db.data, 0, db.n - 1, "BK-999") == -1,
        "18. F5 Binary search rekursif: kode ada (indeks 1) dan kode tidak ada (-1)");

    // ---- F6: Pengurutan manual ----
    urutkanPopuler(db);                                   // BK-001 (2x), BK-003 (1x), BK-002 (0x)
    bool pop = db.data[0].kode == "BK-001" && db.data[1].kode == "BK-003" && db.data[2].kode == "BK-002";
    urutkanJudul(db);                                     // Algoritma, Basis Data, Jaringan
    bool jdl = db.data[0].judul == "Algoritma Lanjut" && db.data[1].judul == "Basis Data" && db.data[2].judul == "Jaringan";
    urutkanPopuler(db);
    urutkanKode(db);
    bool kd = db.data[0].kode == "BK-001" && db.data[1].kode == "BK-002" && db.data[2].kode == "BK-003";
    cek(pop && jdl && kd, "19. F6 Urutkan populer, judul, dan kode (selection sort manual)");

    // ---- Fitur A: Berkas ----
    bool tersimpan = simpanSemuaData(db, da, dt, "uji_b.txt", "uji_a.txt", "uji_t.txt");
    DaftarBuku dbMuat; DaftarAnggota daMuat; DaftarTransaksi dtMuat;
    inisialisasi(dbMuat, 2); inisialisasi(daMuat, 2); inisialisasi(dtMuat, 2);
    bool termuat = muatSemuaData(dbMuat, daMuat, dtMuat, "uji_b.txt", "uji_a.txt", "uji_t.txt");
    cek(tersimpan && termuat && dbMuat.n == db.n && daMuat.n == da.n && dtMuat.n == dt.n &&
        dbMuat.data[0].judul == "Algoritma Lanjut" && dtMuat.data[1].denda == 3000 &&
        !muatSemuaData(dbMuat, daMuat, dtMuat, "tidak_ada_b.txt", "tidak_ada_a.txt", "tidak_ada_t.txt"),
        "20. Fitur A Simpan dan muat berkas akurat; berkas tidak ada ditangani tanpa crash");
    remove("uji_b.txt"); remove("uji_a.txt"); remove("uji_t.txt");

    // ---- Memori ----
    bebaskan(db); bebaskan(da); bebaskan(dt);
    bebaskan(dbMuat); bebaskan(daMuat); bebaskan(dtMuat);
    cek(db.data == nullptr && da.data == nullptr && dt.data == nullptr && dbMuat.data == nullptr && db.n == 0,
        "21. Seluruh memori dibebaskan (pointer nullptr, tanpa leak)");

    cout << "\nRINGKASAN UJI: " << lulus << " LULUS, " << gagal << " GAGAL\n";
    return gagal == 0 ? 0 : 1;
}
