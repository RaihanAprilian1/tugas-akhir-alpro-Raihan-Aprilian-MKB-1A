# Pengujian Dan Alur kode 
Tabel pengujian di bawah ini mencakup 6 kasus wajib, beserta pengujian validasi untuk memastikan semua input sesuai yang di ingunkan dan di butuhkan 

## Rencana dan Hasil Pengujian Kode

| No | Skenario / Input | Hasil Diharapkan | Hasil Aktual & Status |
|:---|:-----------------|:-----------------|:----------------------|
| 1  | `Alur normal` (Parkir Masuk `L1-05`, plat `B1234XYZ`, lalu Keluar) | Sistem menemukan slot via `cariSlotTertentu`, mengubah `terisi` menjadi `1`, mencetak tiket, lalu mereset kembali menjadi `0` saat keluar | **Berhasil** — Tiket tercetak sesuai detail input dan status kembali `KOSONG` setelah keluar |
| 2  | `Kondisi belum ada data` (Mengosongkan 6 data awal, lalu cek menu `3` & `5`) | `tampilkanRekapOkupansi` menampilkan `0/24 (0.0%)` dan menu keluar menolak slot yang kosong | **Berhasil** — Rekap menampilkan `0/24` dan percobaan keluar pada slot kosong ditolak dengan peringatan jelas |
| 3  | `Pencarian data ditemukan` (Menu `5` pada `L1-01` yang terisi data contoh awal) | `cariSlotTertentu` mengembalikan indeks valid dan memproses pengeluaran kendaraan | **Berhasil** — Slot `L1-01` ditemukan pada indeks yang sesuai dan berhasil dikosongkan |
| 4  | `Pencarian data tidak ditemukan` (Input `targetLantai = 3` atau `targetSlot = 99`) | Validasi rentang menolak input dan `cariSlotTertentu` mengembalikan `-1` tanpa *crash* | **Berhasil** — Muncul pesan lantai/slot tidak ditemukan dan program kembali ke menu utama |
| 5  | `Pengurutan urutan belum teratur` (Slot terisi tersebar acak, jalankan menu `4`) | `urutkanBerdasarkanStatus` menyusun `TERISI` di atas dan `KOSONG` di bawah, urut `lantai` dan `nomorSlot` | **Berhasil** — Seluruh slot `TERISI` berkelompok di baris teratas secara urut diikuti slot `KOSONG` |
| 6  | `Validasi input tidak valid` (Input huruf `"abc"`, slot terisi, atau salah `jenisKendaraan`) | Buffer input dibersihkan (`getchar`) tanpa *infinite loop*, serta menolak slot penuh atau salah jenis | **Berhasil** — Input `"abc"` menampilkan pesan tidak valid dan parkir di slot salah jenis/penuh ditolak |