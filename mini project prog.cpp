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
    Komponen data[10];
    int indeksCari;
    float nilaiSementara;
    float nilaiDicari;
};

int hitungTotalBobot(Komponen data[], int n) {
    if (n == 0) {
        return 0;
    }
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
            total += data[i].rataRata * data[i].bobot / 100;
        }
    }

    return total;
}

int statusMK(MataKuliah &mk) {
    if (mk.nilaiDicari <= 0) {
        return 0;
    }
    else if (mk.nilaiDicari > 100) {
        return 2;
    }

    return 1;
}

void inputMataKuliah(MataKuliah &mk) {
    cout << "\nNama Mata Kuliah: ";
    cin >> ws;
    getline(cin, mk.nama);

    cout << "Masukkan target nilai (0-100): ";
    cin >> mk.target;

    while (mk.target < 0 || mk.target > 100) {
        cout << "Target harus 0-100. Masukkan kembali: ";
        cin >> mk.target;
    }

    cout << "Jumlah komponen penilaian (1-10): ";
    cin >> mk.n;

    while (mk.n < 1 || mk.n > 10) {
        cout << "Jumlah komponen harus 1-10. Masukkan kembali: ";
        cin >> mk.n;
    }

    for (int i = 0; i < mk.n; i++) {
        cout << "\nKomponen " << i + 1 << endl;

        cout << "Nama komponen: ";
        cin >> ws;
        getline(cin, mk.data[i].nama);

        cout << "Bobot (%): ";
        cin >> mk.data[i].bobot;

        while (mk.data[i].bobot < 0 || mk.data[i].bobot > 100) {
            cout << "Bobot harus 0-100. Masukkan kembali: ";
            cin >> mk.data[i].bobot;
        }
    }

    while (hitungTotalBobot(mk.data, mk.n) != 100) {
        cout << "\nTotal bobot harus 100%!\n";

        for (int i = 0; i < mk.n; i++) {
            cout << "Bobot " << mk.data[i].nama << ": ";
            cin >> mk.data[i].bobot;

            while (mk.data[i].bobot < 0 || mk.data[i].bobot > 100) {
                cout << "Bobot harus 0-100. Masukkan kembali: ";
                cin >> mk.data[i].bobot;
            }
        }
    }

    cout << "\nPilih komponen yang ingin dicari nilai minimalnya:\n";

    for (int i = 0; i < mk.n; i++) {
        cout << i + 1 << ". " << mk.data[i].nama
             << " (" << mk.data[i].bobot << "%)" << endl;
    }

    cout << "Pilihan: ";
    cin >> mk.indeksCari;

    while (mk.indeksCari < 1 || mk.indeksCari > mk.n ||
           mk.data[mk.indeksCari - 1].bobot == 0) {
        cout << "Pilihan tidak valid. Pilih kembali: ";
        cin >> mk.indeksCari;
    }

    mk.indeksCari--;

    for (int i = 0; i < mk.n; i++) {
        if (i != mk.indeksCari) {
            cout << "\nJumlah nilai " << mk.data[i].nama
                 << " yang sudah diperoleh: ";
            cin >> mk.data[i].banyakNilai;

            while (mk.data[i].banyakNilai < 1 ||
                   mk.data[i].banyakNilai > 100) {
                cout << "Jumlah nilai invalid. Masukkan kembali: ";
                cin >> mk.data[i].banyakNilai;
            }

            for (int j = 0; j < mk.data[i].banyakNilai; j++) {
                cout << "Nilai ke-" << j + 1 << ": ";
                cin >> mk.data[i].nilai[j];

                while (mk.data[i].nilai[j] < 0 ||
                       mk.data[i].nilai[j] > 100) {
                    cout << "Nilai harus 0-100. Masukkan kembali: ";
                    cin >> mk.data[i].nilai[j];
                }
            }

            mk.data[i].rataRata =
                hitungRataRata(mk.data[i].nilai,
                               mk.data[i].banyakNilai);
        }
    }

    mk.nilaiSementara =
        hitungNilaiSementara(mk.data, mk.n, mk.indeksCari);

    mk.nilaiDicari =
        (mk.target - mk.nilaiSementara) * 100 /
        mk.data[mk.indeksCari].bobot;

    cout << "\nMata kuliah berhasil ditambahkan!\n";
}

