# LAPORAN PENGGUNAAN AI 
Saya menggunakan AI dalam tugas ini, bantuan yang saya peroleh adalah pemahaman mengenai fungsi `array`, dan mengatasi eror ketika ingin run kode, bagian yang terpengaruh adalah `array`, perbaikan kode dan perancangan ide, kontribusi saya adalah membuat array dan mengulik lebih jauh tentang array, ide dasar awal, dan merangkai kode sendiri menyesuaikan dengan gaya saya sendiri dan cara saya memeriksa hasilnya adalah dengan cara mencoba membuat `array` nya sendiri dan mencobanya.

## 1. Penjelasan Cara Kerja Data Contoh Awal & Pencarian Slot Kosong
* **Pertanyaan / Perintah (Prompt):**
  *"Tolong jelaskan cara kerja bagian inisialisasi array data contoh dan fungsi."*
* **Ringkasan Keluaran:**
  Dijelaskan fungsi array data contoh untuk mengisi beberapa slot awal yang sudah terisi beserta plat nomornya, serta cara kerja perulangan dan kondisi pada `cariSlotKosong` untuk menemukan slot kosong pertama yang cocok dengan jenis kendaraan atau mengembalikan `-1` jika penuh.
* **Bagian yang Diterima / Diubah / Ditolak:**
  * **Diterima:** Penjelasan mengenai indeks array, syarat slot kosong dan kecocokan jenis kendaraan, serta nilai balik saat data ditemukan maupun tidak ditemukan.
  * **Diubah:** Penyesuaian penerapan kode dan penjelasan disesuaikan dengan struktur fungsi dan alur program yang saya buat sendiri.
  * **Ditolak:** Tidak ada bagian yang ditolak; penjelasan digunakan untuk membantu pemahaman saat menyusun dokumentasi dan menyiapkan penjelasan presentasi.
* **Cara Memeriksa Hasilnya:**
  Menguji skenario pencarian saat slot kosong tersedia dan saat slot untuk jenis kendaraan tertentu sudah penuh.

## 2. Memahami Kondisi Gagal Saat Menjalankan Input (`fgets` & `EOF`)
* **Pertanyaan / Perintah (Prompt):**
  *"Coba saya tidak paham mengenai peranan EOF dan terkait kodisi fgets"* (terkait kondisi `if (fgets(platInput, sizeof(platInput), stdin) == NULL)` dan peran `EOF` saat input dijalankan)
* **Ringkasan Keluaran:**
  Dijelaskan bahwa blok `fgets(...) == NULL` terpanggil ketika aliran input `stdin` terputus, berakhir, atau gagal dibaca dari sumber input/pipe, sedangkan input kosong, terlalu panjang, atau mengandung spasi ditangani oleh pengecekan setelah `fgets` berhasil membaca.
* **Bagian yang Diterima / Diubah / Ditolak:**
  * **Diterima:** Pemahaman perbedaan antara kegagalan aliran input (`NULL` / `EOF`) dan validasi isi teks plat nomor (kosong, > 14 karakter, atau berspasi).
  * **Diubah:** Alur penanganan input disesuaikan pada fungsi pengelolaan parkir agar tetap aman saat diuji di terminal.
  * **Ditolak:** Tidak ada bagian yang ditolak; penjelasan digunakan untuk memastikan alur baca input tidak macet saat dijalankan.
* **Cara Memeriksa Hasilnya:**
  Menjalankan program di terminal dan menguji berbagai input: `Enter` kosong, plat dengan spasi, plat lebih dari 14 karakter, serta simulasi akhir input (`Ctrl + D` / `Ctrl + Z`).

## Sumber Belajar & Referensi Lain 

1. **W3Schools (C Structures `struct`)** (`https://www.w3schools.com/c/c_structs.php`)  
Pembuatan tipe data bentukan `SlotParkir` untuk menyimpan lantai, nomor slot, jenis kendaraan, status terisi, dan plat nomor.
2. **W3Schools (C Arrays & String Functions `string.h`)** (`https://www.w3schools.com/c/c_arrays.php` dan `https://www.w3schools.com/c/c_strings_functions.php`)  
Penggunaan array of struct `slots[]`, penyalinan string dengan `strcpy()`, serta perbandingan string dengan `strcmp()`.
3. **W3School (C User Input, Switch, & Loops `while` / `do-while`)** (`https://www.w3schools.com/c/c_user_input.php`, `https://www.w3schools.com/c/c_switch.php`, dan `https://www.w3schools.com/c/c_while_loop.php`)   
Pembacaan input pengguna, perulangan menu utama `do-while`, percabangan `switch`, dan pembersihan input.
4. **Petani Kode (Mengenal Struktur `struct` pada C)** (`https://www.petanikode.com/c-struct/`)  
Referensi pembuatan dan akses anggota *struct* pada bahasa C.
5. **Petani Kode (Mengenal Fungsi pada C)** (`https://www.petanikode.com/c-fungsi/`)  
Referensi pemecahan logika program ke dalam fungsi-fungsi modular di luar `main()` beserta parameter dan nilai kembaliannya.
6. **Petani Kode (Mengambil Input dan Menampilkan Output di C)** (`https://www.petanikode.com/c-input-output/`)  
Referensi penggunaan `printf()`, format penentu tipe (`%d`, `%02d`, `%s`, `%.1f`), serta pembacaan input pengguna.
7. **Petani Kode (Tipe Data `enum` & Operasi File pada C)** (`https://www.petanikode.com/c-enum/` dan `https://www.petanikode.com/c-file/`)  
Referensi konsep penanda status/konstanta terstruktur serta data simulasi (`data/contoh-data.txt`).
8. **GeeksforGeeks (Linear Search & Bubble Sort in C)** (`https://www.geeksforgeeks.org/c/c-program-to-implement-linear-search/` dan `https://www.geeksforgeeks.org/c/c-program-for-bubble-sort/`)  
Referensi implementasi manual algoritma pencarian berurutan (*Linear Search*) dan pengurutan (*Bubble Sort*) pada bahasa C.