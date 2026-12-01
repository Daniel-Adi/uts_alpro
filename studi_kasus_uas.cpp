
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>

using namespace std;

// =====================================================
// CLASS INDUK: PENGGUNA LABORATORIUM
// =====================================================

class PenggunaLaboratorium {
private:
    string kodePenggunaan;
    string namaKelompok;
    double durasi;
    int jenisHari;
    int statusKerusakan;
    double totalBiaya;
    double totalDiskon;
    double totalDenda;

protected:
    // Menghitung biaya dasar dan tambahan akhir pekan
    double hitungSubtotal() const {
        double biayaDasar;

        if (durasi <= 2) {
            biayaDasar = durasi * 50000;
        } else {
            biayaDasar = (2 * 50000) + ((durasi - 2) * 35000);
        }

        if (jenisHari == 2) {
            biayaDasar += biayaDasar * 0.25;
        }

        return biayaDasar;
    }

    double hitungDenda() const {
        if (statusKerusakan == 1) {
            return 100000;
        } else if (statusKerusakan == 2) {
            return 500000;
        }

        return 0;
    }

    void simpanHasil(double diskon, double denda) {
        totalDiskon = diskon;
        totalDenda = denda;
        totalBiaya = hitungSubtotal() - diskon + denda;
    }

public:
    PenggunaLaboratorium() {
        kodePenggunaan = "";
        namaKelompok = "";
        durasi = 0;
        jenisHari = 1;
        statusKerusakan = 0;
        totalBiaya = 0;
        totalDiskon = 0;
        totalDenda = 0;
    }

    virtual ~PenggunaLaboratorium() {}

    // Mengatur data penggunaan
    void setData(string kode, string nama, double lama,
                 int hari, int kerusakan) {
        kodePenggunaan = kode;
        namaKelompok = nama;
        durasi = lama;
        jenisHari = hari;
        statusKerusakan = kerusakan;
    }

    // Getter
    string getKodePenggunaan() const {
        return kodePenggunaan;
    }

    string getNamaKelompok() const {
        return namaKelompok;
    }

    double getDurasi() const {
        return durasi;
    }

    int getJenisHari() const {
        return jenisHari;
    }

    int getStatusKerusakan() const {
        return statusKerusakan;
    }

    double getTotalBiaya() const {
        return totalBiaya;
    }

    double getTotalDiskon() const {
        return totalDiskon;
    }

    double getTotalDenda() const {
        return totalDenda;
    }

    // Method abstrak untuk perhitungan class turunan
    virtual void hitungBiaya() = 0;

    virtual string getJenisPengguna() const = 0;

    // Menampilkan data penggunaan
    virtual void tampilkanData() const {
        cout << fixed << setprecision(2);
        cout << "\nKode Penggunaan : " << kodePenggunaan << endl;
        cout << "Nama Kelompok   : " << namaKelompok << endl;
        cout << "Jenis Pengguna  : " << getJenisPengguna() << endl;
        cout << "Durasi          : " << durasi << " jam" << endl;
        cout << "Jenis Hari      : "
             << (jenisHari == 1 ? "Hari Kerja" : "Akhir Pekan") << endl;

        if (statusKerusakan == 0) {
            cout << "Kerusakan       : Tidak Ada" << endl;
        } else if (statusKerusakan == 1) {
            cout << "Kerusakan       : Ringan" << endl;
        } else {
            cout << "Kerusakan       : Berat" << endl;
        }

        cout << fixed << setprecision(0);
        cout << "Diskon          : Rp" << totalDiskon << endl;
        cout << "Denda           : Rp" << totalDenda << endl;
        cout << "Total Biaya     : Rp" << totalBiaya << endl;
    }
};

// =====================================================
// CLASS TURUNAN: PENGGUNA INTERNAL
// =====================================================

class PenggunaInternal : public PenggunaLaboratorium {
public:
    PenggunaInternal() : PenggunaLaboratorium() {}