void tampilkanSemua(MataKuliah daftar[], int jumlah) {
    cout << "\n======== DAFTAR MATA KULIAH ========\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "\n- " << daftar[i].nama
             << " | Target: " << daftar[i].target
             << " | Sementara: " << daftar[i].nilaiSementara << endl;

        int s = statusMK(daftar[i]);

        if (s == 0) {
            cout << "Target sudah tercapai.\n";
        }
        else if (s == 1) {
            cout << "Rata-rata "
                 << daftar[i].data[daftar[i].indeksCari].nama
                 << " minimal: " << daftar[i].nilaiDicari << endl;
        }
        else {
            cout << "Target tidak bisa tercapai (butuh "
                 << daftar[i].data[daftar[i].indeksCari].nama
                 << " rata-rata " << daftar[i].nilaiDicari << ").\n";
        }
    }
}
void tampilkanSorting(MataKuliah daftar[], int jumlah, bool ascending) {
    int indeks[MAKS_MK];
    int banyak = 0;

    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 1) {
            indeks[banyak] = i;
            banyak++;
        }
    }

    for (int i = 0; i < banyak - 1; i++) {
        int posisi = i;

        for (int j = i + 1; j < banyak; j++) {
            if (ascending) {
                if (daftar[indeks[j]].nilaiDicari <
                    daftar[indeks[posisi]].nilaiDicari) {
                    posisi = j;
                }
            }
            else {
                if (daftar[indeks[j]].nilaiDicari >
                    daftar[indeks[posisi]].nilaiDicari) {
                    posisi = j;
                }
            }
        }

        int temp = indeks[i];
        indeks[i] = indeks[posisi];
        indeks[posisi] = temp;
    }

    cout << "\n===== HASIL SORTING =====\n";

    if (banyak == 0) {
        cout << "Tidak ada mata kuliah yang masih bisa dikejar.\n";
    }

    for (int i = 0; i < banyak; i++) {
        cout << i + 1 << ". " << daftar[indeks[i]].nama
             << " | Nilai minimal: "
             << daftar[indeks[i]].nilaiDicari << endl;
    }

    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 0) {
            cout << daftar[i].nama << ": Target sudah tercapai.\n";
        }
        else if (statusMK(daftar[i]) == 2) {
            cout << daftar[i].nama << ": Target tidak bisa tercapai.\n";
        }
    }
}
void menuSorting(MataKuliah daftar[], int jumlah) {
    int pilihan;

    do {
        cout << "\n===== MENU SORTING =====\n";
        cout << "1. Nilai minimal terkecil\n";
        cout << "2. Nilai minimal terbesar\n";
        cout << "0. Kembali\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        while (pilihan < 0 || pilihan > 2) {
            cout << "Pilihan tidak valid. Masukkan kembali: ";
            cin >> pilihan;
        }

        if (pilihan == 1) {
            tampilkanSorting(daftar, jumlah, true);
        }
        else if (pilihan == 2) {
            tampilkanSorting(daftar, jumlah, false);
        }

    } while (pilihan != 0);
}

int cariPalingButuhDikejar(MataKuliah daftar[], int jumlah) {
    int posisi = -1;

    for (int i = 0; i < jumlah; i++) {
        if (statusMK(daftar[i]) == 1) {
            if (posisi == -1 ||
                daftar[i].nilaiDicari > daftar[posisi].nilaiDicari) {
                posisi = i;
            }
        }
    }

    return posisi;
}

void menuSearching(MataKuliah daftar[], int jumlah) {
    int i = cariPalingButuhDikejar(daftar, jumlah);

    if (i == -1) {
        cout << "Tidak ada target yang masih bisa dikejar.\n";
    }
    else {
        cout << "\nPaling butuh dikejar: "
             << daftar[i].nama << endl;

        int s = statusMK(daftar[i]);

        if (s == 0) {
            cout << "Target sudah tercapai.\n";
        }
        else if (s == 1) {
            cout << "Rata-rata "
                 << daftar[i].data[daftar[i].indeksCari].nama
                 << " minimal: " << daftar[i].nilaiDicari << endl;
        }
        else {
            cout << "Target tidak bisa tercapai (butuh "
                 << daftar[i].data[daftar[i].indeksCari].nama
                 << " rata-rata " << daftar[i].nilaiDicari << ").\n";
        }
    }

    for (int j = 0; j < jumlah; j++) {
        if (statusMK(daftar[j]) == 2) {
            cout << "Catatan: target " << daftar[j].nama
                 << " tidak bisa tercapai.\n";
        }
    }
}

int main() {
    MataKuliah daftar[MAKS_MK];
    int jumlah = 0;
    int menu;

    do {
        cout << "\n========== KALKULATOR TARGET NILAI ==========\n";
        cout << "1. Tambah mata kuliah\n";
        cout << "2. Tampilkan semua mata kuliah\n";
        cout << "3. Sorting\n";
        cout << "4. Searching\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> menu;

        while (menu < 0 || menu > 4) {
            cout << "Pilihan tidak valid. Masukkan kembali: ";
            cin >> menu;
        }

        switch (menu) {
            case 1:
                if (jumlah >= MAKS_MK) {
                    cout << "Daftar mata kuliah sudah penuh!\n";
                }
                else {
                    inputMataKuliah(daftar[jumlah]);
                    jumlah++;
                }
                break;

            case 2:
                if (jumlah == 0) {
                    cout << "Belum ada mata kuliah.\n";
                }
                else {
                    tampilkanSemua(daftar, jumlah);
                }
                break;

            case 3:
                if (jumlah == 0) {
                    cout << "Belum ada mata kuliah.\n";
                }
                else {
                    menuSorting(daftar, jumlah);
                }
                break;

            case 4:
                if (jumlah == 0) {
                    cout << "Belum ada mata kuliah.\n";
                }
                else {
                    menuSearching(daftar, jumlah);
                }
                break;

            case 0:
                cout << "\nProgram selesai.\n";
                break;
        }

    } while (menu != 0);

    return 0;
}
