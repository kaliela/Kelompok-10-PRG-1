#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
//hi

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
    Komponen data[20];
    int indeksCari;
    float nilaiSementara;
    float nilaiDicari;
};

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

// Input dan perhitungan untuk satu mata kuliah
// Mengembalikan false jika ada input yang tidak valid
bool inputMataKuliah(MataKuliah &mk) {
    // nama pendek agar sama dengan kode awal
    Komponen *data = mk.data;
    float &target = mk.target;
    int &n = mk.n;
    int &indeksCari = mk.indeksCari;
    float &nilaiSementara = mk.nilaiSementara;
    float &nilaiDicari = mk.nilaiDicari;
    int pilihan;
    int totalBobot = 0;

    // INPUT TARGET
    cout << "Masukkan target nilai akhir (0-100): ";
    cin >> target;

    if (!cin || target < 0 || target > 100) {
        cout << "Target harus berada di antara 0-100!";
        return false;
    }

    // INPUT JUMLAH KOMPONEN
    cout << "Masukkan banyak komponen penilaian: ";
    cin >> n;

    if (!cin || n < 1 || n > 20) {
        cout << "Jumlah komponen harus 1-20!";
        return false;
    }

    // INPUT NAMA DAN BOBOT KOMPONEN
    // Ulang dari awal jika total bobot != 100
    do {
        for (int i = 0; i < n; i++) {

            cout << "\nKomponen ke-" << i + 1 << endl;

            cout << "Nama komponen (tanpa spasi): ";
            cin >> data[i].nama;

            // Ulang input bobot jika negatif
            do {
                cout << "Bobot komponen (%): ";
                cin >> data[i].bobot;

                if (!cin) {
                    cout << "Input bobot harus angka!";
                    return false;
                }

                if (data[i].bobot < 0)
                    cout << "Bobot tidak boleh negatif!\n";
            } while (data[i].bobot < 0);

            // i + 1 = hanya komponen yang sudah terisi
            totalBobot = hitungTotalBobot(data, i + 1);
        }

        // VALIDASI TOTAL BOBOT
        if (totalBobot != 100)
            cout << "\nTotal bobot harus 100%!\nSilakan input ulang.\n";

    } while (totalBobot != 100);

    // MEMILIH KOMPONEN YANG INGIN DICARI
    cout << "\n====================================\n";
    cout << "PILIH KOMPONEN YANG INGIN DICARI\n";
    cout << "====================================\n";

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << data[i].nama << endl;
    }

    cout << "\nMasukkan pilihan: ";
    cin >> pilihan;

    if (!cin || pilihan < 1 || pilihan > n) {
        cout << "Pilihan tidak valid!";
        return false;
    }

    indeksCari = pilihan - 1;

    if (data[indeksCari].bobot <= 0) {
        cout << "Bobot komponen yang dipilih harus lebih dari 0!";
        return false;
    }

    // INPUT NILAI KOMPONEN LAINNYA
    cout << "\n====================================\n";
    cout << "       INPUT NILAI KOMPONEN\n";
    cout << "====================================\n";

    for (int i = 0; i < n; i++) {

        // Komponen yang dicari tidak perlu diinput nilainya
        if (i == indeksCari) {
            data[i].banyakNilai = 0;
            data[i].rataRata = 0;

            cout << "\n" << data[i].nama
                 << " dilewati karena merupakan komponen yang dicari.\n";
        }

        // Input nilai komponen lainnya
        else {

            cout << "Banyak nilai " << data[i].nama << ": ";
            cin >> data[i].banyakNilai;

            if (!cin || data[i].banyakNilai < 1 || data[i].banyakNilai > 100) {
                cout << "Banyak nilai harus 1-100!";
                return false;
            }

            for (int j = 0; j < data[i].banyakNilai; j++) {

                cout << "Nilai ke-" << j + 1 << ": ";
                cin >> data[i].nilai[j];

                if (!cin || data[i].nilai[j] < 0 || data[i].nilai[j] > 100) {
                    cout << "Nilai harus berada di antara 0-100!";
                    return false;
                }
            }

            // Menghitung rata-rata komponen
            data[i].rataRata = hitungRataRata(
                data[i].nilai,
                data[i].banyakNilai
            );
        }
    }

    // MENGHITUNG NILAI SEMENTARA
    nilaiSementara = hitungNilaiSementara(
        data, n, indeksCari
    );

    // MENGHITUNG NILAI YANG DIBUTUHKAN
    nilaiDicari =
        (target - nilaiSementara) * 100.0
        / data[indeksCari].bobot;

    // OUTPUT HASIL
    cout << fixed << setprecision(2);

    cout << "\n====================================\n";
    cout << "          HASIL PERHITUNGAN\n";
    cout << "====================================\n";

    cout << "\nTarget nilai akhir: " << target;

    cout << "\nKomponen yang dipilih: "
         << data[indeksCari].nama;

    cout << "\nBobot komponen: "
         << data[indeksCari].bobot << "%";

    cout << "\nNilai sementara: " << nilaiSementara;

    if (nilaiDicari > 100) {
        cout << "\nTarget nilai tidak bisa tercapai.";
    }
    else if (nilaiDicari < 0) {
        cout << "\nTarget nilai sudah tercapai.";
    }
    else {
        cout << "\nRata-rata nilai " << data[indeksCari].nama
             << " yang harus didapatkan: " << nilaiDicari;
    }

    cout << "\n====================================\n";


    return true;
}

