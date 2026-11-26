#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAKS_MK = 20;

struct Komponen {
    string nama;
    int bobot;
    int banyakNilai;
    float nilai[100];
    float rataRata;
};

struct MataKuliah {
    string nama;
    float target;
    int n;
    Komponen data[50];
    int indeksCari;
    float nilaiSementara;
    float nilaiDicari;
};

// ==================== VALIDASI INPUT ====================
// Kalau salah input, diulang terus sampai benar (tidak keluar program)

void bersihkanInput() {
    cin.clear();            // hapus status error
    cin.ignore(1000, '\n'); // buang sisa ketikan yang salah
}

// Membaca bilangan bulat antara minimal dan maksimal
int bacaInt(int minimal, int maksimal) {
    int x;
    bool valid;

    do {
        cin >> x;

        if (!cin || x < minimal || x > maksimal) {
            cout << "Input tidak valid! Masukkan angka "
                 << minimal << "-" << maksimal << ": ";
            bersihkanInput();
            valid = false;
        } else {
            bersihkanInput();
            valid = true;
        }

    } while (!valid);   // ulang selama belum valid

    return x;
}

// Sama seperti bacaInt, tapi untuk bilangan desimal
float bacaFloat(float minimal, float maksimal) {
    float x;
    bool valid;

    do {
        cin >> x;

        if (!cin || x < minimal || x > maksimal) {
            cout << "Input tidak valid! Masukkan angka "
                 << minimal << "-" << maksimal << ": ";
            bersihkanInput();
            valid = false;
        } else {
            bersihkanInput();
            valid = true;
        }

    } while (!valid);

    return x;
}

// ==================== PERHITUNGAN ====================

int hitungTotalBobot(Komponen data[], int n) {
    if (n == 0) return 0;                               // base case
    return data[n - 1].bobot + hitungTotalBobot(data, n - 1);
}

float hitungRataRata(float nilai[], int banyakNilai) {
    float total = 0;
    for (int i = 0; i < banyakNilai; i++) {
        total += nilai[i];
    }
    return total / banyakNilai;
}

float hitungNilaiSementara(Komponen data[], int n, int indeksCari) {
    float total = 0;
    for (int i = 0; i < n; i++) {
        if (i != indeksCari) {
            total += data[i].rataRata * data[i].bobot / 100.0;
        }
    }
    return total;
}

// 0 = sudah tercapai, 1 = masih bisa dikejar, 2 = tidak bisa tercapai
int statusMK(MataKuliah &mk) {
    if (mk.nilaiDicari <= 0) return 0;
    if (mk.nilaiDicari > 100) return 2;
    return 1;
}

int cariMataKuliah(MataKuliah daftar[], int jumlah, string namaCari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == namaCari) return i;
    }
    return -1;
}

// ==================== INPUT MATA KULIAH ====================

void inputMataKuliah(MataKuliah &mk) {
    int totalBobot = 0;

    cout << "Masukkan target nilai akhir (0-100): ";
    mk.target = bacaFloat(0, 100);

    cout << "Masukkan banyak komponen penilaian (1-50): ";
    mk.n = bacaInt(1, 50);

    // Ulang dari awal jika total bobot != 100
    do {
        for (int i = 0; i < mk.n; i++) {
            cout << "\nKomponen ke-" << i + 1 << endl;

            cout << "Nama komponen (tanpa spasi): ";
            cin >> mk.data[i].nama;

            cout << "Bobot komponen (%): ";
            mk.data[i].bobot = bacaInt(0, 100);
        }

        totalBobot = hitungTotalBobot(mk.data, mk.n);

        if (totalBobot != 100)
            cout << "\nTotal bobot harus 100%!\nSilakan input ulang.\n";

    } while (totalBobot != 100);

    cout << "\n====================================\n";
    cout << "PILIH KOMPONEN YANG INGIN DICARI\n";
    cout << "====================================\n";

    for (int i = 0; i < mk.n; i++) {
        cout << i + 1 << ". " << mk.data[i].nama << endl;
    }

    // Ulang jika bobot komponen yang dipilih = 0
    do {
        cout << "\nMasukkan pilihan: ";
        int pilihan = bacaInt(1, mk.n);
        mk.indeksCari = pilihan - 1;

        if (mk.data[mk.indeksCari].bobot <= 0)
            cout << "Bobot komponen yang dipilih harus lebih dari 0!\n";

    } while (mk.data[mk.indeksCari].bobot <= 0);

    cout << "\n====================================\n";
    cout << "       INPUT NILAI KOMPONEN\n";
    cout << "====================================\n";

    for (int i = 0; i < mk.n; i++) {

        if (i == mk.indeksCari) {
            mk.data[i].banyakNilai = 0;
            mk.data[i].rataRata = 0;

            cout << "\n" << mk.data[i].nama
                 << " dilewati karena merupakan komponen yang dicari.\n";
        }
        else {
            cout << "\nBanyak nilai " << mk.data[i].nama << " (1-100): ";
            mk.data[i].banyakNilai = bacaInt(1, 100);

            for (int j = 0; j < mk.data[i].banyakNilai; j++) {
                cout << "Nilai ke-" << j + 1 << " (0-100): ";
                mk.data[i].nilai[j] = bacaFloat(0, 100);
            }

            mk.data[i].rataRata = hitungRataRata(
                mk.data[i].nilai,
                mk.data[i].banyakNilai
            );
        }
    }

    mk.nilaiSementara = hitungNilaiSementara(mk.data, mk.n, mk.indeksCari);

    mk.nilaiDicari = (mk.target - mk.nilaiSementara) * 100.0
                     / mk.data[mk.indeksCari].bobot;

    cout << fixed << setprecision(2);

    cout << "\n====================================\n";
    cout << "          HASIL PERHITUNGAN\n";
    cout << "====================================\n";
    cout << "Target nilai akhir   : " << mk.target << endl;
    cout << "Komponen yang dipilih: " << mk.data[mk.indeksCari].nama << endl;
    cout << "Bobot komponen       : " << mk.data[mk.indeksCari].bobot << "%\n";
    cout << "Nilai sementara      : " << mk.nilaiSementara << endl;
    cout << "====================================\n";
}

