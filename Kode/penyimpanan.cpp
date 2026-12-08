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

static bool muatBuku(DaftarBuku& b, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(b);
    inisialisasi(b, 4);

    string baris;
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string token;
        Buku item;

        getline(ss, item.kode, '|');
        getline(ss, item.judul, '|');
        getline(ss, item.penulis, '|');
        getline(ss, token, '|'); item.kategori = stoi(token);
        getline(ss, token, '|'); item.tahun = stoi(token);
        getline(ss, token, '|'); item.stok = stoi(token);
        getline(ss, token, '|'); item.totalDipinjam = stoi(token);

        tambahBuku(b, item);
    }
    return true;
}

static bool muatAnggota(DaftarAnggota& a, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(a);
    inisialisasi(a, 4);

    string baris;
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string token;
        Anggota item;

        getline(ss, item.id, '|');
        getline(ss, item.nama, '|');
        getline(ss, item.prodi, '|');
        getline(ss, token, '|'); item.sedangPinjam = stoi(token);

        tambahAnggota(a, item);
    }
    return true;
}

static bool muatTransaksi(DaftarTransaksi& t, const string& namaFile) {
    ifstream in(namaFile);
    if (!in.is_open()) return false;

    bebaskan(t);
    inisialisasi(t, 4);

    string baris;
    while (getline(in, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string token;
        Transaksi item;

        getline(ss, token, '|'); item.nomor = stoi(token);
        getline(ss, item.idAnggota, '|');
        getline(ss, item.kodeBuku, '|');
        getline(ss, token, '|'); item.tglPinjam.hari = stoi(token);
        getline(ss, token, '|'); item.tglPinjam.bulan = stoi(token);
        getline(ss, token, '|'); item.tglPinjam.tahun = stoi(token);
        getline(ss, token, '|'); item.tglKembali.hari = stoi(token);
        getline(ss, token, '|'); item.tglKembali.bulan = stoi(token);
        getline(ss, token, '|'); item.tglKembali.tahun = stoi(token);
        getline(ss, token, '|'); item.selesai = (stoi(token) == 1);
        getline(ss, token, '|'); item.denda = stoi(token);

        if (t.n == t.kapasitas) {
            int kapBaru = (t.kapasitas == 0) ? 2 : t.kapasitas * 2;
            Transaksi* temp = new Transaksi[kapBaru];
            for (int i = 0; i < t.n; i++) temp[i] = t.data[i];
            delete[] t.data;
            t.data = temp;
            t.kapasitas = kapBaru;
        }
        t.data[t.n++] = item;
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
