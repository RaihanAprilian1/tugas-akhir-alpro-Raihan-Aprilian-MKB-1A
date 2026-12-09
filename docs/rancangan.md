# Rancangan dan Progres

## Flowchart

![Flowchart](./image/Flowchart%20alpro.drawio%20(3).png)

## Rancangan struct 

```c

typedef struct {
    int nomorSlot 
    int lantai
    char jenisKendaraan 
    int terisi
    char platNomor
}slotParkir;
```

## Daftar Fungsi Yang Saya Gunakan
1.Fungsi `muatDataAwal` dengan isi `slotParkir slots[], int n` bertipe `void` yang berfungsi untuk menginisialisasi 24 slotparkir untuk lantai 1 & 2.  
2.Fungsi `cariSlotTertentu` dengan isi `const slotParkir slots[], int n, int targetLantai, int targetSlot` bertipe `int` yang berfungsi untuk mencari indeks slot berdasarkan lantai dan nomor yang di pilih menggunakan Linear search.  
3.Fungsi `urutkanBerdasarkanStatus` dengan isi `slotParkir slots[], int n` bertipe `void` yang digunakan untuk mensorting slot parkir dari yang terisi terlebih dahulu lalu dari slot kosong terkecil.  
4.Fungsi `cetakTiket` dengan isi `const slotParkir *slot` bertipe `void` yang berfungsi untuk mencetak tiket parkir yang kemudian akan di berikan kepada pengguna.  
5.Fungsi `parkirPilihanOperator` dengan isi `slotParkir slots[], int n` bertipe `void` yang berfungsi untuk memproses data kendaraan yang masuk berdasarkan lantai dan nomor slot yang di pilih langsung oleh operator, juga validasi jika input tidak sesuai.  
6.Fungsi `tampilkanSemuaSlot` dengan isi `const slotParkir slots[], int n` bertipe `void` yang berfungsi untuk menampilkan seluruh slotparkir yang terisi dan kosong, beserta lantai, nomor slot, dan plat nomor.  
7.Fungsi `tampilkanRekapOkupansi` dengan isi `const slotParkir slots[], int n` bertipe `void` untuk menghitung total slot yang terisi dan kosong juga presentase okupansi dari setiap kendaraan,  
8.Fungsi `keluarKendaraan` dengan isi `slotParkir slots[], int n` bertipe `void` yang berfungsi untuk mengeluarkan data kendaan jika kendaraan tersebut ingin keluar. 

## Kode Nonfinal 

```c
#include <stdio.h>
#include <string.h>

#define KAPASITAS_SLOT 24

typedef struct {
    int nomorSlot;
    int lantai;
    char jenisKendaraan[10];
    int terisi;
    char platNomor[15];
} slotParkir;

void muatDataAwal(slotParkir slots[], int n) {
    for (int i = 0; i < n; i++) {
        if (i < 12) {
            slots[i].lantai = 1;
            slots[i].nomorSlot = i + 1;
            strcpy(slots[i].jenisKendaraan, "MOTOR");
        } else {
            slots[i].lantai = 2;
            slots[i].nomorSlot = i - 11;
            strcpy(slots[i].jenisKendaraan, "MOBIL");
        }
        slots[i].terisi = 0;
        strcpy(slots[i].platNomor, "-");
    }
     struct {
        int idx;
        const char *plat;
    } contoh[6] = {
        {0,  "T3412AB"},
        {2,  "D5821KL"},
        {5,  "B4190MN"},
        {12, "T8821PQ"},
        {14, "F1904RS"},
        {18, "B7732UV"}
    };
    for (int i = 0; i < 6; i++) {
        int idx = contoh[i].idx;
        if (idx >= 0 && idx < n) {
            slots[idx].terisi = 1;
            strcpy(slots[idx].platNomor, contoh[i].plat);
        }
    }
}
int cariSlotTertentu(const slotParkir slots[], int n, int targetLantai, int targetSlot){
    for (int i = 0; i < n; i++){
        if (slots[i].lantai == targetLantai && slots[i].nomorSlot == targetSlot){
            return i;
        }
    }
   
}

void tampilkanSemuaSlot(const slotParkir slots[], int n){
    for (int i = 0; i < n; i++){
        printf ("lantai %d | slot #%02d | %-5s | %-6s | plat: %s\n", slots[i].lantai, slots[i].nomorSlot, slots[i].jenisKendaraan, slots[i].terisi ? "TERISI" : "KOSONG", slots[i].platNomor);
    }
}

int main (void){
    slotParkir slots [KAPASITAS_SLOT];
    muatDataAwal(slots, KAPASITAS_SLOT);

    int lantai = 1, slot = 4;
    int idx = cariSlotTertentu(slots, KAPASITAS_SLOT, lantai, slot);
    if (idx != -1 && slots[idx].terisi == 0){
        slots[idx].terisi = 1;
        strcpy(slots[idx].platNomor, "B9999XY");
        printf("Berhasil parkir di lantai %d Slot #%02d\n\n", lantai, slot);
    }
    tampilkanSemuaSlot(slots, KAPASITAS_SLOT);
    return 0;
}
```

## Satu kendala yang saya alami
* banyak sekali text yang typo hingga tidak terbaca oleh sistem dan membuat nya menjadi error dan tidak bisa di jalankan. 
* Tidak bisa me run code nya karena ada tulisan `Fatal error`  

## Upaya Perbaikan 
* dengan cara mengetes kode ini dan melihat apa saja yang tidak terdeklarasi karena typo lalu saya revisi kembali dan mengetesnya hingga bisa di jalankan.

* Saya harus restart laptop saya, setelah di restart bisa lagi menjalankan kode nya 