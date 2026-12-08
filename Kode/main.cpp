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

    // Muat dari berkas jika sudah ada; jika belum, isi data awal contoh
    if (muatSemuaData(buku, anggota, transaksi)) {
        cout << ">> Data berhasil dimuat dari berkas penyimpanan.\n";
    } else {
        tambahBuku(buku, {"BK-003", "Jaringan Komputer", "Ali", 2, 2021, 3, 0});
        tambahBuku(buku, {"BK-001", "Algoritma C++", "Budi", 0, 2023, 2, 0});
        tambahBuku(buku, {"BK-002", "Basis Data", "Sari", 1, 2022, 1, 0});
        tambahAnggota(anggota, {"AG-001", "Suindri", "Teknologi Informasi", 0});
    }

    string namaKategori[JML_KATEGORI] = {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Tambah Buku      6. Cari Buku\n"
             << "2. Hapus Buku       7. Laporan Bulanan\n"
             << "3. Tambah Anggota   8. Bandingkan Sorting (Merge vs Selection)\n"
             << "4. Daftar Buku      9. Simpan Data ke Berkas\n"
             << "5. Pinjam/Kembali   0. Keluar & Simpan\n"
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
            string kd;
            cout << "Kode Buku yang dihapus: "; getline(cin, kd);
            cout << (hapusBuku(buku, transaksi, kd)
                     ? ">> Buku berhasil dihapus.\n"
                     : ">> Gagal menghapus (tidak ditemukan atau masih dipinjam).\n");
        } else if (pilihan == 3) {
            Anggota a; a.sedangPinjam = 0;
            cout << "ID (AG-xxx)  : "; getline(cin, a.id);
            cout << "Nama         : "; getline(cin, a.nama);
            cout << "Prodi        : "; getline(cin, a.prodi);
            cout << (tambahAnggota(anggota, a) ? ">> Anggota berhasil ditambahkan.\n" : ">> Gagal (ID ganda).\n");
        } else if (pilihan == 4) {
            long long comp = 0;
            mergeSortKodeRekursif(buku.data, 0, buku.n - 1, comp);
            tampilBuku(buku);
        } else if (pilihan == 5) {
            int sub;
            cout << "1. Pinjam Buku | 2. Kembalikan Buku: ";
            cin >> sub; cin.ignore();
            if (sub == 1) {
                string id, kd; Tanggal t;
                cout << "ID Anggota   : "; getline(cin, id);
                cout << "Kode Buku    : "; getline(cin, kd);
                cout << "Tgl (hh bb tt): "; cin >> t.hari >> t.bulan >> t.tahun; cin.ignore();
                cout << (pinjamBuku(transaksi, buku, anggota, id, kd, t) ? ">> Peminjaman berhasil.\n" : ">> Peminjaman ditolak.\n");
            } else if (sub == 2) {
                int no; Tanggal t;
                cout << "No Transaksi : "; cin >> no;
                cout << "Tgl Kembali (hh bb tt): "; cin >> t.hari >> t.bulan >> t.tahun; cin.ignore();
                cout << (kembalikanBuku(transaksi, buku, anggota, no, t) ? ">> Buku dikembalikan.\n" : ">> Gagal mengembalikan.\n");
            }
        } else if (pilihan == 6) {
            string kata;
            cout << "Kata kunci judul: "; getline(cin, kata);
            cariJudul(buku, kata);
        } else if (pilihan == 7) {
            int rekap[JML_KATEGORI][JML_BULAN];
            isiRekap(transaksi, buku, rekap);
            tampilRekap(rekap, namaKategori);
            cout << ">> Total seluruh denda: Rp" << totalDendaRekursif(transaksi.data, transaksi.n) << endl;
        } else if (pilihan == 8) {
            bandingkanSorting(buku);
        } else if (pilihan == 9) {
            cout << (simpanSemuaData(buku, anggota, transaksi)
                     ? ">> Seluruh data tersimpan ke buku.txt, anggota.txt, transaksi.txt.\n"
                     : ">> Gagal menyimpan berkas.\n");
        }
    } while (pilihan != 0);

    simpanSemuaData(buku, anggota, transaksi);
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
