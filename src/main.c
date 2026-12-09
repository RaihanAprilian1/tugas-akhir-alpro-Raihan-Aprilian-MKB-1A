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
    } contoh[] = {
        {0,  "T3412AB"},
        {2,  "D5821KL"},
        {5,  "B4190MN"},
        {12, "T8821PQ"},
        {14, "F1904RS"},
        {18, "B7732UV"}
    };
    for (size_t i = 0; i < sizeof (contoh)/sizeof(contoh[0]); i++) {
        int idx = contoh[i].idx;
        if (idx >= 0 && idx < n) {
            slots[idx].terisi = 1;
            strcpy(slots[idx].platNomor, contoh[i].plat);
        }
    }
}

int cariSlotTertentu(const slotParkir slots[], int n, int targetLantai, int targetSlot){
    for(int i = 0; i < n; i++){
        if (slots[i].lantai == targetLantai && slots[i].nomorSlot == targetSlot){
            return i;
        }
    }
    return -1;
}

void urutkanBerdasarkanStatus (slotParkir slots[], int n){
    for (int i = 0; i < n -1; i++){
       for (int j = 0; j < n - 1 - i; j++){
        int harusTukar = 0;

        if (slots[j].terisi < slots[j + 1].terisi){
            harusTukar = 1; 
        }else if (slots[j].terisi == slots[j + 1].terisi){
            if (slots[j].lantai > slots[j + 1].lantai){
                harusTukar = 1;
            }else if (slots[j].lantai == slots[j + 1].lantai && slots[j].nomorSlot > slots[j + 1].nomorSlot){
                harusTukar = 1;
            } 
        }
        if (harusTukar){
            slotParkir temp = slots[j];
            slots[j] = slots[j +1];
            slots[j + 1] = temp;
        }
       } 
    }
}

void cetakTiket(const slotParkir *slot){
    printf("\n==============================================\n");
    printf("              TIKET PARKIR RESMI              \n");
    printf("==============================================\n");
    printf(" Lantai          : Lantai %d\n", slot->lantai);
    printf(" Nomor Slot      : #%d\n", slot->nomorSlot);
    printf(" Jenis Kendaraan : %s\n", slot->jenisKendaraan);
    printf(" Plat Nomor      : %s\n", slot->platNomor);
    printf(" Status          : TERISI\n");
    printf("==============================================\n\n");
}

void parkirPilihanOperator(slotParkir slots[], int n) {
    int jenisPilih;
    char jenisDicari[10];
    char platInput[15];
    int targetLantai, targetSlot;

    printf("Pilih jenis kendaraan (1 = MOTOR, 2 = MOBIL): ");
    if (scanf("%d", &jenisPilih) != 1) {
        while (getchar() != '\n');
        printf("Input jenis kendaraan tidak valid.\n\n");
        return;
    }
    if (jenisPilih == 1) {
        strcpy(jenisDicari, "MOTOR");
    } else if (jenisPilih == 2) {
        strcpy(jenisDicari, "MOBIL");
    } else {
        printf("Pilihan di luar rentang (gunakan 1 atau 2).\n\n");
        return;
    }
    printf("Masukkan plat nomor (tanpa spasi, maks 14 karakter): ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    if (fgets(platInput, sizeof(platInput), stdin) == NULL) {
        printf("Gagal membaca input plat nomor.\n\n");
        return;
    }
    size_t len = strlen(platInput);
    if (len > 0 && platInput[len - 1] == '\n') {
        platInput[len - 1] = '\0';
        len--;
    } else if (len == sizeof(platInput) - 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Plat nomor tidak valid: maksimal 14 karakter.\n\n");
        return;
    }
    if (len == 0) {
        printf("Plat nomor tidak boleh kosong.\n\n");
        return;
    }
    for (size_t i = 0; i < len; i++) {
        if (platInput[i] == ' ' || platInput[i] == '\t') {
            printf("Plat nomor tidak boleh mengandung spasi.\n\n");
            return;
        }
    }
    printf("Masukkan lantai tujuan (1 atau 2): ");
    if (scanf("%d", &targetLantai) != 1) {
        while (getchar() != '\n');
        printf("Input lantai harus berupa angka.\n\n");
        return;
    }
    printf("Masukkan nomor slot tujuan (1 - 12): ");
    if (scanf("%d", &targetSlot) != 1) {
        while (getchar() != '\n');
        printf("Input nomor slot harus berupa angka.\n\n");
        return;
    }
    int idx = cariSlotTertentu(slots, n, targetLantai, targetSlot);
    if (idx == -1) {
        printf("\nSlot #%d di Lantai %d tidak ditemukan / di luar rentang.\n\n", targetSlot, targetLantai);
        return;
    }
    if (strcmp(slots[idx].jenisKendaraan, jenisDicari) != 0) {
        printf("\nJenis kendaraan tidak sesuai! Slot #%d di Lantai %d khusus untuk %s.\n\n",
               targetSlot, targetLantai, slots[idx].jenisKendaraan);
        return;
    }
    if (slots[idx].terisi != 0) {
        printf("\nSlot #%d di Lantai %d sudah terisi oleh kendaraan %s.\n\n",
               targetSlot, targetLantai, slots[idx].platNomor);
        return;
    }
    slots[idx].terisi = 1;
    strcpy(slots[idx].platNomor, platInput);
    cetakTiket(&slots[idx]);
}