// ==================== TAMPILAN ====================

void tampilkanStatus(MataKuliah &mk) {
    int s = statusMK(mk);

    if (s == 0) {
        cout << "Target sudah tercapai.\n";
    }
    else if (s == 1) {
        cout << "Rata-rata " << mk.data[mk.indeksCari].nama
             << " minimal: " << mk.nilaiDicari << endl;
    }
    else {
        cout << "Target tidak bisa tercapai (butuh "
             << mk.data[mk.indeksCari].nama << " rata-rata "
             << mk.nilaiDicari << ").\n";
    }
}

void tampilkanRingkas(MataKuliah &mk) {
    cout << "- " << mk.nama
         << " | Target: " << mk.target
         << " | Sementara: " << mk.nilaiSementara << endl;
    cout << "  ";
    tampilkanStatus(mk);
}

void tampilkanSemua(MataKuliah daftar[], int jumlah) {
    cout << "\n======== DAFTAR MATA KULIAH ========\n";
    for (int i = 0; i < jumlah; i++) {
        tampilkanRingkas(daftar[i]);
    }
}

// ==================== SORTING ====================
// Yang diurutkan hanya matkul yang MASIH BISA DIKEJAR (status 1).
// Yang sudah tercapai / tidak bisa tercapai ditampilkan terpisah.

void tampilkanSorting(MataKuliah daftar[], int jumlah, bool ascending) {
    int idx[MAKS_MK];   // menyimpan nomor urut matkul yang bisa dikejar
    int m = 0;

    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 1) {
            idx[m] = i;
            m++;
        }
    }

    // Selection sort berdasarkan nilaiDicari
    for (int i = 0; i < m - 1; i++) {
        int pilih = i;
        for (int j = i + 1; j < m; j++) {
            if (ascending) {
                if (daftar[idx[j]].nilaiDicari < daftar[idx[pilih]].nilaiDicari)
                    pilih = j;
            } else {
                if (daftar[idx[j]].nilaiDicari > daftar[idx[pilih]].nilaiDicari)
                    pilih = j;
            }
        }
        int temp = idx[i];
        idx[i] = idx[pilih];
        idx[pilih] = temp;
    }

    if (ascending)
        cout << "\n===== BISA DIKEJAR (Ascending) =====\n";
    else
        cout << "\n===== BISA DIKEJAR (Descending) =====\n";

    if (m == 0) cout << "(tidak ada)\n";

    for (int i = 0; i < m; i++) {
        MataKuliah &mk = daftar[idx[i]];
        cout << i + 1 << ". " << mk.nama << " - "
             << mk.data[mk.indeksCari].nama
             << " minimal " << mk.nilaiDicari << endl;
    }

    cout << "\n--- Sudah tercapai ---\n";
    bool ada = false;
    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 0) {
            cout << "- " << daftar[i].nama << endl;
            ada = true;
        }
    }
    if (!ada) cout << "(tidak ada)\n";

    cout << "\n--- Tidak bisa tercapai ---\n";
    ada = false;
    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 2) {
            cout << "- " << daftar[i].nama << " (butuh "
                 << daftar[i].data[daftar[i].indeksCari].nama
                 << " " << daftar[i].nilaiDicari << ")\n";
            ada = true;
        }
    }
    if (!ada) cout << "(tidak ada)\n";
}

