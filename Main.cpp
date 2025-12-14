/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: Main.cpp
 * Deskripsi: Pintu masuk utama program (Entry Point).
 * Hanya bertugas memanggil Controller untuk menjalankan menu.
 */

#include "Controller.h"
#include <iostream>

using namespace std;

int main() {
    // 1. Buat objek Controller
    Controller appParkir;

    // 2. Jalankan aplikasinya
    appParkir.jalankanMenu();

    return 0;
}