void tampilkanSemuaSlot(const slotParkir slots[], int n) {
    if (n <= 0) {
        printf("\nData slot kosong.\n\n");
        return;
    }
    printf("\n--- DAFTAR SELURUH SLOT PARKIR (%d SLOT) ---\n", n);
    for (int i = 0; i < n; i++) {
        printf("Lantai %d | Slot #%02d | %-5s | %-6s | Plat: %s\n",
               slots[i].lantai,
               slots[i].nomorSlot,
               slots[i].jenisKendaraan,
               slots[i].terisi ? "TERISI" : "KOSONG",
               slots[i].platNomor);
    }
    printf("\n");
}

void tampilkanRekapOkupansi(const slotParkir slots[], int n) {
    int totalMotor = 0, terisiMotor = 0;
    int totalMobil = 0, terisiMobil = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(slots[i].jenisKendaraan, "MOTOR") == 0) {
            totalMotor++;
            if (slots[i].terisi) terisiMotor++;
        } else if (strcmp(slots[i].jenisKendaraan, "MOBIL") == 0) {
            totalMobil++;
            if (slots[i].terisi) terisiMobil++;
        }
    }

    int kosongMotor = totalMotor - terisiMotor;
    int kosongMobil = totalMobil - terisiMobil;
    int totalTerisi = terisiMotor + terisiMobil;
    int totalKosong = n - totalTerisi;

    double persenMotor = (totalMotor > 0) ? ((double)terisiMotor / totalMotor) * 100.0 : 0.0;
    double persenMobil = (totalMobil > 0) ? ((double)terisiMobil / totalMobil) * 100.0 : 0.0;
    double persenTotal = (n > 0) ? ((double)totalTerisi / n) * 100.0 : 0.0;

    printf("\n=== REKAP & OKUPANSI PARKIR ===\n");
    printf("MOTOR : %d terisi, %d kosong dari %d slot (Okupansi: %.1f%%)\n",
           terisiMotor, kosongMotor, totalMotor, persenMotor);
    printf("MOBIL : %d terisi, %d kosong dari %d slot (Okupansi: %.1f%%)\n",
           terisiMobil, kosongMobil, totalMobil, persenMobil);
    printf("TOTAL : %d terisi, %d kosong dari %d slot (Okupansi: %.1f%%)\n\n",
           totalTerisi, totalKosong, n, persenTotal);
}

void keluarkanKendaraan(slotParkir slots[], int n) {
    int targetLantai, targetSlot;

    printf("Masukkan lantai (1 atau 2): ");
    if (scanf("%d", &targetLantai) != 1) {
        while (getchar() != '\n');
        printf("Input lantai harus berupa angka.\n\n");
        return;
    }
    printf("Masukkan nomor slot (1 - 12): ");
    if (scanf("%d", &targetSlot) != 1) {
        while (getchar() != '\n');
        printf("Input nomor slot harus berupa angka.\n\n");
        return;
    }
    int idx = cariSlotTertentu(slots, n, targetLantai, targetSlot);
    if (idx == -1) {
        printf("Nilai lantai atau nomor slot di luar rentang yang valid.\n\n");
        return;
    }
    if (slots[idx].terisi == 0) {
        printf("Slot #%d di Lantai %d memang sedang kosong.\n\n", targetSlot, targetLantai);
        return;
    }
    printf("Kendaraan %s di Lantai %d Slot #%d berhasil keluar.\n\n",
           slots[idx].platNomor, slots[idx].lantai, slots[idx].nomorSlot);
    slots[idx].terisi = 0;
    strcpy(slots[idx].platNomor, "-");
}

int main(void) {
    slotParkir slots[KAPASITAS_SLOT];
    muatDataAwal(slots, KAPASITAS_SLOT);

    int menu;
    do {
        printf("|==============================================|\n");
        printf("|     SISTEM PARKIR CERDAS MULTI-LANTAI        |\n");
        printf("|==============================================|\n");
        printf("| 1. Parkir Kendaraan & Tiket                  |\n");            
        printf("| 2. Tampilkan Seluruh Slot Parkir             |\n");        
        printf("| 3. Rekap & Persentase Okupansi Parkir        |\n");
        printf("| 4. Urutkan Slot Berdasarkan Status           |\n");
        printf("| 5. Keluarkan Kendaraan                       |\n");
        printf("| 0. Keluar Program                            |\n");
        printf("|==============================================|\n\n");
        printf("Pilih menu: ");

        if (scanf("%d", &menu) != 1) {
            while (getchar() != '\n');
            printf("Input menu harus berupa angka.\n\n");
            menu = -1;
            continue;
        }

        switch (menu) {
            case 1:
                parkirPilihanOperator(slots, KAPASITAS_SLOT);
                break;
            case 2:
                tampilkanSemuaSlot(slots, KAPASITAS_SLOT);
                break;
            case 3:
                tampilkanRekapOkupansi(slots, KAPASITAS_SLOT);
                break;
            case 4:
                urutkanBerdasarkanStatus(slots, KAPASITAS_SLOT);
                printf("\nDaftar slot berhasil diurutkan (TERISI di atas, lalu KOSONG).\n\n");
                break;
            case 5:
                keluarkanKendaraan(slots, KAPASITAS_SLOT);
                break;
            case 0:
                printf("\nProgram selesai. Terima kasih.\n");
                break;
            default:
                printf("\nPilihan menu tidak valid. Silakan pilih 0 - 5.\n\n");
                break;
        }
    } while (menu != 0);
    return 0;
}