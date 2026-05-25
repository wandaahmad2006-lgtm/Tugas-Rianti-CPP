#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

// 1. STRUKTUR DATA UTAMA (MODEL FLAT REKORD)
struct DataAkademik {
    string nimSiswa;
    string namaSiswa;
    float poinTugas;
    float poinUts;
    float poinUas;
};

const string NAMA_DOKUMEN = "database_nilai.txt";
const int KAPASITAS = 100;

// 2. FUNGSI EVALUASI NILAI AKHIR (20% Tugas, 30% UTS, 50% UAS)
float evaluasiNilaiAkhir(const DataAkademik& record) {
    return (record.poinTugas * 0.20f) + (record.poinUts * 0.30f) + (record.poinUas * 0.50f);
}

// 3. FUNGSI INJEKSI DATA AWAL (Otomatis Memasang Data Rianti r kulupani)
void muatDataBawaan(DataAkademik gudang[], int& total) {
    gudang[total].nimSiswa = "F401125028";
    gudang[total].namaSiswa = "Rianti r kulupani";
    gudang[total].poinTugas = 85.0f;
    gudang[total].poinUts = 90.0f;
    gudang[total].poinUas = 90.0f;
    total++; // Jumlah data aktif bertambah menjadi 1
}

// MENU 1: INPUT DATA MAHASISWA BARU
void inputSiswaBaru(DataAkademik gudang[], int& total) {
    if (total >= KAPASITAS) {
        cout << "[Sistem] Penyimpanan memori penuh. Tidak bisa menambah data.\n";
        return;
    }

    cout << "\n=====================================\n";
    cout << "       REGISTRASI MAHASISWA BARU     \n";
    cout << "=====================================\n";
    
    string cekNim;
    bool statusGanda;
    
    do {
        statusGanda = false;
        cout << "Masukkan NIM  : "; 
        cin >> cekNim;
        
        for (int i = 0; i < total; i++) {
            if (gudang[i].nimSiswa == cekNim) {
                cout << "[Peringatan] NIM sudah terdaftar! Masukkan NIM lain.\n";
                statusGanda = true;
                break;
            }
        }
    } while (statusGanda);

    gudang[total].nimSiswa = cekNim;
    cin.ignore();
    cout << "Masukkan Nama : "; 
    getline(cin, gudang[total].namaSiswa);
    
    cout << "Nilai Tugas   : "; cin >> gudang[total].poinTugas;
    cout << "Nilai UTS     : "; cin >> gudang[total].poinUts;
    cout << "Nilai UAS     : "; cin >> gudang[total].poinUas;

    total++;
    cout << "\n[Sukses] Berhasil mendaftarkan mahasiswa baru.\n";
}

// MENU 2: CETAK TABEL REKAPITULASI & NILAI AKHIR
void tampilkanTabelUtama(DataAkademik gudang[], int total) {
    cout << "\n========================================================================\n";
    cout << "                       REKAPITULASI DATA AKADEMIK                       \n";
    cout << "========================================================================\n";
    cout << left << setw(14) << "NIM" 
         << setw(24) << "Nama Lengkap" 
         << right << setw(8) << "Tugas" 
         << setw(7) << "UTS" 
         << setw(7) << "UAS" 
         << setw(13) << "Nilai Akhir" << endl;
    cout << "------------------------------------------------------------------------\n";

    if (total == 0) {
        cout << "                 [Kosong] Belum ada data mahasiswa.                     \n";
        cout << "========================================================================\n";
        return;
    }

    for (int i = 0; i < total; i++) {
        cout << left << setw(14) << gudang[i].nimSiswa 
             << setw(24) << gudang[i].namaSiswa 
             << right << setw(8) << fixed << setprecision(1) << gudang[i].poinTugas 
             << setw(7) << gudang[i].poinUts 
             << setw(7) << gudang[i].poinUas 
             << setw(13) << setprecision(2) << evaluasiNilaiAkhir(gudang[i]) << endl;
    }
    cout << "========================================================================\n";
}

// MENU 3: CARI INFORMASI VIA NIM
void cariInformasiSiswa(DataAkademik gudang[], int total) {
    cout << "\n--- FORM PENCARIAN REKORD ---\n";
    if (total == 0) { cout << "Database kosong.\n"; return; }

    string kataKunci;
    cout << "Ketik NIM yang dicari: "; cin >> kataKunci;

    for (int i = 0; i < total; i++) {
        if (gudang[i].nimSiswa == kataKunci) {
            cout << "\n[Data Berhasil Ditemukan]\n";
            cout << "NIM         : " << gudang[i].nimSiswa << "\nNama        : " << gudang[i].namaSiswa;
            cout << "\nNilai Tugas : " << gudang[i].poinTugas << "\nNilai UTS   : " << gudang[i].poinUts;
            cout << "\nNilai UAS   : " << gudang[i].poinUas << "\nNilai Akhir : " << evaluasiNilaiAkhir(gudang[i]) << endl;
            return;
        }
    }
    cout << "[Informasi] NIM '" << kataKunci << "' tidak ada dalam sistem.\n";
}

// MENU 4: HAPUS REKORD VIA NIM
void hapusInformasiSiswa(DataAkademik gudang[], int& total) {
    cout << "\n--- FORM PENGHAPUSAN REKORD ---\n";
    if (total == 0) { cout << "Database kosong.\n"; return; }

    string targetHapus;
    cout << "Ketik NIM yang akan dihapus: "; cin >> targetHapus;

    for (int i = 0; i < total; i++) {
        if (gudang[i].nimSiswa == targetHapus) {
            // Menggeser sisa data di belakang ke depan untuk menutupi data yang dihapus
            for (int j = i; j < total - 1; j++) {
                gudang[j] = gudang[j + 1];
            }
            total--;
            cout << "[Sukses] Record mahasiswa berhasil dibersihkan dari sistem.\n";
            return;
        }
    }
    cout << "[Gagal] Target NIM tidak ditemukan.\n";
}

