#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "sipus.h"

using namespace std;

// ======================= Fungsi bantu masukan (validasi) =======================

static string pangkas(const string& s) {
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

// Membaca satu baris penuh; bila masukan berakhir (EOF) program keluar dengan rapi
static string bacaBaris(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) throw runtime_error("EOF");
    return pangkas(s);
}

static bool keInt(const string& s, int& hasil) {
    try {
        size_t pos = 0;
        int v = stoi(s, &pos);
        if (pos != s.size()) return false;
        hasil = v;
        return true;
    } catch (...) {
        return false;
    }
}

// Mengulang sampai pengguna memasukkan bilangan bulat dalam rentang [minV, maxV]
static int bacaInt(const string& prompt, int minV, int maxV) {
    while (true) {
        int v;
        if (keInt(bacaBaris(prompt), v) && v >= minV && v <= maxV) return v;
        cout << "   ! Masukan tidak valid. Isi angka " << minV << " s.d. " << maxV << ".\n";
    }
}

// Teks tidak boleh kosong dan tidak boleh memuat '|' (pemisah berkas penyimpanan)
static string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (!s.empty() && s.find('|') == string::npos) return s;
        cout << "   ! Teks tidak boleh kosong dan tidak boleh mengandung karakter '|'.\n";
    }
}

static string bacaKodeBuku(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (kodeBukuValid(s)) return s;
        cout << "   ! Format kode harus BK-xxx (contoh: BK-001).\n";
    }
}

static string bacaIdAnggota(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (idAnggotaValid(s)) return s;
        cout << "   ! Format ID harus AG-xxx (contoh: AG-001).\n";
    }
}

// Format "hh bb tttt", contoh: 3 11 2026
static Tanggal bacaTanggal(const string& prompt) {
    while (true) {
        stringstream ss(bacaBaris(prompt));
        Tanggal t;
        string sisa;
        if ((ss >> t.hari >> t.bulan >> t.tahun) && !(ss >> sisa) && tanggalValid(t)) return t;
        cout << "   ! Tanggal tidak valid. Gunakan format: hh bb tttt (contoh: 3 11 2026).\n";
    }
}

static void cetakTanggal(const Tanggal& t) {
    cout << t.hari << '/' << t.bulan << '/' << t.tahun;
}

static void tampilKategori(const string namaKategori[]) {
    for (int i = 0; i < JML_KATEGORI; i++) cout << "   " << i << " = " << namaKategori[i] << '\n';
}

// ============================== Sub-menu ==============================

static void menuTambahBuku(DaftarBuku& buku, const string namaKategori[]) {
    Buku b;
    b.totalDipinjam = 0;
    b.kode = bacaKodeBuku("Kode (BK-xxx)  : ");
    if (cariKode(buku, b.kode)) { cout << ">> Gagal (kode ganda).\n"; return; }
    b.judul   = bacaTeks("Judul          : ");
    b.penulis = bacaTeks("Penulis        : ");
    tampilKategori(namaKategori);
    b.kategori = bacaInt("Kategori (0-4) : ", 0, JML_KATEGORI - 1);
    b.tahun    = bacaInt("Tahun          : ", 1, 2100);
    b.stok     = bacaInt("Stok           : ", 0, 100000);
    cout << (tambahBuku(buku, b) ? ">> Buku berhasil ditambahkan.\n" : ">> Gagal menambahkan buku.\n");
}

static void menuUbahBuku(DaftarBuku& buku, const string namaKategori[]) {
    string kd = bacaKodeBuku("Kode buku yang diubah: ");
    const Buku* lama = cariKode(buku, kd);
    if (!lama) { cout << ">> Buku tidak ditemukan.\n"; return; }
    Buku b = *lama;
    cout << "(Isi data baru untuk " << b.kode << ")\n";
    b.judul   = bacaTeks("Judul          : ");
    b.penulis = bacaTeks("Penulis        : ");
    tampilKategori(namaKategori);
    b.kategori = bacaInt("Kategori (0-4) : ", 0, JML_KATEGORI - 1);
    b.tahun    = bacaInt("Tahun          : ", 1, 2100);
    b.stok     = bacaInt("Stok           : ", 0, 100000);
    cout << (ubahBuku(buku, kd, b) ? ">> Data buku berhasil diubah.\n" : ">> Gagal mengubah buku.\n");
}

