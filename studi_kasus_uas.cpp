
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
    int statusPembayaran;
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
            biayaDasar = (2 * 50000) +
                         ((durasi - 2) * 35000);
        }

        if (jenisHari == 2) {
            biayaDasar += biayaDasar * 0.25;
        }

        return biayaDasar;
    }

    // Menghitung denda kerusakan
    double hitungDenda() const {
        if (statusKerusakan == 1) {
            return 100000;
        } else if (statusKerusakan == 2) {
            return 500000;
        }

        return 0;
    }

    // Menyimpan hasil perhitungan
    void simpanHasil(double diskon, double denda) {
        totalDiskon = diskon;
        totalDenda = denda;
        totalBiaya = hitungSubtotal() - diskon + denda;
    }

public:
    // Constructor
    PenggunaLaboratorium() {
        kodePenggunaan = "";
        namaKelompok = "";
        durasi = 0;
        jenisHari = 1;
        statusKerusakan = 0;
        statusPembayaran = 2;
        totalBiaya = 0;
        totalDiskon = 0;
        totalDenda = 0;
    }

    virtual ~PenggunaLaboratorium() {}

    // Mengatur data penggunaan
    void setData(string kode, string nama, double lama,
                 int hari, int kerusakan, int pembayaran) {
        kodePenggunaan = kode;
        namaKelompok = nama;
        durasi = lama;
        jenisHari = hari;
        statusKerusakan = kerusakan;
        statusPembayaran = pembayaran;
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

    int getStatusPembayaran() const {
        return statusPembayaran;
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

    // Mengambil komponen perhitungan untuk ditampilkan
    double getBiayaDasar() const {
        if (durasi <= 2) {
            return durasi * 50000;
        }
        return (2 * 50000) + ((durasi - 2) * 35000);
    }

    double getTambahanAkhirPekan() const {
        return (jenisHari == 2) ? getBiayaDasar() * 0.25 : 0;
    }

    double getSubtotal() const {
        return getBiayaDasar() + getTambahanAkhirPekan();
    }

    // Method abstrak
    virtual void hitungBiaya() = 0;

    virtual string getJenisPengguna() const = 0;

    // Menampilkan data penggunaan
    virtual void tampilkanData() const {
        cout << fixed << setprecision(2);

        cout << "\nKode Penggunaan : "
             << kodePenggunaan << endl;

        cout << "Nama Kelompok   : "
             << namaKelompok << endl;

        cout << "Jenis Pengguna  : "
             << getJenisPengguna() << endl;

        cout << "Durasi          : "
             << durasi << " jam" << endl;

        cout << "Jenis Hari      : "
             << (jenisHari == 1 ?
                 "Hari Kerja" : "Akhir Pekan") << endl;

        if (statusKerusakan == 0) {
            cout << "Kerusakan       : Tidak Ada" << endl;
        } else if (statusKerusakan == 1) {
            cout << "Kerusakan       : Ringan" << endl;
        } else {
            cout << "Kerusakan       : Berat" << endl;
        }

        cout << "Pembayaran      : "
             << (statusPembayaran == 1 ?
                 "Lunas" : "Belum Lunas") << endl;

        tampilkanRincianBiaya();
    }

    // Menampilkan langkah perhitungan biaya secara terperinci
    void tampilkanRincianBiaya() const {
        cout << fixed << setprecision(0);
        cout << "\nRINCIAN PERHITUNGAN BIAYA\n";
        cout << "Biaya dasar tarif bertingkat : Rp"
             << getBiayaDasar() << endl;
        cout << "Tambahan akhir pekan (25%)  : Rp"
             << getTambahanAkhirPekan() << endl;
        cout << "Subtotal sebelum diskon    : Rp"
             << getSubtotal() << endl;
        cout << "Diskon pengguna internal   : Rp"
             << totalDiskon << endl;
        cout << "Denda kerusakan             : Rp"
             << totalDenda << endl;
        cout << "------------------------------------------\n";
        cout << "TOTAL BIAYA                 : Rp"
             << totalBiaya << endl;
    }
};

// =====================================================
// CLASS TURUNAN: PENGGUNA INTERNAL
// =====================================================

class PenggunaInternal : public PenggunaLaboratorium {
public:
    // Constructor
    PenggunaInternal() : PenggunaLaboratorium() {}

    // Perhitungan biaya pengguna internal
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
    // Constructor
    PenggunaEksternal() : PenggunaLaboratorium() {}

    // Perhitungan biaya pengguna eksternal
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

        if (ss >> nilai && !(ss >> sisa) &&
            isfinite(nilai)) {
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

    // Array pointer untuk menyimpan objek pengguna
    PenggunaLaboratorium* data[KAPASITAS];

    int jumlahData;

    // Mencari indeks berdasarkan kode penggunaan
    int cariIndex(string kode) const {
        for (int i = 0; i < jumlahData; i++) {
            if (data[i]->getKodePenggunaan() == kode) {
                return i;
            }
        }

        return -1;
    }

public:
    // Constructor
    LaboratoriumManager() {
        jumlahData = 0;

        for (int i = 0; i < KAPASITAS; i++) {
            data[i] = nullptr;
        }
    }

    // Destructor
    ~LaboratoriumManager() {
        for (int i = 0; i < jumlahData; i++) {
            delete data[i];
        }
    }

    // 1. Menambahkan data penggunaan
    void tambahData() {
        if (jumlahData >= KAPASITAS) {
            cout << "\nKapasitas data sudah penuh!\n";
            return;
        }

        cout << "\n===== TAMBAH DATA PENGGUNA =====\n";
        cout << "Isi identitas, jenis pengguna, durasi, hari,\n";
        cout << "kerusakan, dan status pembayaran.\n";
        cout << "Tarif: 2 jam pertama Rp50.000/jam;\n";
        cout << "jam berikutnya Rp35.000/jam. Akhir pekan +25%.\n";
        cout << "Pengguna internal mendapat diskon 15%;\n";
        cout << "denda kerusakan ringan Rp100.000, berat Rp500.000.\n\n";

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
            durasi = bacaDouble(
                "Durasi penggunaan (jam): "
            );

            if (durasi <= 0 || durasi > 24) {
                cout << "Durasi harus lebih dari 0 "
                     << "dan maksimal 24 jam!\n";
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
            kerusakan = bacaInteger(
                "Pilih status kerusakan: "
            );

            if (kerusakan < 0 || kerusakan > 2) {
                cout << "Pilihan hanya 0, 1, atau 2!\n";
            }
        } while (kerusakan < 0 || kerusakan > 2);

        cout << "\nStatus Pembayaran:\n";
        cout << "1. Lunas\n";
        cout << "2. Belum Lunas\n";

        int pembayaran;

        do {
            pembayaran = bacaInteger(
                "Pilih status pembayaran: "
            );

            if (pembayaran < 1 || pembayaran > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (pembayaran < 1 || pembayaran > 2);

        // Membuat objek sesuai jenis pengguna
        if (jenis == 1) {
            data[jumlahData] = new PenggunaInternal();
        } else {
            data[jumlahData] = new PenggunaEksternal();
        }

        data[jumlahData]->setData(
            kode, nama, durasi, hari,
            kerusakan, pembayaran
        );

        data[jumlahData]->hitungBiaya();

        jumlahData++;

        cout << "\nData berhasil ditambahkan!\n";
        cout << "Berikut data dan hasil perhitungan biaya: ";
        data[jumlahData - 1]->tampilkanData();
    }

    // 2. Menampilkan seluruh data penggunaan
    void tampilkanSemua() const {
        cout << "\n===== DAFTAR SELURUH PENGGUNA LABORATORIUM =====\n";
        cout << "Menampilkan identitas, status, dan rincian biaya setiap data.\n";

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

    // 3. Mencari data berdasarkan kode penggunaan
    void cariData() const {
        cout << "\n===== PENCARIAN DATA PENGGUNAAN =====\n";
        cout << "Masukkan kode penggunaan yang ingin dicari.\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk dicari.\n";
            return;
        }

        string kode = bacaTeks(
            "Masukkan kode penggunaan: "
        );

        int index = cariIndex(kode);

        if (index == -1) {
            cout << "Data tidak ditemukan!\n";
        } else {
            cout << "\nData ditemukan! Berikut detail penggunaan dan perhitungannya:\n";
            data[index]->tampilkanData();
        }
    }

    // 4. Mengubah data penggunaan
    void editData() {
        cout << "\n===== EDIT DATA PENGGUNAAN =====\n";
        cout << "Fitur ini digunakan untuk mengubah nama kelompok, durasi,\n";
        cout << "jenis hari, status kerusakan, dan status pembayaran.\n";
        cout << "Biaya akan dihitung ulang setelah perubahan disimpan.\n\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk diedit.\n";
            return;
        }

        string kode = bacaTeks(
            "Masukkan kode penggunaan: "
        );

        int index = cariIndex(kode);

        if (index == -1) {
            cout << "Data tidak ditemukan!\n";
            return;
        }

        cout << "\nData yang akan diedit:\n";
        data[index]->tampilkanData();

        string nama = bacaTeks(
            "\nNama Kelompok Baru: "
        );

        double durasi;

        do {
            durasi = bacaDouble("Masukkan durasi baru (jam): ");

            if (durasi <= 0 || durasi > 24) {
                cout << "Durasi harus lebih dari 0 "
                     << "dan maksimal 24 jam!\n";
            }
        } while (durasi <= 0 || durasi > 24);

        int hari;

        do {
            hari = bacaInteger(
                "Jenis Hari (1=Kerja, 2=Akhir Pekan): "
            );

            if (hari < 1 || hari > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (hari < 1 || hari > 2);

        int kerusakan;

        do {
            kerusakan = bacaInteger(
                "Pilih kerusakan baru (0=Tidak, 1=Ringan, 2=Berat): "
            );

            if (kerusakan < 0 || kerusakan > 2) {
                cout << "Pilihan hanya 0, 1, atau 2!\n";
            }
        } while (kerusakan < 0 || kerusakan > 2);

        cout << "\nStatus Pembayaran:\n";
        cout << "1. Lunas\n";
        cout << "2. Belum Lunas\n";

        int pembayaran;

        do {
            pembayaran = bacaInteger(
                "Pilih status pembayaran: "
            );

            if (pembayaran < 1 || pembayaran > 2) {
                cout << "Pilihan hanya 1 atau 2!\n";
            }
        } while (pembayaran < 1 || pembayaran > 2);

        data[index]->setData(
            kode, nama, durasi, hari,
            kerusakan, pembayaran
        );

        // Menghitung ulang biaya setelah data diubah
        data[index]->hitungBiaya();

        cout << "\nData berhasil diperbarui dan biaya dihitung ulang!\n";
        cout << "Hasil terbaru setelah pengeditan:\n";
        data[index]->tampilkanData();
    }

    // 5. Menghitung ulang seluruh biaya
    void prosesPerhitungan() {
        cout << "\n===== PROSES / HITUNG ULANG BIAYA =====\n";
        cout << "Sistem akan menghitung ulang biaya setiap pengguna\n";
        cout << "berdasarkan durasi, jenis hari, jenis pengguna, dan kerusakan.\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk dihitung. Tambahkan data terlebih dahulu.\n";
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            cout << "\n==========================================\n";
            cout << "PERHITUNGAN DATA KE-" << i + 1 << endl;
            cout << "Kode penggunaan : "
                 << data[i]->getKodePenggunaan() << endl;
            cout << "Nama kelompok   : "
                 << data[i]->getNamaKelompok() << endl;
            cout << "Total biaya sebelumnya : Rp"
                 << fixed << setprecision(0)
                 << data[i]->getTotalBiaya() << endl;

            data[i]->hitungBiaya();

            cout << "Rincian hasil perhitungan ulang:\n";
            data[i]->tampilkanRincianBiaya();
        }

        cout << "\nSemua " << jumlahData
             << " data berhasil dihitung ulang.\n";
    }

    // 6. Rekapitulasi penggunaan laboratorium
    void tampilkanRekap() const {
        cout << "\n===== REKAPITULASI LABORATORIUM =====\n";
        cout << "Ringkasan jumlah penggunaan, jam, denda, tagihan,\n";
        cout << "status pembayaran, dan kelompok dengan biaya tertinggi.\n\n";

        if (jumlahData == 0) {
            cout << "Belum ada data untuk direkap.\n";
            return;
        }

        int internal = 0;
        int eksternal = 0;
        int akhirPekan = 0;
        int kerusakanRingan = 0;
        int kerusakanBerat = 0;
        int pembayaranLunas = 0;
        int pembayaranBelumLunas = 0;

        double totalJam = 0;
        double totalDiskon = 0;
        double totalDenda = 0;
        double totalPendapatan = 0;
        double totalSudahDibayar = 0;
        double totalBelumDibayar = 0;

        double biayaTertinggi = -1;
        string kelompokTertinggi = "";

        for (int i = 0; i < jumlahData; i++) {
            totalJam += data[i]->getDurasi();
            totalDiskon += data[i]->getTotalDiskon();
            totalDenda += data[i]->getTotalDenda();
            totalPendapatan += data[i]->getTotalBiaya();

            if (data[i]->getStatusPembayaran() == 1) {
                totalSudahDibayar += data[i]->getTotalBiaya();
            } else {
                totalBelumDibayar += data[i]->getTotalBiaya();
            }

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

            if (data[i]->getStatusPembayaran() == 1) {
                pembayaranLunas++;
            } else {
                pembayaranBelumLunas++;
            }

            // Menentukan biaya penggunaan tertinggi
            if (data[i]->getTotalBiaya() > biayaTertinggi) {
                biayaTertinggi = data[i]->getTotalBiaya();

                kelompokTertinggi =
                    data[i]->getNamaKelompok();
            }
        }

        cout << "Jumlah seluruh data       : "
             << jumlahData << endl;

        cout << "Pengguna internal          : "
             << internal << endl;

        cout << "Pengguna eksternal         : "
             << eksternal << endl;

        cout << "Penggunaan akhir pekan     : "
             << akhirPekan << endl;

        cout << "Kerusakan ringan           : "
             << kerusakanRingan << endl;

        cout << "Kerusakan berat            : "
             << kerusakanBerat << endl;

        cout << "Pembayaran lunas           : "
             << pembayaranLunas << endl;

        cout << "Pembayaran belum lunas     : "
             << pembayaranBelumLunas << endl;

        cout << fixed << setprecision(2);

        cout << "Total jam penggunaan       : "
             << totalJam << " jam\n";

        cout << fixed << setprecision(0);

        cout << "Total diskon               : Rp"
             << totalDiskon << endl;

        cout << "Total denda                : Rp"
             << totalDenda << endl;

        cout << "Total tagihan seluruh data : Rp"
             << totalPendapatan << endl;
        cout << "Total pembayaran lunas     : Rp"
             << totalSudahDibayar << endl;
        cout << "Total belum dibayar        : Rp"
             << totalBelumDibayar << endl;

        cout << "\n===== PENGGUNA DENGAN BIAYA TERTINGGI =====\n";
        cout << "Biaya penggunaan tertinggi : Rp"
             << biayaTertinggi << endl;

        cout << "Kelompok dengan biaya tertinggi: "
             << kelompokTertinggi << endl;
    }

    // 7. Informasi aplikasi
    void informasiAplikasi() const {
        cout << "\n===== INFORMASI APLIKASI =====\n";

        cout << "Nama Aplikasi : "
             << "Sistem Biaya Penggunaan Laboratorium\n";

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
        cout << "PANDUAN: Pilih menu sesuai kebutuhan.\n";
        cout << "Menu 1 menambah data; menu 3 mencari kode;\n";
        cout << "menu 4 mengubah data; menu 5 menghitung ulang;\n";
        cout << "menu 6 menampilkan rekapitulasi.\n\n";

        cout << "1. Tambah Data Penggunaan (input dan hitung biaya)\n";
        cout << "2. Tampilkan Semua Data (detail dan rincian biaya)\n";
        cout << "3. Cari Kode Penggunaan (searching)\n";
        cout << "4. Edit Durasi dan Kerusakan (serta data terkait)\n";
        cout << "5. Hitung Ulang Biaya (tampilkan proses perhitungan)\n";
        cout << "6. Rekapitulasi (total jam, denda, tagihan, biaya tertinggi)\n";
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
                cout << "\nTerima kasih telah "
                     << "menggunakan aplikasi!\n";
                break;

            default:
                cout << "\nPilihan menu tidak valid!\n";
        }

    } while (pilihan != 8);

    return 0;
}
