/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: LahanParkir.cpp
 * Deskripsi: Implementasi manajemen array kendaraan.
 * Berisi logika tambah data, hapus data (geser array), dan file handling.
 */

#include "LahanParkir.h"
#include <iostream>
#include <fstream>
#include <sstream> // Untuk membaca file string per baris

using namespace std;

// Constructor: Set jumlah kendaraan awal jadi 0
LahanParkir::LahanParkir() {
    this->jumlahKendaraan = 0;
}

// ==========================================
// 1. FITUR MASUK (ADD)
// ==========================================
void LahanParkir::parkirMasuk(const Kendaraan& k) {
    // Cek apakah parkiran penuh?
    if (this->jumlahKendaraan >= MAX_KAPASITAS) {
        cout << "[ERROR] Parkiran Penuh! Tidak bisa masuk." << endl;
        return;
    }

    // Masukkan ke array di posisi index terakhir
    this->daftarKendaraan[this->jumlahKendaraan] = k;
    
    // Tambah counter jumlah
    this->jumlahKendaraan++;
    
    cout << "Kendaraan " << k.getPlatNomor() << " berhasil masuk." << endl;
}

// ==========================================
// 2. FITUR KELUAR (REMOVE & CALCULATE)
// ==========================================
int LahanParkir::parkirKeluar(string platNomor, int jamKeluar) {
    // Cari dulu posisinya ada di index ke berapa?
    int index = cariPosisiKendaraan(platNomor);

    // Kalau tidak ketemu (index -1)
    if (index == -1) {
        cout << "[ERROR] Kendaraan tidak ditemukan!" << endl;
        return 0;
    }

    // Ambil data kendaraannya dulu buat hitung biaya
    Kendaraan k = this->daftarKendaraan[index];
    int biaya = k.hitungBiaya(jamKeluar);

    // HAPUS DATA DARI ARRAY (Algoritma Geser Kiri)
    // Supaya array tidak bolong, data sebelah kanannya digeser ke kiri
    for (int i = index; i < this->jumlahKendaraan - 1; i++) {
        this->daftarKendaraan[i] = this->daftarKendaraan[i + 1];
    }

    // Kurangi jumlah kendaraan
    this->jumlahKendaraan--;

    cout << "Kendaraan " << platNomor << " berhasil keluar." << endl;
    return biaya;
}

// ==========================================
// 3. UTILITY (Fungsi Bantuan)
// ==========================================
int LahanParkir::getJumlahKendaraan() const {
    return this->jumlahKendaraan;
}

Kendaraan LahanParkir::getKendaraanDi(int index) const {
    // Validasi index biar ga error
    if (index >= 0 && index < jumlahKendaraan) {
        return daftarKendaraan[index];
    }
    // Return dummy kalau index ngaco (Safety)
    return Kendaraan(); 
}

int LahanParkir::cariPosisiKendaraan(string platNomor) const {
    // Loop cari satu-satu
    for (int i = 0; i < this->jumlahKendaraan; i++) {
        if (this->daftarKendaraan[i].getPlatNomor() == platNomor) {
            return i; // Ketemu! Kembalikan indexnya
        }
    }
    return -1; // Ga ketemu
}

// ==========================================
// 4. FILE HANDLING (Simpan & Baca File)
// ==========================================
void LahanParkir::simpanData() {
    ofstream outFile("output.txt"); // Membuka file untuk ditulis

    if (!outFile.is_open()) {
        cout << "[ERROR] Gagal membuka file output.txt" << endl;
        return;
    }

    // Tulis Header Laporan
    outFile << "LAPORAN KENDARAAN TERPARKIR" << endl;
    outFile << "===========================" << endl;
    
    // Loop tulis data satu per satu
    for (int i = 0; i < this->jumlahKendaraan; i++) {
        Kendaraan k = this->daftarKendaraan[i];
        outFile << k.getPlatNomor() << "," 
                << k.getJenisKendaraan() << "," 
                << k.getJamMasuk() << endl;
    }

    outFile.close();
    cout << "Data berhasil disimpan ke output.txt" << endl;
}

void LahanParkir::muatData() {
    ifstream inFile("input.txt"); // Membuka file untuk dibaca

    if (!inFile.is_open()) {
        cout << "[INFO] File input.txt tidak ditemukan, mulai dengan parkiran kosong." << endl;
        return;
    }

    string line;
    // Baca baris per baris
    while (getline(inFile, line)) {
        stringstream ss(line);
        string plat, jenis, jamStr;
        
        // Asumsi format di txt: AB1234XY,Motor,8
        getline(ss, plat, ',');
        getline(ss, jenis, ',');
        getline(ss, jamStr, ',');
        
        // Ubah jam string ke int
        int jam = 0;
        try {
            jam = stoi(jamStr);
        } catch (...) {
            jam = 0; // Safety kalau error konversi
        }

        // Masukkan ke array
        Kendaraan k(plat, jenis, jam);
        parkirMasuk(k);
    }
    
    inFile.close();
    cout << "Data berhasil dimuat dari input.txt" << endl;
}

void LahanParkir::tampilkanDenah() const {
    cout << "\n --- DENAH SLOT PARKIR ---" << endl;
    
    // Misal kita tampilkan 10 slot per baris
    // MAX_KAPASITAS tadi kan 100, kita batasi tampilan 20 slot aja biar ga penuh layar
    int batasTampil = 20; 

    for (int i = 0; i < batasTampil; i++) {
        // Cek apakah slot ini ada isinya?
        if (i < this->jumlahKendaraan) {
            // Kalau ada isinya, kita cek jenisnya biar beda warna/simbol
            if (this->daftarKendaraan[i].getJenisKendaraan() == "Mobil") {
                cout << " [MOBIL] ";
            } else {
                cout << " [MOTOR] ";
            }
        } else {
            // Kalau kosong
            cout << " [  " << (i + 1) << "  ] ";
        }

        // Ganti baris setiap 5 slot biar rapi
        if ((i + 1) % 5 == 0) {
            cout << endl << endl;
        }
    }
    cout << " *Hanya menampilkan 20 slot pertama untuk visualisasi" << endl;
}