static void menuHapusBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi) {
    string kd = bacaKodeBuku("Kode buku yang dihapus: ");
    if (!cariKode(buku, kd)) { cout << ">> Buku tidak ditemukan.\n"; return; }
    cout << (hapusBuku(buku, transaksi, kd)
             ? ">> Buku berhasil dihapus.\n"
             : ">> Gagal menghapus: buku masih dipinjam.\n");
}

static void menuUrutkan(DaftarBuku& buku) {
    cout << "Urutkan berdasarkan: 1. Kode  2. Judul  3. Jumlah dipinjam (terbanyak)\n";
    int k = bacaInt("Pilih (1-3): ", 1, 3);
    if (k == 1) urutkanKode(buku);
    else if (k == 2) urutkanJudul(buku);
    else urutkanPopuler(buku);
    cout << ">> Data buku berhasil diurutkan.\n";
    tampilBuku(buku);
}

static void menuKelolaBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi, const string namaKategori[]) {
    cout << "\n--- Kelola Buku ---\n1. Tambah  2. Ubah  3. Hapus  4. Urutkan  0. Kembali\n";
    int p = bacaInt("Pilih: ", 0, 4);
    if (p == 1) menuTambahBuku(buku, namaKategori);
    else if (p == 2) menuUbahBuku(buku, namaKategori);
    else if (p == 3) menuHapusBuku(buku, transaksi);
    else if (p == 4) menuUrutkan(buku);
}

static void menuKelolaAnggota(DaftarAnggota& anggota, const DaftarTransaksi& transaksi) {
    cout << "\n--- Kelola Anggota ---\n1. Tambah  2. Ubah  3. Tampilkan  4. Riwayat Transaksi  0. Kembali\n";
    int p = bacaInt("Pilih: ", 0, 4);
    if (p == 1) {
        Anggota a;
        a.sedangPinjam = 0;
        a.id    = bacaIdAnggota("ID (AG-xxx) : ");
        if (cariAnggota(anggota, a.id)) { cout << ">> Gagal (ID ganda).\n"; return; }
        a.nama  = bacaTeks("Nama        : ");
        a.prodi = bacaTeks("Prodi       : ");
        cout << (tambahAnggota(anggota, a) ? ">> Anggota berhasil ditambahkan.\n" : ">> Gagal menambahkan anggota.\n");
    } else if (p == 2) {
        string id = bacaIdAnggota("ID anggota yang diubah: ");
        const Anggota* lama = cariAnggota(anggota, id);
        if (!lama) { cout << ">> Anggota tidak ditemukan.\n"; return; }
        Anggota a = *lama;
        a.nama  = bacaTeks("Nama baru   : ");
        a.prodi = bacaTeks("Prodi baru  : ");
        cout << (ubahAnggota(anggota, id, a) ? ">> Data anggota berhasil diubah.\n" : ">> Gagal mengubah anggota.\n");
    } else if (p == 3) {
        tampilAnggota(anggota);
    } else if (p == 4) {
        string id = bacaIdAnggota("ID anggota: ");
        if (!cariAnggota(anggota, id)) { cout << ">> Anggota tidak ditemukan.\n"; return; }
        cout << "Riwayat transaksi " << id << ":\n";
        riwayatAnggotaRekursif(transaksi.data, transaksi.n, id);
    }
}

