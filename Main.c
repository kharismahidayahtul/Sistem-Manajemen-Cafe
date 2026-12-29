#include <stdio.h>
#include <string.h>

// struct untuk menyimpan data menu
typedef struct {
    int id;
    char nama[30];
    int harga;
    int stok;
} Menu;

// struct untuk menyimpan data transaksi
typedef struct {
    int noTransaksi;
    char pelanggan[30];
    int idMenu;
    int jumlah;
    int total;
} Transaksi;

// variabel global
Menu daftarMenu[20];
Transaksi riwayat[50];
int jmlMenu = 5;
int jmlTransaksi = 0;

// deklarasi fungsi
void tampilMenu();
void tambahMenu();
void buatPesanan();
void tampilRiwayat();
int cariMenu(int id);

// Fungsi tampilkan menu 
void tampilMenu() {
    printf("\n===== DAFTAR MENU =====\n");
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Nama", "Harga", "Stok");
    printf("-----------------------------------------------\n");
    
    // Menggunakan pointer untuk iterasi
    Menu *ptr = daftarMenu;
    for(int i = 0; i < jmlMenu; i++) {
        printf("%-5d %-20s Rp %-8d %-10d\n", 
               ptr->id, ptr->nama, ptr->harga, ptr->stok);
        ptr++;
    }
    printf("-----------------------------------------------\n");
}

// Fungsi tambah menu
void tambahMenu() {
    if(jmlMenu >= 20) {
        printf("\nMenu penuh!\n");
        return;
    }
    
    Menu baru;
    printf("\n=== TAMBAH MENU ===\n");
    
    baru.id = jmlMenu + 1;
    printf("Nama: ");
    fgets(baru.nama, sizeof(baru.nama), stdin);
    baru.nama[strcspn(baru.nama, "\n")] = 0;
    
    printf("Harga: ");
    scanf("%d", &baru.harga);
    printf("Stok: ");
    scanf("%d", &baru.stok);
    
    daftarMenu[jmlMenu] = baru;
    jmlMenu++;
    printf("\nMenu berhasil ditambahkan!\n");
}

// Fungsi buat pesanan
void buatPesanan() {
    Transaksi trans;
    int idMenu, jumlah;
    
    printf("\n=== BUAT PESANAN ===\n");
    printf("Nama Pelanggan: ");
    fgets(trans.pelanggan, sizeof(trans.pelanggan), stdin);
    trans.pelanggan[strcspn(trans.pelanggan, "\n")] = 0;
    
    tampilMenu();
    
    printf("\nID Menu: ");
    scanf("%d", &idMenu);
    printf("Jumlah: ");
    scanf("%d", &jumlah);
    
    int idx = cariMenu(idMenu);
    
    if(idx == -1) {
        printf("\nMenu tidak ditemukan!\n");
        return;
    }
    
    if(jumlah > daftarMenu[idx].stok) {
        printf("\nStok tidak cukup! Tersedia: %d\n", daftarMenu[idx].stok);
        return;
    }
    
    // Simpan transaksi
    trans.noTransaksi = jmlTransaksi + 1;
    trans.idMenu = idMenu;
    trans.jumlah = jumlah;
    trans.total = daftarMenu[idx].harga * jumlah;
    
    riwayat[jmlTransaksi] = trans;
    jmlTransaksi++;
    
    // Update stok
    daftarMenu[idx].stok -= jumlah;
    
    // Tampilkan nota
    printf("\n========== NOTA ==========\n");
    printf("No. Transaksi: %d\n", trans.noTransaksi);
    printf("Pelanggan: %s\n", trans.pelanggan);
    printf("Menu: %s\n", daftarMenu[idx].nama);
    printf("Jumlah: %d\n", trans.jumlah);
    printf("Total: Rp %d\n", trans.total);
    printf("==========================\n");
    printf("\nPesanan berhasil!\n");
}

// Fungsi tampilkan riwayat
void tampilRiwayat() {
    if(jmlTransaksi == 0) {
        printf("\nBelum ada transaksi.\n");
        return;
    }
    
    printf("\n===== RIWAYAT TRANSAKSI =====\n");
    int totalPendapatan = 0;
    
    for(int i = 0; i < jmlTransaksi; i++) {
        printf("\nTransaksi #%d\n", riwayat[i].noTransaksi);
        printf("Pelanggan: %s\n", riwayat[i].pelanggan);
        printf("Total: Rp %d\n", riwayat[i].total);
        totalPendapatan += riwayat[i].total;
    }
    
    printf("\n=============================\n");
    printf("Total Transaksi: %d\n", jmlTransaksi);
    printf("Total Pendapatan: Rp %d\n", totalPendapatan);
    printf("=============================\n");
}

// Fungsi cari menu berdasarkan ID
int cariMenu(int id) {
    for(int i = 0; i < jmlMenu; i++) {
        if(daftarMenu[i].id == id) {
            return i;
        }
    }
    return -1;
}

// fungsi utama
int main() {
    // tipe data
    int pilih;
    
    // inisialisasi menu awal
    daftarMenu[0] = (Menu){1, "Nasi Goreng", 15000, 10};
    daftarMenu[1] = (Menu){2, "Mie Goreng", 12000, 15};
    daftarMenu[2] = (Menu){3, "Es Teh", 5000, 20};
    daftarMenu[3] = (Menu){4, "Kopi", 8000, 12};
    daftarMenu[4] = (Menu){5, "Jus Jeruk", 10000, 8};
    
    // looping
    do {
        printf("\n========== SISTEM MANAJEMEN CAFE ==========\n");
        printf("1. Tampilkan Menu\n");
        printf("2. Tambah Menu\n");
        printf("3. Buat Pesanan\n");
        printf("4. Riwayat Transaksi\n");
        printf("0. Keluar\n");
        printf("=============================================\n");
        
        // input/output
        printf("Pilih: ");
        scanf("%d", &pilih);
        getchar();
        
        // conditional
        switch(pilih) {
            case 1:
                tampilMenu();
                break;
            case 2:
                tambahMenu();
                break;
            case 3:
                buatPesanan();
                break;
            case 4:
                tampilRiwayat();
                break;
            case 0:
                printf("\nTerima kasih!\n");
                break;
            default:
                printf("\nPilihan tidak valid!\n");
        }
        
        if(pilih != 0) {
            printf("\nTekan Enter...");
            getchar();
        }
        
    } while(pilih != 0);
    
    return 0;
}