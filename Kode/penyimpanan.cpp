#include "sipus.h"
#include <fstream>
#include <sstream>

using namespace std;

static bool simpanBuku(const DaftarBuku& b, const string& namaFile) {
    ofstream out(namaFile);
    if (!out.is_open()) return false;
    for (int i = 0; i < b.n; i++) {
        out << b.data[i].kode << '|'
            << b.data[i].judul << '|'
            << b.data[i].penulis << '|'
            << b.data[i].kategori << '|'
            << b.data[i].tahun << '|'
            << b.data[i].stok << '|'
            << b.data[i].totalDipinjam << '\n';
    }
    return true;
}

static bool simpanAnggota(const DaftarAnggota& a, const string& namaFile) {
    ofstream out(namaFile);
    if (!out.is_open()) return false;
    for (int i = 0; i < a.n; i++) {
        out << a.data[i].id << '|'
            << a.data[i].nama << '|'
            << a.data[i].prodi << '|'
            << a.data[i].sedangPinjam << '\n';
    }
    return true;
}

static bool simpanTransaksi(const DaftarTransaksi& t, const string& namaFile) {
    ofstream out(namaFile);
    if (!out.is_open()) return false;
    for (int i = 0; i < t.n; i++) {
        out << t.data[i].nomor << '|'
            << t.data[i].idAnggota << '|'
            << t.data[i].kodeBuku << '|'
            << t.data[i].tglPinjam.hari << '|'
            << t.data[i].tglPinjam.bulan << '|'
            << t.data[i].tglPinjam.tahun << '|'
            << t.data[i].tglKembali.hari << '|'
            << t.data[i].tglKembali.bulan << '|'
            << t.data[i].tglKembali.tahun << '|'
            << (t.data[i].selesai ? 1 : 0) << '|'
            << t.data[i].denda << '\n';
    }
    return true;
}

bool simpanSemuaData(const DaftarBuku& b, const DaftarAnggota& a, const DaftarTransaksi& t,
                     const string& fileBuku, const string& fileAnggota, const string& fileTransaksi) {
    return simpanBuku(b, fileBuku) &&
           simpanAnggota(a, fileAnggota) &&
           simpanTransaksi(t, fileTransaksi);
}

// Memecah satu baris berformat "a|b|c|..." menjadi maks kolom; mengembalikan jumlah kolom
static int pecahBaris(const string& baris, string f[], int maks) {
    int jml = 0;
    stringstream ss(baris);
    string token;
    while (jml < maks && getline(ss, token, '|')) f[jml++] = token;
    return jml;
}

// Konversi string ke int dengan aman (false bila bukan angka utuh)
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

// Baris yang rusak/tidak lengkap dilewati agar program tidak berhenti mendadak
static bool muatBuku(DaftarBuku& b, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(b);
    inisialisasi(b, 4);

    string baris, f[7];
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        if (pecahBaris(baris, f, 7) != 7) continue;
        Buku item;
        item.kode = f[0]; item.judul = f[1]; item.penulis = f[2];
        if (!keInt(f[3], item.kategori) || !keInt(f[4], item.tahun) ||
            !keInt(f[5], item.stok) || !keInt(f[6], item.totalDipinjam)) continue;
        tambahBuku(b, item);
    }
    return true;
}

static bool muatAnggota(DaftarAnggota& a, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(a);
    inisialisasi(a, 4);

    string baris, f[4];
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        if (pecahBaris(baris, f, 4) != 4) continue;
        Anggota item;
        item.id = f[0]; item.nama = f[1]; item.prodi = f[2];
        if (!keInt(f[3], item.sedangPinjam)) continue;
        tambahAnggota(a, item);
    }
    return true;
}

static bool muatTransaksi(DaftarTransaksi& t, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(t);
    inisialisasi(t, 4);

    string baris, f[11];
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        if (pecahBaris(baris, f, 11) != 11) continue;
        Transaksi item;
        int selesai = 0;
        item.idAnggota = f[1]; item.kodeBuku = f[2];
        if (!keInt(f[0], item.nomor) ||
            !keInt(f[3], item.tglPinjam.hari) || !keInt(f[4], item.tglPinjam.bulan) ||
            !keInt(f[5], item.tglPinjam.tahun) || !keInt(f[6], item.tglKembali.hari) ||
            !keInt(f[7], item.tglKembali.bulan) || !keInt(f[8], item.tglKembali.tahun) ||
            !keInt(f[9], selesai) || !keInt(f[10], item.denda)) continue;
        item.selesai = (selesai == 1);
        tambahTransaksi(t, item);
    }
    return true;
}

bool muatSemuaData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
                   const string& fileBuku, const string& fileAnggota, const string& fileTransaksi) {
    bool okB = muatBuku(b, fileBuku);
    bool okA = muatAnggota(a, fileAnggota);
    bool okT = muatTransaksi(t, fileTransaksi);
    return okB && okA && okT;
}
