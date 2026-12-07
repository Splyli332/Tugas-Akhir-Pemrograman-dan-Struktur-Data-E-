#include <iostream>
#include "sipus.h"

using namespace std;

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    // Data awal contoh untuk demonstrasi
    tambahBuku(buku, {"BK-001", "Algoritma C++", "Budi", 0, 2023, 2, 0});
    tambahBuku(buku, {"BK-002", "Basis Data", "Sari", 1, 2022, 1, 0});
    tambahAnggota(anggota, {"AG-001", "Suindri", "Teknologi Informasi", 0});

    string namaKategori[JML_KATEGORI] = {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Tambah Buku      5. Kembalikan Buku\n"
             << "2. Tambah Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      0. Keluar\n"
             << "Pilihan: ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore();

        if (pilihan == 1) {
            Buku b; b.totalDipinjam = 0;
            cout << "Kode (BK-xxx): "; getline(cin, b.kode);
            cout << "Judul        : "; getline(cin, b.judul);
            cout << "Penulis      : "; getline(cin, b.penulis);
            cout << "Kategori(0-4): "; cin >> b.kategori;
            cout << "Tahun        : "; cin >> b.tahun;
            cout << "Stok         : "; cin >> b.stok; cin.ignore();
            cout << (tambahBuku(buku, b) ? ">> Buku berhasil ditambahkan.\n" : ">> Gagal (kode ganda).\n");
        } else if (pilihan == 2) {
            Anggota a; a.sedangPinjam = 0;
            cout << "ID (AG-xxx)  : "; getline(cin, a.id);
            cout << "Nama         : "; getline(cin, a.nama);
            cout << "Prodi        : "; getline(cin, a.prodi);
            cout << (tambahAnggota(anggota, a) ? ">> Anggota berhasil ditambahkan.\n" : ">> Gagal (ID ganda).\n");
        } else if (pilihan == 3) {
            urutkanKode(buku);
            tampilBuku(buku);
        } else if (pilihan == 4) {
            string id, kd; Tanggal t;
            cout << "ID Anggota   : "; getline(cin, id);
            cout << "Kode Buku    : "; getline(cin, kd);
            cout << "Tgl (hh bb tt): "; cin >> t.hari >> t.bulan >> t.tahun; cin.ignore();
            cout << (pinjamBuku(transaksi, buku, anggota, id, kd, t) ? ">> Peminjaman berhasil.\n" : ">> Peminjaman ditolak.\n");
        } else if (pilihan == 5) {
            int no; Tanggal t;
            cout << "No Transaksi : "; cin >> no;
            cout << "Tgl Kembali (hh bb tt): "; cin >> t.hari >> t.bulan >> t.tahun; cin.ignore();
            cout << (kembalikanBuku(transaksi, buku, anggota, no, t) ? ">> Buku dikembalikan.\n" : ">> Gagal mengembalikan.\n");
        } else if (pilihan == 6) {
            string kata;
            cout << "Kata kunci judul: "; getline(cin, kata);
            cariJudul(buku, kata);
        } else if (pilihan == 7) {
            int rekap[JML_KATEGORI][JML_BULAN];
            isiRekap(transaksi, buku, rekap);
            tampilRekap(rekap, namaKategori);
            cout << ">> Total seluruh denda: Rp" << totalDendaRekursif(transaksi.data, transaksi.n) << endl;
        }
    } while (pilihan != 0);

    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
