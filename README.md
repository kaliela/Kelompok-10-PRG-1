# 🎯 Tugas Project Pemorgraman Kelas PRG-1 Kelompok 10

Aplikasi berbasis konsol (*Command Line Interface*) yang dibuat menggunakan bahasa pemrograman **C++** untuk membantu mahasiswa menghitung nilai minimal yang harus dicapai pada komponen penilaian tertentu (seperti UAS, Proyek Akhir, atau Kuis) agar dapat memenuhi target nilai akhir mata kuliah yang diinginkan.

Proyek ini disusun untuk memenuhi tugas mata kuliah Pemrograman Dasar / Algoritma dan Pemrograman.

---

## 👥 Anggota Kelompok 10

1. **Siddiq Insan Syahada**
2. **Takbir Cendekia Aswaja**
3. **Amelia Heidi Setiawan**
4. **Kalila Indri Sahasika**
5. **Muhammad Nashir Al Haq**

---

## ✨ Fitur Utama

1. **Tambah Mata Kuliah & Komponen Penilaian**
   * Mendukung hingga maksimal 20 mata kuliah.
   * Setiap mata kuliah dapat memiliki 1 hingga 10 komponen penilaian (misalnya: Tugas, Kuis, UTS, UAS) dengan validasi total bobot harus tepat $100\%$.
   * Setiap komponen dapat menampung hingga 100 data nilai untuk dihitung rata-ratanya secara otomatis.
2. **Kalkulasi Target Nilai Otomatis**
   * Menghitung akumulasi nilai sementara dari komponen yang sudah memiliki nilai.
   * Menentukan nilai rata-rata minimal yang dibutuhkan pada komponen yang dipilih untuk mencapai target akhir.
   * Memberikan status otomatis apakah target **sudah tercapai**, **masih bisa dikejar**, atau **tidak mungkin tercapai** (jika nilai yang dibutuhkan $> 100$).
3. **Tampilkan Daftar Mata Kuliah**
   * Menampilkan ringkasan seluruh mata kuliah yang telah diinput beserta nilai target, nilai sementara, dan status pencapaiannya.
4. **Fitur Sorting (Pengurutan)**
   * Menggunakan algoritma *Selection Sort* untuk mengurutkan mata kuliah yang masih bisa dikejar berdasarkan nilai minimal terkecil (*ascending*) maupun terbesar (*descending*).
5. **Fitur Searching (Pencarian Prioritas)**
   * Menggunakan algoritma *Linear Search* untuk menemukan mata kuliah yang paling membutuhkan usaha ekstra (nilai minimal tertinggi yang masih dalam batas realistis $\le 100$).

---

## 🧠 Konsep Pemrograman yang Diterapkan

Program ini mengimplementasikan beberapa konsep fundamental dalam C++:
* **Struct & Array of Struct:** Menggunakan `struct Komponen` dan `struct MataKuliah` untuk memodelkan data secara terstruktur.
* **Fungsi Rekursif:** Diterapkan pada fungsi `hitungTotalBobot()` untuk memvalidasi jumlah persentase bobot penilaian.
* **Algoritma Pengurutan (*Selection Sort*):** Diterapkan pada fungsi `tampilkanSorting()` untuk mengurutkan prioritas nilai minimal.
* **Algoritma Pencarian (*Linear Search*):** Diterapkan pada fungsi `cariPalingButuhDikejar()` untuk mencari nilai maksimum dari daftar target yang realistis.
* **Validasi Input:** Memastikan setiap masukan pengguna (target, bobot, jumlah komponen, dan nilai) berada dalam rentang yang valid ($0 - 100$).

---

## 📐 Rumus Perhitungan

Perhitungan nilai minimal yang dicari menggunakan formula matematis berikut:

$$\text{Nilai Sementara} = \sum \left( \text{Rata-rata Komponen} \times \frac{\text{Bobot Komponen}}{100} \right)$$

$$\text{Nilai Minimal Dicari} = \frac{(\text{Target Nilai} - \text{Nilai Sementara}) \times 100}{\text{Bobot Komponen Dicari}}$$

---

## 🚀 Cara Menjalankan Program

### Prasyarat
Pastikan komputer Anda sudah terinstal compiler C++ seperti **GCC (g++)**, **MinGW**, atau IDE seperti **Code::Blocks**, **Dev-C++**, maupun **Visual Studio Code**.

### Langkah Kompilasi & Eksekusi
1. *Clone* repositori ini atau unduh file kode sumber (misalnya `main.cpp`).
   ```bash
   git clone https://github.com/username-anda/kalkulator-target-nilai.git
   cd kalkulator-target-nilai
   ```
2. Kompilasi kode program menggunakan terminal/CMD:
   ```bash
   g++ main.cpp -o kalkulator_nilai
   ```
3. Jalankan program yang telah dikompilasi:
   * **Windows:**
     ```bash
     kalkulator_nilai.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./kalkulator_nilai
     ```

---

## 🖥️ Contoh Alur Penggunaan

```text
========== KALKULATOR TARGET NILAI ==========
1. Tambah mata kuliah
2. Tampilkan semua mata kuliah
3. Sorting
4. Searching
0. Keluar
Pilihan: 1

Nama Mata Kuliah: Algoritma dan Pemrograman
Masukkan target nilai (0-100): 85
Jumlah komponen penilaian (1-10): 3

Komponen 1
Nama komponen: Tugas
Bobot (%): 20

Komponen 2
Nama komponen: UTS
Bobot (%): 40

Komponen 3
Nama komponen: UAS
Bobot (%): 40

Pilih komponen yang ingin dicari nilai minimalnya:
1. Tugas (20%)
2. UTS (40%)
3. UAS (40%)
Pilihan: 3

Jumlah nilai Tugas yang sudah diperoleh (1-100): 2
Nilai ke-1: 80
Nilai ke-2: 90

Jumlah nilai UTS yang sudah diperoleh (1-100): 1
Nilai ke-1: 78

Mata kuliah berhasil ditambahkan!
```

---

## 📄 Lisensi

Proyek ini dibuat untuk tujuan pembelajaran dan akademik. Silakan digunakan atau dikembangkan lebih lanjut sesuai kebutuhan.