void menuSorting(MataKuliah daftar[], int jumlah) {
    int pilih;
    do {
        cout << "\n=========== MENU SORTING ===========\n";
        cout << "(berdasarkan nilai yang harus dikejar)\n";
        cout << "1. Ascending  (kecil ke besar)\n";
        cout << "2. Descending (besar ke kecil)\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        pilih = bacaInt(0, 2);

        switch (pilih) {
            case 1:
                tampilkanSorting(daftar, jumlah, true);
                break;
            case 2:
                tampilkanSorting(daftar, jumlah, false);
                break;
            case 0:
                break;
        }

    } while (pilih != 0);
}

// ==================== SEARCHING ====================

int cariPalingButuhDikejar(MataKuliah daftar[], int jumlah) {
    int hasil = -1;
    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 1) {
            if (hasil == -1 || daftar[i].nilaiDicari > daftar[hasil].nilaiDicari)
                hasil = i;
        }
    }
    return hasil;
}

void menuSearching(MataKuliah daftar[], int jumlah) {
    int pilih;
    do {
        cout << "\n=========== MENU SEARCHING ===========\n";
        cout << "1. Cari berdasarkan nama\n";
        cout << "2. Cari yang paling butuh dikejar\n";
        cout << "3. Cari berdasarkan status\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        pilih = bacaInt(0, 3);

        switch (pilih) {
            case 1: {
                string namaCari;
                cout << "Nama mata kuliah: ";
                cin >> namaCari;

                int i = cariMataKuliah(daftar, jumlah, namaCari);
                if (i == -1) {
                    cout << "Mata kuliah tidak ditemukan.\n";
                } else {
                    cout << endl;
                    tampilkanRingkas(daftar[i]);
                }
                break;
            }
            case 2: {
                int i = cariPalingButuhDikejar(daftar, jumlah);
                if (i == -1) {
                    cout << "Tidak ada target yang masih bisa dikejar.\n";
                } else {
                    cout << "\nPaling butuh dikejar: " << daftar[i].nama << endl;
                    tampilkanStatus(daftar[i]);
                }

                for (int j = 0; j < jumlah; j++) {
                    if (statusMK(daftar[j]) == 2)
                        cout << "Catatan: target " << daftar[j].nama
                             << " tidak bisa tercapai.\n";
                }
                break;
            }
            case 3: {
                cout << "1. Sudah tercapai\n";
                cout << "2. Masih bisa dikejar\n";
                cout << "3. Tidak bisa tercapai\n";
                cout << "Pilih status: ";
                int s = bacaInt(1, 3) - 1;   // jadi 0, 1, atau 2

                bool ada = false;
                for (int i = 0; i < jumlah; i++) {
                    if (statusMK(daftar[i]) == s) {
                        tampilkanRingkas(daftar[i]);
                        ada = true;
                    }
                }
                if (!ada) cout << "Tidak ada mata kuliah dengan status tersebut.\n";
                break;
            }
            case 0:
                break;
        }

    } while (pilih != 0);
}

// ==================== MAIN ====================

int main() {
    static MataKuliah daftar[MAKS_MK];
    int jumlah = 0;
    int menu;

    do {
        cout << "\n=========== MENU UTAMA ===========\n";
        cout << "1. Tambah mata kuliah\n";
        cout << "2. Lihat semua mata kuliah\n";
        cout << "3. Sorting\n";
        cout << "4. Searching\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        menu = bacaInt(0, 4);

        switch (menu) {
            case 1: {
                if (jumlah >= MAKS_MK) {
                    cout << "Daftar penuh (maks " << MAKS_MK << " mata kuliah).\n";
                } else {
                    cout << "\n########## MATA KULIAH KE-" << jumlah + 1 << " ##########\n";

                    string nama;
                    do {
                        cout << "Nama mata kuliah (tanpa spasi): ";
                        cin >> nama;
                        if (cariMataKuliah(daftar, jumlah, nama) != -1)
                            cout << "Nama sudah dipakai!\n";
                    } while (cariMataKuliah(daftar, jumlah, nama) != -1);

                    daftar[jumlah].nama = nama;
                    inputMataKuliah(daftar[jumlah]);
                    jumlah++;
                }
                break;
            }
            case 2:
                if (jumlah == 0)
                    cout << "Belum ada data. Tambah mata kuliah dulu (menu 1).\n";
                else
                    tampilkanSemua(daftar, jumlah);
                break;
            case 3:
                if (jumlah == 0)
                    cout << "Belum ada data. Tambah mata kuliah dulu (menu 1).\n";
                else
                    menuSorting(daftar, jumlah);
                break;
            case 4:
                if (jumlah == 0)
                    cout << "Belum ada data. Tambah mata kuliah dulu (menu 1).\n";
                else
                    menuSearching(daftar, jumlah);
                break;
            case 0:
                cout << "Terima kasih!\n";
                break;
        }

    } while (menu != 0);

    return 0;
}
