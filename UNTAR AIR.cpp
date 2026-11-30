// ==========================================================
//  SISTEM PEMESANAN KURSI PESAWAT - UNTAR AIR
//  Mata Kuliah : Pemrograman 1
//  Fitur       : denah kursi, cari kursi, pesan (+bagasi), batal,
//                rekomendasi, struk, statistik & pendapatan,
//                reset (admin), keluar
//  File data   : Kursi.txt, Harga.txt, Bagasi.txt
// ==========================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cctype>
#include <cstdlib>
using namespace std;

const string FILE_KURSI  = "Kursi.txt";
const string FILE_HARGA  = "Harga.txt";
const string FILE_BAGASI = "Bagasi.txt";

const int    JUMLAH_BARIS = 15;
const int    JUMLAH_KOLOM = 6;
const string HURUF_KURSI  = "ABCDEF";
const char   KOSONG       = '.';

// Data kelas (indeks 0 = First, 1 = Business, 2 = Economy)
const string NAMA_KELAS[3]  = {"First Class (Utama)", "Business Class (Bisnis)",
                               "Economy Class (Ekonomi)"};
const string KUNCI_KELAS[3] = {"FIRST", "BUSINESS", "ECONOMY"};
const int    BARIS_AWAL[3]  = {1, 3, 6};
const int    BARIS_AKHIR[3] = {2, 5, 15};

// Data bagasi (indeks 0 = A, 1 = B, 2 = C)
const string KUNCI_BAGASI[3] = {"A", "B", "C"};
const string KET_BAGASI[3]   = {"0-5 kg", ">5-10 kg", ">10-20 kg"};

const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";

int  hargaKelas[3]  = {1500000, 1000000, 600000};   // diisi ulang dari Harga.txt
int  hargaBagasi[3] = {100000, 175000, 300000};     // diisi ulang dari Bagasi.txt
char kursi[JUMLAH_BARIS][JUMLAH_KOLOM];             // denah kursi
string strukTerakhir = "";                          // struk transaksi terakhir

struct Tiket {
    int  baris;
    char huruf;
    char tanda;     // 'X' atau 'A'/'B'/'C'
};

// ---------------------------------------------------------
//  UTILITAS
// ---------------------------------------------------------
string rupiah(long long angka) {
    string s = to_string(angka);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) hasil = "." + hasil;
    }
    return "Rp " + hasil;
}

string tengah(const string &teks, int lebar) {
    int sisa = lebar - (int)teks.size();
    if (sisa <= 0) return teks;
    return string(sisa / 2, ' ') + teks + string(sisa - sisa / 2, ' ');
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int indeksBagasi(char tanda) {          // 'A'->0, 'B'->1, 'C'->2, lainnya -> -1
    if (tanda == 'A') return 0;
    if (tanda == 'B') return 1;
    if (tanda == 'C') return 2;
    return -1;
}

// ---------------------------------------------------------
//  FILE
// ---------------------------------------------------------
void simpanKursi() {
    ofstream f(FILE_KURSI);
    for (int i = 0; i < JUMLAH_BARIS; i++) {
        for (int j = 0; j < JUMLAH_KOLOM; j++) {
            f << kursi[i][j];
            if (j < JUMLAH_KOLOM - 1) f << " ";
        }
        f << "\n";
    }
}

void kosongkanKursi() {
    for (int i = 0; i < JUMLAH_BARIS; i++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            kursi[i][j] = KOSONG;
}

void bacaKursi() {
    ifstream f(FILE_KURSI);
    if (!f) {                           // file belum ada -> buat baru
        kosongkanKursi();
        simpanKursi();
        return;
    }
    for (int i = 0; i < JUMLAH_BARIS; i++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            if (!(f >> kursi[i][j])) kursi[i][j] = KOSONG;
}

// Membaca file berformat "KUNCI=nilai". Jika file belum ada, dibuat dari nilai awal.
void bacaPasangan(const string &namaFile, const string kunci[], int nilai[], int n) {
    ifstream cek(namaFile);
    if (!cek) {
        ofstream baru(namaFile);
        for (int i = 0; i < n; i++) baru << kunci[i] << "=" << nilai[i] << "\n";
        return;
    }
    string baris;
    while (getline(cek, baris)) {
        size_t pos = baris.find('=');
        if (pos == string::npos) continue;
        string k = trim(baris.substr(0, pos));
        for (size_t c = 0; c < k.size(); c++) k[c] = toupper(k[c]);
        int v = atoi(trim(baris.substr(pos + 1)).c_str());
        for (int i = 0; i < n; i++)
            if (k == kunci[i]) nilai[i] = v;
    }
}

int inputAngka(const string &pesan, int minimal, int maksimal) {
    while (true) {
        cout << pesan;
        string s = bacaBaris();
        bool angka = !s.empty() && s.size() <= 9;
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit((unsigned char)s[i])) angka = false;
        if (angka) {
            int nilai = atoi(s.c_str());
            if (nilai >= minimal && nilai <= maksimal) return nilai;
        }
        cout << "  [!] Masukkan angka " << minimal << " - " << maksimal << ".\n";
    }
}

char inputHurufKursi(const string &pesan) {
    while (true) {
        cout << pesan;
        string s = bacaBaris();
        if (s.size() == 1) {
            char h = toupper(s[0]);
            if (HURUF_KURSI.find(h) != string::npos) return h;
        }
        cout << "  [!] Huruf kursi harus salah satu dari A, B, C, D, E, F.\n";
    }
}

bool inputYaTidak(const string &pesan) {
    while (true) {
        cout << pesan;
        string s = bacaBaris();
        if (s == "Y" || s == "y") return true;
        if (s == "T" || s == "t") return false;
        cout << "  [!] Jawab dengan Y atau T.\n";
    }
}

int kelasDariBaris(int baris) {
    for (int k = 0; k < 3; k++)
        if (baris >= BARIS_AWAL[k] && baris <= BARIS_AKHIR[k]) return k;
    return -1;
}

int hitungKosongKelas(int k) {
    int jumlah = 0;
    for (int b = BARIS_AWAL[k]; b <= BARIS_AKHIR[k]; b++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            if (kursi[b - 1][j] == KOSONG) jumlah++;
    return jumlah;

bool cariKosongPertama(int k, int &baris, char &huruf) {
    for (int b = BARIS_AWAL[k]; b <= BARIS_AKHIR[k]; b++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            if (kursi[b - 1][j] == KOSONG) {
                baris = b;
                huruf = HURUF_KURSI[j];
                return true;
            }
    return false;
}