// SEQUENTIAL SEARCH: mencari mata kuliah berdasarkan nama
int cariMataKuliah(MataKuliah daftar[], int jumlah, string namaCari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == namaCari) return i;
    }
    return -1;
}

// SEARCH NILAI MAKSIMUM: mata kuliah yang paling butuh dikejar
// (hanya yang targetnya belum aman tetapi masih bisa tercapai)
int cariPalingButuhDikejar(MataKuliah daftar[], int jumlah) {
    int hasil = -1;
    for (int i = 0; i < jumlah; i++) {
        float x = daftar[i].nilaiDicari;
        if (x > 0 && x <= 100) {
            if (hasil == -1 || x > daftar[hasil].nilaiDicari) hasil = i;
        }
    }
    return hasil;
}

void tampilkanStatus(const MataKuliah &mk) {
    const Komponen &k = mk.data[mk.indeksCari];
    if (mk.nilaiDicari > 100)
        cout << "Target tidak bisa tercapai.\n";
    else if (mk.nilaiDicari <= 0)
        cout << "Target sudah tercapai.\n";
    else
        cout << "Rata-rata " << k.nama << " minimal: " << mk.nilaiDicari << endl;
}

int main() {
    static MataKuliah daftar[20];
    int jumlah;

    cout << "Masukkan banyak mata kuliah (1-20): ";
    cin >> jumlah;

    if (!cin || jumlah < 1 || jumlah > 20) {
        cout << "Jumlah mata kuliah harus 1-20!";
        return 0;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << "\n########## MATA KULIAH KE-" << i + 1 << " ##########\n";

        // nama tidak boleh kembar supaya hasil pencarian jelas
        do {
            cout << "Nama mata kuliah (tanpa spasi): ";
            if (!(cin >> daftar[i].nama)) return 0;
            if (cariMataKuliah(daftar, i, daftar[i].nama) != -1)
                cout << "Nama sudah dipakai!\n";
        } while (cariMataKuliah(daftar, i, daftar[i].nama) != -1);

        if (!inputMataKuliah(daftar[i])) return 0;
    }

    int menu;
    do {
        cout << "\n=========== MENU PENCARIAN ===========\n";
        cout << "1. Cari mata kuliah berdasarkan nama\n";
        cout << "2. Cari mata kuliah paling butuh dikejar\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        if (!(cin >> menu)) break;

        if (menu == 1) {
            string namaCari;
            cout << "Nama mata kuliah: ";
            cin >> namaCari;

            int i = cariMataKuliah(daftar, jumlah, namaCari);
            if (i == -1) {
                cout << "Mata kuliah tidak ditemukan.\n";
            } else {
                cout << "\n" << daftar[i].nama
                     << "\nTarget: " << daftar[i].target
                     << "\nNilai sementara: " << daftar[i].nilaiSementara << endl;
                tampilkanStatus(daftar[i]);
            }
        } else if (menu == 2) {
            int i = cariPalingButuhDikejar(daftar, jumlah);
            if (i == -1) {
                cout << "Tidak ada target yang masih bisa dikejar.\n";
            } else {
                cout << "\nPaling butuh dikejar: " << daftar[i].nama << endl;
                tampilkanStatus(daftar[i]);
            }

            for (int j = 0; j < jumlah; j++)
                if (daftar[j].nilaiDicari > 100)
                    cout << "Catatan: target " << daftar[j].nama
                         << " tidak bisa tercapai.\n";
        } else if (menu != 0) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (menu != 0);

    return 0;
}