    void hitungBiaya() override {
        double subtotal = hitungSubtotal();
        double diskon = subtotal * 0.15;
        double denda = hitungDenda();

        simpanHasil(diskon, denda);
    }

    string getJenisPengguna() const override {
        return "Internal";
    }
};

// =====================================================
// CLASS TURUNAN: PENGGUNA EKSTERNAL
// =====================================================

class PenggunaEksternal : public PenggunaLaboratorium {
public:
    PenggunaEksternal() : PenggunaLaboratorium() {}

    void hitungBiaya() override {
        double diskon = 0;
        double denda = hitungDenda();

        simpanHasil(diskon, denda);
    }

    string getJenisPengguna() const override {
        return "Eksternal";
    }
};

// =====================================================
// FUNGSI VALIDASI INPUT
// =====================================================

int bacaInteger(string pesan) {
    string input;
    int nilai;
    char sisa;

    while (true) {
        cout << pesan;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> nilai && !(ss >> sisa)) {
            return nilai;
        }

        cout << "Input harus berupa bilangan bulat!\n";
    }
}

double bacaDouble(string pesan) {
    string input;
    double nilai;
    char sisa;

    while (true) {
        cout << pesan;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> nilai && !(ss >> sisa) && isfinite(nilai)) {
            return nilai;
        }

        cout << "Input harus berupa angka yang valid!\n";
    }
}

string bacaTeks(string pesan) {
    string teks;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        if (!teks.empty()) {
            return teks;
        }

        cout << "Input tidak boleh kosong!\n";
    }
}

// =====================================================
// CLASS PENGELOLA: LABORATORIUM MANAGER
// =====================================================

class LaboratoriumManager {
private:
    static const int KAPASITAS = 50;

    // Array untuk menyimpan objek pengguna laboratorium
    PenggunaLaboratorium* data[KAPASITAS];

    int jumlahData;

    int cariIndex(string kode) const {
        for (int i = 0; i < jumlahData; i++) {
            if (data[i]->getKodePenggunaan() == kode) {
                return i;
            }
        }

        return -1;
    }

public:
    LaboratoriumManager() {
        jumlahData = 0;

        for (int i = 0; i < KAPASITAS; i++) {
            data[i] = nullptr;
        }
    }

    // Membersihkan memori objek
    ~LaboratoriumManager() {
        for (int i = 0; i < jumlahData; i++) {
            delete data[i];
        }
    }

