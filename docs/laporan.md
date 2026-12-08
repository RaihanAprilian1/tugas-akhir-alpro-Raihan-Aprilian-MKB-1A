# LAPORAN PROYEK AKHIR ALGORITMA DAN PEMROGRAMAN C

## Sistem Parkir Cerdas Multi-Lantai (SPC)

**Disusun oleh:** [Nama Lengkap Kamu]  
**NIM / Kelas:** [NIM / Kelas Kamu]  
**Mata Kuliah:** Algoritma dan Pemrograman   

---

## 1. Analisis Masalah dan Bukti *Empathize*

### 1.1 Latar Belakang
Berdasarkan pengamatan langsung di area parkir STS, pengendara mobil sering mengalami kesulitan untuk menemukan ruang parkir yang kosong. Karcis parkir yang diberikan di pintu masuk umumnya hanya memuat kode batang (*barcode*) untuk kebutuhan pembayaran tanpa disertai informasi mengenai nomor atau lokasi slot parkir yang masih tersedia. Akibatnya, pengendara harus berkeliling di dalam area parkir dan bahkan melewati titik parkir kosong yang sama hingga berkali-kali sebelum menemukannya. Kondisi ini membuang waktu, menguras tenaga, serta berpotensi memicu kepadatan kendaraan di dalam area parkir.

* **Rumusan Masalah:** Sulitnya menemukan slot parkir yang tersedia di area parkir STS secara cepat karena belum adanya sistem informasi yang mengarahkan pengendara ke lokasi slot kosong.
* **Pihak yang Mengalami Masalah:** Pengguna area parkir STS (pengendara).
* **Pengguna Program:** Petugas atau operator parkir.

### 1.2 Bukti Tahap *Empathize*
Untuk memvalidasi permasalahan di lapangan, dilakukan pengamatan langsung serta wawancara singkat (data disajikan secara anonim) dengan pengguna area parkir dan petugas penitipan helm di lokasi:

* **Petugas Penitipan Helm:** Menyampaikan bahwa pada jam-jam sibuk, banyak pengendara yang berputar-putar hanya untuk mencari ruang kosong. Padahal, slot parkir yang kosong sebenarnya masih tersedia di bagian sudut area parkir, tetapi tidak terlihat oleh pengendara dari jalur utama.
* **Pengguna Parkir:** Mengeluhkan terjadinya perebutan ruang parkir kosong di area yang dekat dengan pintu masuk utama saat kondisi ramai. Pengendara yang kalah cepat menempati slot tersebut terpaksa kembali berkeliling untuk mencari tempat lain. Ketika ditanya mengenai solusi yang diharapkan, pengguna menginginkan adanya sistem yang langsung menentukan nomor slot parkir sejak awal masuk sehingga setiap pengendara memiliki kepastian tempat parkir dan menghindari perebutan slot.

---

## 2. Solusi, Manfaat, dan Batasan Program

### 2.1 Solusi yang Dirancang
Untuk mengatasi permasalahan tersebut dari sudut pandang operasional petugas, dirancang program **Sistem Parkir Cerdas (SPC)** berbasis terminal menggunakan bahasa C. Program ini membantu operator mengelola **24 slot parkir** yang terbagi ke dalam dua lantai berdasarkan jenis kendaraan (**Lantai 1 khusus MOTOR** dan **Lantai 2 khusus MOBIL**). Fitur utama yang disediakan meliputi:
1. **Pencatatan Kendaraan Masuk & Cetak Tiket:** Operator menginputkan jenis kendaraan, plat nomor, serta lantai dan nomor slot tujuan, lalu program mencetak karcis/tiket parkir yang mencantumkan informasi lokasi slot secara spesifik.
2. **Pemantauan Status Slot & Pengurutan (*Sorting*):** Menampilkan daftar seluruh slot parkir beserta status keterisiannya (`TERISI` atau `KOSONG`) secara terurut untuk memudahkan pengecekan ketersediaan ruang.
3. **Rekapitulasi Okupansi:** Menghitung jumlah slot yang terisi, slot yang masih kosong, serta persentase tingkat keterisian area parkir.
4. **Pencatatan Kendaraan Keluar:** Mencari lokasi slot kendaraan yang akan keluar dan memperbarui status slot tersebut menjadi kosong kembali.

