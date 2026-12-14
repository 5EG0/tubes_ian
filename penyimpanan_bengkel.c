#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PARTS 100
#define CODE_LEN  20
#define NAME_LEN  50
#define CAT_LEN   30

typedef struct {
    char code[CODE_LEN];
    char name[NAME_LEN];
    char category[CAT_LEN];
    int stock;
    int minimumStock;
    double price;
} SparePart;

SparePart parts[MAX_PARTS];
int partCount = 0;

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readInt(const char *prompt) {
    char buffer[100];
    char *end;
    long value;

    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);

        if (end != buffer && *end == '\0') {
            return (int)value;
        }

        printf("Input harus berupa angka bulat. Coba lagi.\n");
    }
}

double readDouble(const char *prompt) {
    char buffer[100];
    char *end;
    double value;

    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        value = strtod(buffer, &end);

        if (end != buffer && *end == '\0' && value >= 0) {
            return value;
        }

        printf("Input harus berupa angka >= 0. Gunakan titik untuk desimal.\n");
    }
}

int searchByCode(const char code[]) {
    int i;

    for (i = 0; i < partCount; i++) {
        if (strcmp(parts[i].code, code) == 0) {
            return i;
        }
    }

    return -1;
}

void printTableHeader(void) {
    printf("\n%-12s %-24s %-18s %8s %10s %14s\n",
           "KODE", "NAMA", "KATEGORI", "STOK", "MIN. STOK", "HARGA/UNIT");
    printf("-----------------------------------------------------------------------------------------------\n");
}

void printPart(const SparePart *p) {
    printf("%-12s %-24s %-18s %8d %10d Rp %11.2f\n",
           p->code, p->name, p->category,
           p->stock, p->minimumStock, p->price);
}

void showAllParts(void) {
    int i;

    if (partCount == 0) {
        printf("\nBelum ada data suku cadang.\n");
        return;
    }

    printTableHeader();

    for (i = 0; i < partCount; i++) {
        printPart(&parts[i]);
    }

    printf("\nJumlah jenis suku cadang: %d\n", partCount);
}

void addPart(void) {
    SparePart newPart;

    if (partCount >= MAX_PARTS) {
        printf("\nKapasitas data penuh. Maksimal %d jenis.\n", MAX_PARTS);
        return;
    }

    printf("\n========== TAMBAH SUKU CADANG ==========\n");

    readLine("Masukkan kode barang       : ", newPart.code, CODE_LEN);

    if (strlen(newPart.code) == 0) {
        printf("Kode tidak boleh kosong.\n");
        return;
    }

    if (searchByCode(newPart.code) != -1) {
        printf("Kode sudah digunakan. Gunakan kode lain.\n");
        return;
    }

    readLine("Masukkan nama barang       : ", newPart.name, NAME_LEN);
    readLine("Masukkan kategori          : ", newPart.category, CAT_LEN);
    newPart.stock = readInt("Masukkan jumlah stok       : ");
    newPart.minimumStock = readInt("Masukkan batas stok minimum: ");
    newPart.price = readDouble("Masukkan harga per unit    : ");

    if (strlen(newPart.name) == 0 || strlen(newPart.category) == 0 ||
        newPart.stock < 0 || newPart.minimumStock < 0) {
        printf("Data tidak valid. Penambahan dibatalkan.\n");
        return;
    }

    parts[partCount] = newPart;
    partCount++;

    printf("\nSuku cadang berhasil ditambahkan.\n");
}

void findPart(void) {
    char code[CODE_LEN];
    int index;

    printf("\n========== CARI SUKU CADANG ==========\n");
    readLine("Masukkan kode barang yang dicari: ", code, CODE_LEN);

    index = searchByCode(code);

    if (index == -1) {
        printf("Suku cadang dengan kode %s tidak ditemukan.\n", code);
    } else {
        printf("\nData ditemukan:\n");
        printTableHeader();
        printPart(&parts[index]);
    }
}

void sortByStock(void) {
    int i, j;
    SparePart temp;

    if (partCount < 2) {
        printf("\nData belum cukup untuk diurutkan.\n");
        return;
    }

    for (i = 0; i < partCount - 1; i++) {
        for (j = 0; j < partCount - i - 1; j++) {
            if (parts[j].stock > parts[j + 1].stock) {
                temp = parts[j];
                parts[j] = parts[j + 1];
                parts[j + 1] = temp;
            }
        }
    }

    printf("\nData berhasil diurutkan berdasarkan stok (terkecil ke terbesar).\n");
    showAllParts();
}

void stockIn(void) {
    char code[CODE_LEN];
    int index, amount;

    printf("\n========== BARANG MASUK ==========\n");
    readLine("Masukkan kode barang: ", code, CODE_LEN);

    index = searchByCode(code);

    if (index == -1) {
        printf("Kode barang tidak ditemukan.\n");
        return;
    }

    amount = readInt("Jumlah barang masuk: ");

    if (amount <= 0) {
        printf("Jumlah harus lebih dari 0.\n");
        return;
    }

    parts[index].stock += amount;
    printf("Stok berhasil ditambahkan. Stok sekarang: %d\n",
           parts[index].stock);
}