    // 1. Menambahkan data
    void tambahData() {
        if (jumlahData >= KAPASITAS) {
            cout << "\nKapasitas data sudah penuh!\n";
            return;
        }

        cout << "\n===== TAMBAH DATA PENGGUNA =====\n";

        string kode = bacaTeks("Kode Penggunaan : ");

        if (cariIndex(kode) != -1) {
            cout << "Kode sudah digunakan!\n";
            return;
        }

        string nama = bacaTeks("Nama Kelompok   : ");

        cout << "\nJenis Pengguna:\n";
        cout << "1. Internal\n";
        cout << "2. Eksternal\n";

        int jenis;

        do {
            jenis = bacaInteger("Pilih jenis pengguna: ");

            if (jenis < 1 || jenis > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (jenis < 1 || jenis > 2);

        double durasi;

        do {
            durasi = bacaDouble("Durasi penggunaan (jam): ");

            if (durasi <= 0 || durasi > 24) {
                cout << "Durasi harus lebih dari 0 dan maksimal 24 jam!\n";
            }
        } while (durasi <= 0 || durasi > 24);

        cout << "\nJenis Hari:\n";
        cout << "1. Hari Kerja\n";
        cout << "2. Akhir Pekan\n";

        int hari;

        do {
            hari = bacaInteger("Pilih jenis hari: ");

            if (hari < 1 || hari > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (hari < 1 || hari > 2);

        cout << "\nStatus Kerusakan:\n";
        cout << "0. Tidak Ada\n";
        cout << "1. Ringan\n";
        cout << "2. Berat\n";

        int kerusakan;

        do {
            kerusakan = bacaInteger("Pilih status kerusakan: ");

            if (kerusakan < 0 || kerusakan > 2) {
                cout << "Pilihan hanya 0, 1, atau 2!\n";
            }
        } while (kerusakan < 0 || kerusakan > 2);

        // Membuat objek sesuai jenis pengguna
        if (jenis == 1) {
            data[jumlahData] = new PenggunaInternal();
        } else {
            data[jumlahData] = new PenggunaEksternal();
        }

        data[jumlahData]->setData(
            kode, nama, durasi, hari, kerusakan
        );

        data[jumlahData]->hitungBiaya();

        jumlahData++;

        cout << "\nData berhasil ditambahkan!\n";
    }

    // 2. Menampilkan semua data
    void tampilkanSemua() const {
        cout << "\n===== DAFTAR PENGGUNA LABORATORIUM =====\n";

        if (jumlahData == 0) {
            cout << "Belum ada data pengguna.\n";
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            cout << "\nData ke-" << i + 1 << endl;
            cout << "-----------------------------";
            data[i]->tampilkanData();
        }
    }

    // 3. Mencari data
    void cariData() const {
        cout << "\n===== PENCARIAN DATA =====\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk dicari.\n";
            return;
        }

        string kode = bacaTeks("Masukkan kode penggunaan: ");

        int index = cariIndex(kode);

        if (index == -1) {
            cout << "Data tidak ditemukan!\n";
        } else {
            cout << "\nData ditemukan:\n";
            data[index]->tampilkanData();
        }
    }

    // 4. Mengedit data
    void editData() {
        cout << "\n===== EDIT DATA PENGGUNA =====\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk diedit.\n";
            return;
        }

        string kode = bacaTeks("Masukkan kode penggunaan: ");

        int index = cariIndex(kode);

        if (index == -1) {
            cout << "Data tidak ditemukan!\n";
            return;
        }

        cout << "\nData yang akan diedit:\n";
        data[index]->tampilkanData();

        string nama = bacaTeks("\nNama Kelompok Baru: ");

        double durasi;

        do {
            durasi = bacaDouble("Durasi Baru (jam): ");

            if (durasi <= 0 || durasi > 24) {
                cout << "Durasi harus lebih dari 0 dan maksimal 24 jam!\n";
            }
        } while (durasi <= 0 || durasi > 24);

        int hari;

        do {
            hari = bacaInteger("Jenis Hari (1=Kerja, 2=Akhir Pekan): ");

            if (hari < 1 || hari > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (hari < 1 || hari > 2);

        int kerusakan;

        do {
            kerusakan = bacaInteger("Kerusakan (0=Tidak, 1=Ringan, 2=Berat): ");

            if (kerusakan < 0 || kerusakan > 2) {
                cout << "Pilihan hanya 0, 1, atau 2!\n";
            }
        } while (kerusakan < 0 || kerusakan > 2);

        data[index]->setData(
            kode, nama, durasi, hari, kerusakan
        );

        data[index]->hitungBiaya();

        cout << "\nData berhasil diperbarui dan dihitung ulang!\n";
    }

    // 5. Menghitung ulang semua biaya
    void prosesPerhitungan() {
        cout << "\n===== PROSES PERHITUNGAN =====\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk dihitung.\n";
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            data[i]->hitungBiaya();
        }

        cout << "Seluruh biaya berhasil dihitung ulang!\n";
    }

    // 6. Rekapitulasi
    void tampilkanRekap() const {
        cout << "\n===== REKAPITULASI LABORATORIUM =====\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk direkap.\n";
            return;
        }

        int internal = 0;
        int eksternal = 0;
        int akhirPekan = 0;
        int kerusakanRingan = 0;
        int kerusakanBerat = 0;

        double totalJam = 0;
        double totalDiskon = 0;
        double totalDenda = 0;
        double totalPendapatan = 0;

        double biayaTertinggi = -1;
        string kelompokTertinggi = "";

        for (int i = 0; i < jumlahData; i++) {
            totalJam += data[i]->getDurasi();
            totalDiskon += data[i]->getTotalDiskon();
            totalDenda += data[i]->getTotalDenda();
            totalPendapatan += data[i]->getTotalBiaya();

            if (data[i]->getJenisPengguna() == "Internal") {
                internal++;
            } else {
                eksternal++;
            }

            if (data[i]->getJenisHari() == 2) {
                akhirPekan++;
            }

            if (data[i]->getStatusKerusakan() == 1) {
                kerusakanRingan++;
            } else if (data[i]->getStatusKerusakan() == 2) {
                kerusakanBerat++;
            }

            if (data[i]->getTotalBiaya() > biayaTertinggi) {
                biayaTertinggi = data[i]->getTotalBiaya();
                kelompokTertinggi = data[i]->getNamaKelompok();
            }
        }

        cout << "Jumlah seluruh data       : " << jumlahData << endl;
        cout << "Pengguna internal          : " << internal << endl;
        cout << "Pengguna eksternal         : " << eksternal << endl;
        cout << "Penggunaan akhir pekan     : " << akhirPekan << endl;
        cout << "Kerusakan ringan           : " << kerusakanRingan << endl;
        cout << "Kerusakan berat            : " << kerusakanBerat << endl;

        cout << fixed << setprecision(2);
        cout << "Total jam penggunaan       : " << totalJam << " jam\n";

        cout << fixed << setprecision(0);
        cout << "Total diskon               : Rp" << totalDiskon << endl;
        cout << "Total denda                : Rp" << totalDenda << endl;
        cout << "Total pendapatan           : Rp" << totalPendapatan << endl;
        cout << "Biaya penggunaan tertinggi : Rp" << biayaTertinggi << endl;
        cout << "Kelompok dengan biaya tertinggi: "
             << kelompokTertinggi << endl;
    }

    // 7. Informasi aplikasi
    void informasiAplikasi() const {
        cout << "\n===== INFORMASI APLIKASI =====\n";
        cout << "Nama Aplikasi : Sistem Biaya Penggunaan Laboratorium\n";
        cout << "Versi         : 2.0 - UAS\n";
        cout << "Bahasa        : C++\n";
        cout << "Kapasitas     : 50 data pengguna\n";
        cout << "Pengembang    : Kelompok Studi Kasus 08\n";
    }
};

// =====================================================
// PROGRAM UTAMA
// =====================================================

int main() {
    LaboratoriumManager laboratorium;

    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << " SISTEM BIAYA PENGGUNAAN LABORATORIUM\n";
        cout << "========================================\n";
        cout << "1. Tambah Data Penggunaan\n";
        cout << "2. Tampilkan Semua Data\n";
        cout << "3. Cari Data Penggunaan\n";
        cout << "4. Edit Data Penggunaan\n";
        cout << "5. Proses / Hitung Ulang Biaya\n";
        cout << "6. Rekapitulasi Laboratorium\n";
        cout << "7. Informasi Aplikasi\n";
        cout << "8. Keluar\n";
        cout << "========================================\n";

        pilihan = bacaInteger("Pilih menu: ");

        switch (pilihan) {
            case 1:
                laboratorium.tambahData();
                break;

            case 2:
                laboratorium.tampilkanSemua();
                break;

            case 3:
                laboratorium.cariData();
                break;

            case 4:
                laboratorium.editData();
                break;

            case 5:
                laboratorium.prosesPerhitungan();
                break;

            case 6:
                laboratorium.tampilkanRekap();
                break;

            case 7:
                laboratorium.informasiAplikasi();
                break;

            case 8:
                cout << "\nTerima kasih telah menggunakan aplikasi!\n";
                break;

            default:
                cout << "\nPilihan menu tidak valid!\n";
        }

    } while (pilihan != 8);

    return 0;
}