static void menuPinjam(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    string id = bacaIdAnggota("ID anggota  : ");
    string kd = bacaKodeBuku("Kode buku   : ");
    Tanggal t = bacaTanggal("Tanggal (hh bb tttt): ");

    const Anggota* ag = cariAnggota(anggota, id);
    const Buku* bk = cariKode(buku, kd);
    if (!ag)                                { cout << ">> Ditolak: anggota tidak terdaftar.\n"; return; }
    if (!bk)                                { cout << ">> Ditolak: buku tidak terdaftar.\n"; return; }
    if (bk->stok <= 0)                      { cout << ">> Ditolak: stok buku habis.\n"; return; }
    if (ag->sedangPinjam >= MAKS_PINJAM)    { cout << ">> Ditolak: batas " << MAKS_PINJAM << " buku sudah tercapai.\n"; return; }

    if (pinjamBuku(transaksi, buku, anggota, id, kd, t)) {
        cout << ">> Berhasil. Nomor transaksi: " << transaksi.data[transaksi.n - 1].nomor << '\n';
        cout << ">> Batas kembali: ";
        cetakTanggal(tambahHari(t, 7));
        cout << " (7 hari)\n";
    } else {
        cout << ">> Peminjaman ditolak.\n";
    }
}

static void menuKembali(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    int no = bacaInt("No Transaksi : ", 1, 1000000);
    Tanggal t = bacaTanggal("Tgl Kembali (hh bb tttt): ");
    if (kembalikanBuku(transaksi, buku, anggota, no, t)) {
        cout << ">> Buku dikembalikan. Denda: Rp" << transaksi.data[no - 1].denda << '\n';
    } else {
        cout << ">> Gagal: transaksi tidak ada, sudah selesai, atau tanggal sebelum tanggal pinjam.\n";
    }
}

static void menuCari(DaftarBuku& buku) {
    cout << "Cari berdasarkan: 1. Potongan judul  2. Kode buku\n";
    int p = bacaInt("Pilih (1-2): ", 1, 2);
    if (p == 1) {
        cariJudul(buku, bacaTeks("Kata kunci judul: "));
    } else {
        string kd = bacaKodeBuku("Kode buku: ");
        urutkanKode(buku);  // syarat binary search: data terurut menurut kode
        int idx = binarySearchKode(buku.data, 0, buku.n - 1, kd);
        if (idx < 0) {
            cout << "Buku tidak ditemukan.\n";
        } else {
            cout << "Ditemukan pada indeks " << idx << ": " << buku.data[idx].kode << " - "
                 << buku.data[idx].judul << " (Stok: " << buku.data[idx].stok << ")\n";
        }
    }
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 4);       // Kapasitas awal kecil agar pembesaran teruji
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

    const string namaKategori[JML_KATEGORI] = {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

    try {
        int pilihan;
        do {
            cout << "\n===== SiPus: Perpustakaan Mini =====\n"
                 << "1. Kelola Buku      5. Kembalikan Buku\n"
                 << "2. Kelola Anggota   6. Cari Buku\n"
                 << "3. Daftar Buku      7. Laporan Bulanan\n"
                 << "4. Pinjam Buku      8. Bandingkan Sorting (Merge vs Selection)\n"
                 << "9. Simpan Data      0. Keluar & Simpan\n";
            pilihan = bacaInt("Pilihan: ", 0, 9);

            switch (pilihan) {
                case 1: menuKelolaBuku(buku, transaksi, namaKategori); break;
                case 2: menuKelolaAnggota(anggota, transaksi); break;
                case 3: tampilBuku(buku); break;
                case 4: menuPinjam(transaksi, buku, anggota); break;
                case 5: menuKembali(transaksi, buku, anggota); break;
                case 6: menuCari(buku); break;
                case 7: {
                    int rekap[JML_KATEGORI][JML_BULAN];
                    isiRekap(transaksi, buku, rekap);
                    tampilRekap(rekap, namaKategori);
                    cout << ">> Total seluruh denda: Rp" << totalDendaRekursif(transaksi.data, transaksi.n) << endl;
                    break;
                }
                case 8: bandingkanSorting(buku); break;
                case 9:
                    cout << (simpanSemuaData(buku, anggota, transaksi)
                             ? ">> Seluruh data tersimpan ke buku.txt, anggota.txt, transaksi.txt.\n"
                             : ">> Gagal menyimpan berkas.\n");
                    break;
                default: break;
            }
        } while (pilihan != 0);
    } catch (const runtime_error&) {
        cout << "\n>> Masukan berakhir. Program ditutup.\n";
    }

    simpanSemuaData(buku, anggota, transaksi);
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
