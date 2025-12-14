/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: Kendaraan.cpp
 * Deskripsi: Implementasi (Isi kode) dari Class Kendaraan.
 * Di sini logika bisnis (seperti hitung harga) ditulis.
 */

#include "Kendaraan.h" // Wajib meng-include resepnya
#include <iostream>

using namespace std;

// ==========================================
// 1. IMPLEMENTASI CONSTRUCTOR
// ==========================================

// Constructor Kosong (Default)
// Dipakai saat kita bikin array: Kendaraan daftar[100];
Kendaraan::Kendaraan() {
    this->platNomor = "";
    this->jenisKendaraan = "";
    this->jamMasuk = 0;
}

// Constructor dengan Parameter
// Dipakai saat ada kendaraan baru masuk: Kendaraan("AB 1234 XY", "Motor", 8);
Kendaraan::Kendaraan(string p, string j, int jam) {
    this->platNomor = p;
    this->jenisKendaraan = j;
    this->jamMasuk = jam;
}

// ==========================================
// 2. IMPLEMENTASI GETTER (Pengambil Data)
// ==========================================

string Kendaraan::getPlatNomor() const {
    return this->platNomor;
}

string Kendaraan::getJenisKendaraan() const {
    return this->jenisKendaraan;
}

int Kendaraan::getJamMasuk() const {
    return this->jamMasuk;
}

// ==========================================
// 3. IMPLEMENTASI SETTER (Pengubah Data)
// ==========================================

void Kendaraan::setPlatNomor(string p) {
    this->platNomor = p;
}

void Kendaraan::setJenisKendaraan(string j) {
    this->jenisKendaraan = j;
}

void Kendaraan::setJamMasuk(int jam) {
    this->jamMasuk = jam;
}

// ==========================================
// 4. BUSINESS LOGIC (LOGIKA UTAMA)
// ==========================================

// Fungsi menghitung biaya parkir
// Logika: Tentukan harga per jam dulu, baru dikali durasi
int Kendaraan::hitungBiaya(int jamKeluar) const {
    int tarifPerJam = 0;

    // Cek jenis kendaraan (Case Sensitive: huruf besar/kecil berpengaruh)
    // Bisa dikembangkan nanti biar tidak case sensitive
    if (this->jenisKendaraan == "Mobil") {
        tarifPerJam = 5000; // Misal harga mobil 5000/jam
    } else if (this->jenisKendaraan == "Motor") {
        tarifPerJam = 2000; // Misal harga motor 2000/jam
    } else {
        tarifPerJam = 1000; // Harga default (sepeda, dll)
    }

    // Hitung durasi
    int durasi = jamKeluar - this->jamMasuk;
    
    // Validasi: Kalau durasinya negatif (aneh), anggap 0 atau 1 jam minimal
    if (durasi < 1) {
        durasi = 1; 
    }

    return durasi * tarifPerJam;
}

// Fungsi menampilkan info
void Kendaraan::printInfo() const {
    cout << "Plat Nomor : " << this->platNomor << endl;
    cout << "Jenis      : " << this->jenisKendaraan << endl;
    cout << "Jam Masuk  : " << this->jamMasuk << ".00" << endl;
}