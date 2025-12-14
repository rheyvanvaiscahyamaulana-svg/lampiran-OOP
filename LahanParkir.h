/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: LahanParkir.h
 * Deskripsi: Header file untuk manajemen daftar kendaraan.
 * Berisi Array untuk menampung kendaraan dan fungsi Add/Remove.
 */

#ifndef LAHANPARKIR_H
#define LAHANPARKIR_H

#include "Kendaraan.h" // Kita butuh ini karena mau menyimpan objek Kendaraan
#include <fstream>     // Untuk simpan/baca file (txt)

// Menentukan kapasitas maksimal parkiran (Array Size)
const int MAX_KAPASITAS = 100;

class LahanParkir {
private:
    // 1. DATA (State)
    // Array of Object: Menyimpan banyak kendaraan
    Kendaraan daftarKendaraan[MAX_KAPASITAS]; 
    
    // Menghitung ada berapa kendaraan yang sedang parkir saat ini
    int jumlahKendaraan;

public:
    // Constructor
    LahanParkir();

    // 2. CORE FEATURES (Fitur Utama)
    // Masuk Parkir: Menerima objek kendaraan baru
    // Kita pakai 'const &' biar hemat memori (pass by reference)
    void parkirMasuk(const Kendaraan& k);

    // Keluar Parkir: Menghapus kendaraan berdasarkan plat, lalu mengembalikan biaya
    // Return value int adalah nominal harga yang harus dibayar
    int parkirKeluar(string platNomor, int jamKeluar);

    // 3. UTILITY (Fungsi Bantuan)
    // Mengambil jumlah kendaraan saat ini (untuk looping di Controller)
    int getJumlahKendaraan() const;

    // Mengambil data kendaraan pada urutan tertentu (index ke-i)
    Kendaraan getKendaraanDi(int index) const;

    // Mencari posisi index array berdasarkan plat nomor (Return -1 jika tidak ketemu)
    int cariPosisiKendaraan(string platNomor) const;

    // 4. FILE HANDLING (Syarat Project)
    // Menyimpan semua data array ke output.txt
    void simpanData();
    
    // Membaca data dari input.txt saat program mulai
    void muatData();

    // Di dalam class LahanParkir public:
void tampilkanDenah() const;
};

#endif // LAHANPARKIR_H