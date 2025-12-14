/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: Controller.h
 * Deskripsi: Header file untuk mengontrol alur aplikasi (Menu Utama).
 * Menghubungkan input user (keyboard) dengan LahanParkir.
 */

#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "LahanParkir.h"

class Controller {
private:
    // Controller punya akses ke LahanParkir
    // Ini namanya Composition: Controller "memiliki" LahanParkir
    LahanParkir lahan; 

public:
    // Fungsi utama yang akan dipanggil di Main.cpp
    // Isinya loop menu (while loop)
    void jalankanMenu();
    
    // Fungsi-fungsi pembantu agar kodingan menu rapi
    void tampilkanMenuUtama();
    void prosesMasuk();
    void prosesKeluar();
    void prosesTampilData();
};

#endif // CONTROLLER_H