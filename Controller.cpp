/**
 * Project: Sistem Parkir (Final Exam Semester 1)
 * File: Controller.cpp
 * Deskripsi: Implementasi Menu UI dengan Tampilan Cantik (Warna & Tabel).
 */

#include "Controller.h"
#include <iostream>
#include <conio.h> 
#include <iomanip> // [BARU] Library untuk merapikan tabel (setw)


using namespace std;

// [BARU] Kode Warna ANSI (Supaya terminal berwarna)
// Note: Ini berjalan di Terminal VS Code & Windows 10/11
const string RESET   = "\033[0m";
const string MERAH   = "\033[31m";
const string HIJAU   = "\033[32m";
const string KUNING  = "\033[33m";
const string BIRU    = "\033[36m"; // Cyan
const string TEBAL   = "\033[1m";

void Controller::jalankanMenu() {
    lahan.muatData();
    
    int pilihan = 0;
    do {
        system("cls"); // Bersihkan layar
        
        tampilkanMenuUtama();
        
        cout << TEBAL << " [?] Masukkan Pilihan [1-5]: " << RESET;
        cin >> pilihan;

        if(cin.fail()) {
            cin.clear();
            cin.ignore();
            pilihan = 0;
        }

        switch (pilihan) {
            case 1:
                prosesMasuk();
                break;
            case 2:
                prosesKeluar();
                break;
            case 3:
                prosesTampilData();
                break;
            case 4:
                lahan.simpanData();
                // Pesan sukses warna hijau
                cout << "\n" << HIJAU << " [OK] Data berhasil disimpan!" << RESET << endl;
                cout << " Tekan sembarang tombol...";
                getch();
                break;
            case 5:
                cout << "\n" << BIRU << " Terima kasih! Sampai jumpa." << RESET << endl;
                break;
            default:
                cout << "\n" << MERAH << " [ERROR] Pilihan tidak valid!" << RESET << endl;
                getch();
        }
    } while (pilihan != 5);
}

void Controller::tampilkanMenuUtama() {
    // ASCII Art Header
    cout << BIRU << " ================================================= " << RESET << endl;
    cout << BIRU << "  ____            _    _        " << endl;
    cout << " |  _ \\ __ _ _ __| | _(_)_ __   " << endl;
    cout << " | |_) / _` | '__| |/ / | '__|  " << endl;
    cout << " |  __/ (_| | |  |   <| | |     " << endl;
    cout << " |_|   \\__,_|_|  |_|\\_\\_|_|     " << endl;
    cout << "                                " << RESET << endl;
    cout << " SISTEM PARKIR KENDARAAN (OOP C++) " << endl;
    cout << BIRU << " ================================================= " << RESET << endl;
    
    // Status Bar sederhana
    cout << " Status: " << KUNING << lahan.getJumlahKendaraan() << " Kendaraan" << RESET << " sedang parkir." << endl;
    cout << BIRU << " ------------------------------------------------- " << RESET << endl;
    
    // Menu List
    cout << "  [1] " << HIJAU << "Parkir Masuk (Check-In)" << RESET << endl;
    cout << "  [2] " << MERAH << "Parkir Keluar (Check-Out)" << RESET << endl;
    cout << "  [3] Lihat Daftar Kendaraan" << endl;
    cout << "  [4] Simpan Data ke File" << endl;
    cout << "  [5] Keluar Aplikasi" << endl;
    cout << BIRU << " ================================================= " << RESET << endl;
}

void Controller::prosesMasuk() {
    string p, j;
    int jam;
    int pilihanJenis; // Variabel baru buat nampung angka pilihan user

    cout << "\n" << HIJAU << " --- FORM CHECK-IN KENDARAAN --- " << RESET << endl;
    cout << " Masukkan Plat Nomor : ";
    cin >> p;
    
    // --- [MODIFIKASI] GANTI KETIK MANUAL JADI PILIHAN MENU ---
    cout << " Pilih Jenis Kendaraan:" << endl;
    cout << "  [1] Mobil" << endl;
    cout << "  [2] Motor" << endl;
    cout << " Masukkan Pilihan (1/2) : ";
    cin >> pilihanJenis;

    // Logika menerjemahkan Angka menjadi Kata
    if (pilihanJenis == 1) {
        j = "Mobil";
    } else if (pilihanJenis == 2) {
        j = "Motor";
    } else {
        // Error handling simpel: Kalau user input angka 3, 4, dst
        cout << MERAH << " [!] Pilihan tidak valid. Default ke Motor." << RESET << endl;
        j = "Motor";
    }
    // ---------------------------------------------------------
    
    cout << " Jam Masuk (0-23)       : ";
    cin >> jam;

    // Membuat objek dengan data yang sudah dipilih tadi
    Kendaraan kBaru(p, j, jam);
    
    // Masukkan ke lahan parkir
    lahan.parkirMasuk(kBaru); 
    
    cout << "\n Tekan sembarang tombol kembali...";
    getch();
}

void Controller::prosesKeluar() {
    string p;
    int jamKeluar;
    
    cout << "\n" << MERAH << " --- FORM CHECK-OUT KENDARAAN --- " << RESET << endl;
    cout << " Masukkan Plat Nomor : ";
    cin >> p;
    
    cout << " Jam Keluar (0-23)   : ";
    cin >> jamKeluar;

    int biaya = lahan.parkirKeluar(p, jamKeluar);

    if (biaya > 0) {
        cout << "\n" << KUNING << " ################################# " << RESET << endl;
        cout << "  STRUK PEMBAYARAN PARKIR" << endl;
        cout << "  Plat Nomor : " << p << endl;
        cout << "  Total Bayar: " << HIJAU << "Rp " << biaya << RESET << endl;
        cout << KUNING << " ################################# " << RESET << endl;
    } 

    cout << "\n Tekan sembarang tombol kembali...";
    getch();
}

void Controller::prosesTampilData() {
    system("cls");
    
    // --- [BARU] VISUALISASI DENAH ---
    // Panggil fungsi denah yang sudah kamu buat di LahanParkir.cpp tadi
    cout << HIJAU << " === VISUALISASI DENAH PARKIR === " << RESET << endl;
    lahan.tampilkanDenah(); 
    cout << " ================================== " << endl << endl;
    // --------------------------------


    cout << "\n" << BIRU << " --- DETAIL TABEL DATA --- " << RESET << endl;

    if (lahan.getJumlahKendaraan() == 0) {
        cout << "\n" << MERAH << " [INFO] Parkiran sedang kosong melompong." << RESET << endl;
    } else {
        // HEADER TABEL
        cout << " ------------------------------------------------------ " << endl;
        cout << " | " << left << setw(4) << "No" 
             << " | " << left << setw(15) << "Plat Nomor" 
             << " | " << left << setw(10) << "Jenis" 
             << " | " << left << setw(10) << "Jam Masuk" << " |" << endl;
        cout << " ------------------------------------------------------ " << endl;

        for (int i = 0; i < lahan.getJumlahKendaraan(); i++) {
            Kendaraan k = lahan.getKendaraanDi(i);
            
            // ISI TABEL
            cout << " | " << left << setw(4) << (i + 1)
                 << " | " << left << setw(15) << k.getPlatNomor()
                 << " | " << left << setw(10) << k.getJenisKendaraan()
                 << " | " << left << setw(10) << k.getJamMasuk() << " |" << endl;
        }
        cout << " ------------------------------------------------------ " << endl;
    }
    
    cout << "\n Tekan sembarang tombol kembali...";
    getch();
}
