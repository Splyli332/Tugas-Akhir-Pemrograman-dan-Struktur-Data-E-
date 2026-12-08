#include "sipus.h"
#include <iostream>
#include <iomanip>

using namespace std;

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    d.kapasitas = kapasitasAwal;
    d.n = 0;
    d.data = new Anggota[d.kapasitas];
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesarKapasitas(DaftarAnggota& d) {
    int kapBaru = (d.kapasitas == 0) ? 2 : d.kapasitas * 2;
    Anggota* temp = new Anggota[kapBaru];
    for (int i = 0; i < d.n; i++) {
        temp[i] = d.data[i];
    }
    delete[] d.data;
    d.data = temp;
    d.kapasitas = kapBaru;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) return &d.data[i];
    }
    return nullptr;
}

const Anggota* cariAnggota(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) return &d.data[i];
    }
    return nullptr;
}

// Format ID anggota: "AG-" diikuti tepat 3 digit
bool idAnggotaValid(const string& id) {
    if (id.size() != 6 || id.compare(0, 3, "AG-") != 0) return false;
    for (int i = 3; i < 6; i++) {
        if (id[i] < '0' || id[i] > '9') return false;
    }
    return true;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!idAnggotaValid(a.id) || a.nama.empty() || a.prodi.empty()) return false;
    if (cariAnggota(d, a.id) != nullptr) return false;
    if (d.n == d.kapasitas) {
        perbesarKapasitas(d);
    }
    d.data[d.n++] = a;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id, const Anggota& dataBaru) {
    Anggota* target = cariAnggota(d, id);
    if (!target) return false;
    if (dataBaru.nama.empty() || dataBaru.prodi.empty()) return false;
    target->nama = dataBaru.nama;
    target->prodi = dataBaru.prodi;
    return true;
}

void tampilAnggota(const DaftarAnggota& d) {
    cout << left << setw(10) << "ID" << setw(25) << "Nama"
         << setw(20) << "Prodi" << setw(10) << "Pinjam" << endl;
    cout << string(65, '-') << endl;
    for (int i = 0; i < d.n; i++) {
        cout << left << setw(10) << d.data[i].id
             << setw(25) << d.data[i].nama
             << setw(20) << d.data[i].prodi
             << setw(10) << d.data[i].sedangPinjam << endl;
    }
}
