/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: Kendaraan.h
 * Deskripsi: Header file untuk mendefinisikan Class Kendaraan.
 * Ini adalah "cetakan" untuk objek mobil/motor.
 */

#ifndef KENDARAAN_H
#define KENDARAAN_H

#include <string>
#include <iostream>

using namespace std;

class Kendaraan {
private:
    // Atribut (Data) - Dibuat Private agar aman (Encapsulation)
    string platNomor;
    string jenisKendaraan; // Bisa diisi "Motor" atau "Mobil"
    int jamMasuk;          // Kita pakai integer jam (0-23) biar simpel hitungnya

public:
    // 1. CONSTRUCTOR
    // Constructor Kosong (Default), wajib ada jika kita pakai Array nanti
    Kendaraan(); 
    
    // Constructor dengan Parameter (untuk membuat kendaraan baru saat input)
    Kendaraan(string p, string j, int jam);

    // 2. GETTER (ACCESSOR)
    // Fungsi untuk mengambil data (hanya baca, tidak mengubah data)
    // Kita kasih 'const' di belakang karena fungsi ini tidak boleh merubah isi objek
    string getPlatNomor() const;
    string getJenisKendaraan() const;
    int getJamMasuk() const;

    // 3. SETTER (MUTATOR)
    // Fungsi untuk mengubah data (jika nanti dibutuhkan edit data)
    void setPlatNomor(string p);
    void setJenisKendaraan(string j);
    void setJamMasuk(int jam);

    // 4. BUSINESS LOGIC (LOGIKA UTAMA)
    // Menghitung biaya parkir berdasarkan jam keluar
    // Rumus: (Jam Keluar - Jam Masuk) * Harga per Jenis
    int hitungBiaya(int jamKeluar) const;

    // Menampilkan info lengkap kendaraan ke layar
    void printInfo() const;
};

#endif // KENDARAAN_H