void stockOut(void) {
    char code[CODE_LEN];
    int index, amount;

    printf("\n========== BARANG KELUAR ==========\n");
    readLine("Masukkan kode barang: ", code, CODE_LEN);

    index = searchByCode(code);

    if (index == -1) {
        printf("Kode barang tidak ditemukan.\n");
        return;
    }

    amount = readInt("Jumlah barang keluar: ");

    if (amount <= 0) {
        printf("Jumlah harus lebih dari 0.\n");
        return;
    }

    if (amount > parts[index].stock) {
        printf("Stok tidak mencukupi. Stok tersedia: %d\n",
               parts[index].stock);
        return;
    }

    parts[index].stock -= amount;
    printf("Barang keluar berhasil dicatat. Stok sekarang: %d\n",
           parts[index].stock);
}

void editPart(void) {
    char code[CODE_LEN];
    int index;

    printf("\n========== EDIT SUKU CADANG ==========\n");
    readLine("Masukkan kode barang: ", code, CODE_LEN);

    index = searchByCode(code);

    if (index == -1) {
        printf("Kode barang tidak ditemukan.\n");
        return;
    }

    printf("Kosongkan input teks jika tidak ingin mengubahnya.\n");

    char newName[NAME_LEN];
    char newCategory[CAT_LEN];

    readLine("Nama baru      : ", newName, NAME_LEN);
    readLine("Kategori baru  : ", newCategory, CAT_LEN);

    if (strlen(newName) > 0) {
        strcpy(parts[index].name, newName);
    }

    if (strlen(newCategory) > 0) {
        strcpy(parts[index].category, newCategory);
    }

    printf("Data teks berhasil diperbarui.\n");
    printf("Untuk mengubah stok gunakan menu Barang Masuk/Keluar.\n");
    printf("Harga saat ini: Rp %.2f\n", parts[index].price);

    char answer[10];
    readLine("Ubah harga? (y/n): ", answer, sizeof(answer));

    if (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0) {
        parts[index].price = readDouble("Harga baru: ");
    }

    printf("Data berhasil diperbarui.\n");
}

void deletePart(void) {
    char code[CODE_LEN];
    char answer[10];
    int index, i;

    printf("\n========== HAPUS SUKU CADANG ==========\n");
    readLine("Masukkan kode barang: ", code, CODE_LEN);

    index = searchByCode(code);

    if (index == -1) {
        printf("Kode barang tidak ditemukan.\n");
        return;
    }

    printf("Barang yang akan dihapus: %s\n", parts[index].name);
    readLine("Yakin ingin menghapus? (y/n): ", answer, sizeof(answer));

    if (strcmp(answer, "y") != 0 && strcmp(answer, "Y") != 0) {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    for (i = index; i < partCount - 1; i++) {
        parts[i] = parts[i + 1];
    }

    partCount--;
    printf("Data berhasil dihapus.\n");
}

void inventoryReport(void) {
    int i;
    int totalStock = 0;
    int lowStockCount = 0;
    double totalValue = 0;

    printf("\n========== LAPORAN INVENTARIS ==========\n");

    if (partCount == 0) {
        printf("Belum ada data inventaris.\n");
        return;
    }

    for (i = 0; i < partCount; i++) {
        totalStock += parts[i].stock;
        totalValue += parts[i].stock * parts[i].price;

        if (parts[i].stock <= parts[i].minimumStock) {
            lowStockCount++;
        }
    }

    printf("Jumlah jenis barang       : %d\n", partCount);
    printf("Total seluruh stok        : %d unit\n", totalStock);
    printf("Jumlah barang stok menipis: %d jenis\n", lowStockCount);
    printf("Total nilai inventaris    : Rp %.2f\n", totalValue);
}

void showLowStock(void) {
    int i;
    int found = 0;

    printf("\n========== PERINGATAN STOK MINIMUM ==========\n");

    for (i = 0; i < partCount; i++) {
        if (parts[i].stock <= parts[i].minimumStock) {
            if (!found) {
                printTableHeader();
            }

            printPart(&parts[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Tidak ada barang yang mencapai batas stok minimum.\n");
    }
}

/* ---------- Menu utama ---------- */

void showMenu(void) {
    printf("\n");
    printf("===============================================\n");
    printf("       SPARE PART MANAGEMENT SYSTEM\n");
    printf("===============================================\n");
    printf("1. Tambah Suku Cadang\n");
    printf("2. Tampilkan Semua Suku Cadang\n");
    printf("3. Cari Suku Cadang\n");
    printf("4. Urutkan Stok\n");
    printf("5. Barang Masuk\n");
    printf("6. Barang Keluar\n");
    printf("7. Edit Data Suku Cadang\n");
    printf("8. Hapus Data Suku Cadang\n");
    printf("9. Laporan Inventaris\n");
    printf("10. Peringatan Stok Minimum\n");
    printf("0. Keluar\n");
    printf("===============================================\n");
}

int main(void) {
    int choice;

    do {
        showMenu();
        choice = readInt("Pilih menu: ");

        switch (choice) {
            case 1:
                addPart();
                break;
            case 2:
                showAllParts();
                break;
            case 3:
                findPart();
                break;
            case 4:
                sortByStock();
                break;
            case 5:
                stockIn();
                break;
            case 6:
                stockOut();
                break;
            case 7:
                editPart();
                break;
            case 8:
                deletePart();
                break;
            case 9:
                inventoryReport();
                break;
            case 10:
                showLowStock();
                break;
            case 0:
                printf("\nTerima kasih telah menggunakan program.\n");
                break;
            default:
                printf("\nPilihan tidak tersedia. Silakan coba lagi.\n");
        }

    } while (choice != 0);

    return 0;
}