### 2.2 Manfaat Program
* **Bagi Pengguna Parkir:** Memperoleh kepastian lokasi slot parkir melalui tiket masuk sehingga mempersingkat waktu pencarian dan menghemat tenaga.
* **Bagi Operator Parkir:** Memudahkan pemantauan slot parkir yang masih kosong serta mendata jumlah kendaraan yang masuk dan keluar secara akurat.

### 2.3 Batasan Program
* **Operasional Semi-Otomatis:** Program berbasis antarmuka teks (terminal) tanpa sensor otomatis, sehingga proses pencatatan kendaraan masuk dan keluar masih memerlukan operator untuk menginputkan data.
* **Penyimpanan Sementara (*In-Memory*):** Data parkir disimpan di memori utama selama program berjalan dan belum terhubung ke basis data (*database*), sehingga seluruh perubahan data akan hilang/kembali ke kondisi awal apabila program dihentikan.
* **Kapasitas Tetap:** Jumlah petak parkir dibatasi sebanyak 24 slot (12 slot motor di Lantai 1 dan 12 slot mobil di Lantai 2).

---

## 3. Rancangan Struktur Data, *Sorting*, dan *Searching*

### 3.1 Rancangan Atribut `struct`
Program menggunakan tipe data bentukan `struct slotParkir` dalam bentuk *array of struct* (`slotParkir slots[24]`) agar seluruh atribut pada satu petak parkir tersimpan dalam satu kesatuan data:

| Nama Atribut | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `nomorSlot` | `int` | Nomor urut untuk slot parkiran (1 sampai 12 per lantai) |
| `lantai` | `int` | Lokasi lantai area parkir (Lantai 1 untuk motor, Lantai 2 untuk mobil) |
| `jenisKendaraan` | `char[10]` | Kategori kendaraan yang diperbolehkan (`MOTOR` atau `MOBIL`) |
| `terisi` | `int` | Penanda status keterisian slot (`0` = KOSONG, `1` = TERISI) |
| `platNomor` | `char[15]` | Nomor polisi kendaraan untuk mencegah duplikasi data (contoh: `T1234B`, atau `"-"` jika kosong) |

### 3.2 Rancangan Algoritma *Sorting* (*Bubble Sort*)
* **Metode:** *Bubble Sort* buatan sendiri tanpa fungsi pustaka siap pakai.
* **Cara Kerja:** Program membandingkan dua elemen `struct slotParkir` yang bersebelahan secara berulang dan menukar posisinya apabila urutannya belum sesuai kriteria (mengurutkan status keterisian serta urutan `lantai` dan `nomorSlot` dari terkecil ke terbesar).
* **Tujuan:** Menampilkan seluruh slot parkir secara rapi dan berurutan agar memudahkan operator dalam memantau slot mana saja yang masih kosong maupun yang sudah terisi.

### 3.3 Rancangan Algoritma *Searching* (*Linear Search*)
* **Metode:** *Linear Search* buatan sendiri.
* **Cara Kerja:** Program menelusuri elemen array `slots[]` satu per satu dari indeks awal (`0`) hingga indeks akhir (`n - 1`) untuk mencocokkan kunci pencarian berupa `lantai` dan `nomorSlot`. Jika ditemukan, fungsi mengembalikan indeks slot tersebut; jika tidak ditemukan hingga akhir array, fungsi mengembalikan nilai `-1`.
* **Tujuan:** Memvalidasi ketersediaan dan kesesuaian jenis kendaraan pada slot yang dituju saat kendaraan masuk, serta menemukan posisi slot yang akan dikosongkan saat kendaraan keluar.