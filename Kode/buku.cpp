#include "sipus.h"
#include <iostream>
#include <iomanip>

using namespace std;

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    d.kapasitas = kapasitasAwal;
    d.n = 0;
    d.data = new Buku[d.kapasitas];
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesarKapasitas(DaftarBuku& d) {
    int kapBaru = (d.kapasitas == 0) ? 2 : d.kapasitas * 2;
    Buku* temp = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) {
        temp[i] = d.data[i];
    }
    delete[] d.data;
    d.data = temp;
    d.kapasitas = kapBaru;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return &d.data[i];
    }
    return nullptr;
}

const Buku* cariKode(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return &d.data[i];
    }
    return nullptr;
}

// Format kode buku: "BK-" diikuti tepat 3 digit
bool kodeBukuValid(const string& kode) {
    if (kode.size() != 6 || kode.compare(0, 3, "BK-") != 0) return false;
    for (int i = 3; i < 6; i++) {
        if (kode[i] < '0' || kode[i] > '9') return false;
    }
    return true;
}

static bool dataBukuValid(const Buku& b) {
    return !b.judul.empty() && !b.penulis.empty() &&
           b.kategori >= 0 && b.kategori < JML_KATEGORI &&
           b.tahun > 0 && b.stok >= 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode) || !dataBukuValid(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;
    if (d.n == d.kapasitas) {
        perbesarKapasitas(d);
    }
    d.data[d.n++] = b;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& dataBaru) {
    Buku* target = cariKode(d, kode);
    if (!target) return false;
    if (!dataBukuValid(dataBaru)) return false;
    target->judul = dataBaru.judul;
    target->penulis = dataBaru.penulis;
    target->kategori = dataBaru.kategori;
    target->tahun = dataBaru.tahun;
    target->stok = dataBaru.stok;
    return true;
}

bool hapusBuku(DaftarBuku& d, const DaftarTransaksi& t, const string& kode) {
    // Aturan bisnis: Buku yang masih dipinjam tidak boleh dihapus
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai) {
            return false;
        }
    }

    int idx = -1;
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return false;
    for (int i = idx; i < d.n - 1; i++) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

void tampilBuku(const DaftarBuku& d) {
    cout << left << setw(10) << "Kode" << setw(25) << "Judul"
         << setw(18) << "Penulis" << setw(6) << "Thn" << setw(6) << "Stok" << endl;
    cout << string(65, '-') << endl;
    for (int i = 0; i < d.n; i++) {
        cout << left << setw(10) << d.data[i].kode
             << setw(25) << d.data[i].judul
             << setw(18) << d.data[i].penulis
             << setw(6) << d.data[i].tahun
             << setw(6) << d.data[i].stok << endl;
    }
}

static string toLowerStr(string s) {
    for (char& c : s) c = tolower(static_cast<unsigned char>(c));
    return s;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string key = toLowerStr(kata);
    bool ketemu = false;
    for (int i = 0; i < d.n; i++) {
        if (toLowerStr(d.data[i].judul).find(key) != string::npos) {
            cout << d.data[i].kode << " - " << d.data[i].judul << " (Stok: " << d.data[i].stok << ")\n";
            ketemu = true;
        }
    }
    if (!ketemu) cout << "Buku tidak ditemukan.\n";
}

// Selection Sort manual berdasarkan kode (F6)
void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (d.data[j].kode < d.data[minIdx].kode) minIdx = j;
        }
        if (minIdx != i) {
            Buku temp = d.data[i];
            d.data[i] = d.data[minIdx];
            d.data[minIdx] = temp;
        }
    }
}

void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (toLowerStr(d.data[j].judul) < toLowerStr(d.data[minIdx].judul)) minIdx = j;
        }
        if (minIdx != i) {
            Buku temp = d.data[i];
            d.data[i] = d.data[minIdx];
            d.data[minIdx] = temp;
        }
    }
}

void urutkanPopuler(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (d.data[j].totalDipinjam > d.data[maxIdx].totalDipinjam) maxIdx = j;
        }
        if (maxIdx != i) {
            Buku temp = d.data[i];
            d.data[i] = d.data[maxIdx];
            d.data[maxIdx] = temp;
        }
    }
}

// Binary Search Rekursif (F5)
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (arr[tengah].kode > kode) return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// ---- Fitur Tambahan B: Merge Sort Rekursif & Perbandingan ----
static void gabungKode(Buku arr[], int kiri, int tengah, int kanan, long long& perbandingan) {
    int n1 = tengah - kiri + 1;
    int n2 = kanan - tengah;

    Buku* L = new Buku[n1];
    Buku* R = new Buku[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[kiri + i];
    for (int j = 0; j < n2; j++) R[j] = arr[tengah + 1 + j];

    int i = 0, j = 0, k = kiri;
    while (i < n1 && j < n2) {
        perbandingan++;
        if (L[i].kode <= R[j].kode) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSortKodeRekursif(Buku arr[], int kiri, int kanan, long long& perbandingan) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortKodeRekursif(arr, kiri, tengah, perbandingan);
    mergeSortKodeRekursif(arr, tengah + 1, kanan, perbandingan);
    gabungKode(arr, kiri, tengah, kanan, perbandingan);
}

void selectionSortKodeHitung(Buku arr[], int n, long long& perbandingan) {
    perbandingan = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            perbandingan++;
            if (arr[j].kode < arr[minIdx].kode) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Buku temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

void bandingkanSorting(const DaftarBuku& d) {
    if (d.n <= 1) {
        cout << "Minimal diperlukan 2 data buku untuk membandingkan algoritma.\n";
        return;
    }

    Buku* salinanSel = new Buku[d.n];
    Buku* salinanMerge = new Buku[d.n];
    for (int i = 0; i < d.n; i++) {
        salinanSel[i] = d.data[i];
        salinanMerge[i] = d.data[i];
    }

    long long compSelection = 0;
    long long compMerge = 0;

    selectionSortKodeHitung(salinanSel, d.n, compSelection);
    mergeSortKodeRekursif(salinanMerge, 0, d.n - 1, compMerge);

    cout << "\n=== PERBANDINGAN ALGORITMA PENGURUTAN (" << d.n << " Data Buku) ===\n";
    cout << "1. Selection Sort (Iteratif O(n^2)) : " << compSelection << " perbandingan\n";
    cout << "2. Merge Sort (Rekursif O(n log n)) : " << compMerge << " perbandingan\n";

    delete[] salinanSel;
    delete[] salinanMerge;
}