// MENU 5: TAMPILKAN RERATA NILAI KELAS
void hitungRerataNilai(DataAkademik gudang[], int total) {
    cout << "\n--- RINGKASAN STATISTIK RERATA ---\n";
    if (total == 0) { cout << "Data kosong. Perhitungan dibatalkan.\n"; return; }

    float totalNilaiAkhir = 0.0f;
    for (int i = 0; i < total; i++) {
        totalNilaiAkhir += evaluasiNilaiAkhir(gudang[i]);
    }

    float hasilRerata = totalNilaiAkhir / total;
    cout << " Jumlah Sampel Mahasiswa: " << total << " Orang\n";
    cout << " Rata-rata Skor Akhir   : " << fixed << setprecision(2) << hasilRerata << endl;
}

// MENU 6: BACKUP DATA KE FILE EKSTERNAL
void simpanKeFileEksternal(DataAkademik gudang[], int total) {
    ofstream fileOut(NAMA_DOKUMEN.c_str());
    if (!fileOut) { cout << "[Eror] Gagal memproses penyimpanan eksternal.\n"; return; }

    for (int i = 0; i < total; i++) {
        fileOut << gudang[i].nimSiswa << "::" << gudang[i].namaSiswa << "::"
                << gudang[i].poinTugas << "::" << gudang[i].poinUts << "::"
                << gudang[i].poinUas << "\n";
    }
    fileOut.close();
    cout << "[Sukses] Sinkronisasi aman dilakukan pada berkas '" << NAMA_DOKUMEN << "'\n";
}

// MENU 7: SINKRONISASI ULANG DARI FILE
void muatDariFileEksternal(DataAkademik gudang[], int& total) {
    ifstream fileIn(NAMA_DOKUMEN.c_str());
    if (!fileIn) { cout << "[Info] Dokumen database eksternal belum tersedia.\n"; return; }

    total = 0; // Mengosongkan data aktif di memori
    string baris;

    while (getline(fileIn, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string t, u, a;

        getline(ss, gudang[total].nimSiswa, ':'); ss.ignore(1, ':'); // Bypass delimiter '::'
        getline(ss, gudang[total].namaSiswa, ':'); ss.ignore(1, ':');
        getline(ss, t, ':'); ss.ignore(1, ':');
        getline(ss, u, ':'); ss.ignore(1, ':');
        getline(ss, a);

        stringstream(t) >> gudang[total].poinTugas;
        stringstream(u) >> gudang[total].poinUts;
        stringstream(a) >> gudang[total].poinUas;

        total++;
    }
    fileIn.close();
    cout << "[Sukses] Memperbarui sistem. " << total << " data berhasil diimpor.\n";
}

// 4. KONTROL UTAMA SISTEM (8 MENU SEJAJAR BERBEDA STRUKTUR)
int main() {
    DataAkademik database[KAPASITAS];
    int jumlahSiswa = 0;
    int pilihanMenu = 0;

    // Memuat otomatis entri data Rianti r kulupani ke dalam memori aplikasi
    muatDataBawaan(database, jumlahSiswa);

    do {
        cout << "\n=====================================\n";
        cout << "       SISTEM MANAGEMEN DATA         \n";
        cout << "=====================================\n";
        cout << " 1. Registrasi Berkas Siswa Baru\n";
        cout << " 2. Rilis Output Tabel Utama\n";
        cout << " 3. Cari Informasi via NIM\n";
        cout << " 4. Hapus Rekord via NIM\n";
        cout << " 5. Tampilkan Rerata Nilai Kelas\n";
        cout << " 6. Backup Data ke File Eksternal\n";
        cout << " 7. Sinkronisasi Ulang dari File\n";
        cout << " 8. Matikan Layanan Konsol\n";
        cout << "-------------------------------------\n";
        cout << "Pilih Opsi (1-8): ";

        if (!(cin >> pilihanMenu)) {
            cout << "[Format Salah] Gunakan input karakter numerik!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            pilihanMenu = 0; // Reset nilai pilihan
            continue;
        }

        // STRUKTUR KENDALI IF-ELSE LINIER TERSTRUKTUR (Sangat Berbeda Total)
        if (pilihanMenu == 1) {
            inputSiswaBaru(database, jumlahSiswa);
        } else if (pilihanMenu == 2) {
            tampilkanTabelUtama(database, jumlahSiswa);
        } else if (pilihanMenu == 3) {
            cariInformasiSiswa(database, jumlahSiswa);
        } else if (pilihanMenu == 4) {
            hapusInformasiSiswa(database, jumlahSiswa);
        } else if (pilihanMenu == 5) {
            hitungRerataNilai(database, jumlahSiswa);
        } else if (pilihanMenu == 6) {
            simpanKeFileEksternal(database, jumlahSiswa);
        } else if (pilihanMenu == 7) {
            muatDariFileEksternal(database, jumlahSiswa);
        } else if (pilihanMenu == 8) {
            cout << "\n[Selesai] Layanan aplikasi ditutup secara permanen. Terima kasih!\n";
        } else {
            cout << "[Sistem] Menu tidak ditemukan. Ketik angka antara 1 s/d 8.\n";
        }

    } while (pilihanMenu != 8);

    return 0;
}
