#include <stdio.h>
#include <string.h>

#define MAKS_PENGGUNA 50
#define MAKS_TUJUAN 20
#define MAKS_PENERBANGAN 50
#define MAKS_KURSI 40
#define MAKS_TIKET_PER_PEMESANAN 10
#define MAKS_TRANSAKSI 200
#define MAKS_PENUMPANG (MAKS_TRANSAKSI * MAKS_TIKET_PER_PEMESANAN)
#define TEKS 100
#define TEKS_PENDEK 50

char namaPengguna[MAKS_PENGGUNA][TEKS], idPengguna[MAKS_PENGGUNA][TEKS_PENDEK];
char kataSandiPengguna[MAKS_PENGGUNA][TEKS_PENDEK], kontakPengguna[MAKS_PENGGUNA][TEKS];
int percobaanMasukGagal[MAKS_PENGGUNA], penggunaDiblokir[MAKS_PENGGUNA], jumlahPengguna = 0;

char daftarTujuan[MAKS_TUJUAN][TEKS];
int jumlahTujuan = 0;

char idPenerbangan[MAKS_PENERBANGAN][TEKS_PENDEK], tanggalPenerbangan[MAKS_PENERBANGAN][TEKS_PENDEK];
char waktuPenerbangan[MAKS_PENERBANGAN][TEKS_PENDEK];
int indeksTujuan[MAKS_PENERBANGAN], kapasitasPenerbangan[MAKS_PENERBANGAN];
int kursiTerpesan[MAKS_PENERBANGAN][MAKS_KURSI];
double hargaPenerbangan[MAKS_PENERBANGAN];
int jumlahPenerbangan = 0;

int penggunaPenumpang[MAKS_PENUMPANG], penerbanganPenumpang[MAKS_PENUMPANG];
int kursiPenumpang[MAKS_PENUMPANG], transaksiPenumpang[MAKS_PENUMPANG];
char namaPenumpang[MAKS_PENUMPANG][TEKS];
double hargaPenumpang[MAKS_PENUMPANG];
int jumlahPenumpang = 0;
int penggunaTransaksi[MAKS_TRANSAKSI], penerbanganTransaksi[MAKS_TRANSAKSI];
int penumpangAwalTransaksi[MAKS_TRANSAKSI], jumlahTiketTransaksi[MAKS_TRANSAKSI];
double totalTransaksi[MAKS_TRANSAKSI];
int jumlahTransaksi = 0;
int masukanBerakhir = 0;

char namaAdmin[] = "admin", kataSandiAdmin[] = "admin123";
int percobaanAdminGagal = 0, adminDiblokir = 0;

void bacaBaris(char teks[], int ukuran) {
    int karakter;
    if (fgets(teks, ukuran, stdin) == NULL) {
        teks[0] = '\0';
        masukanBerakhir = 1;
        return;
    }
    if (strchr(teks, '\n') == NULL) {
        while ((karakter = getchar()) != '\n' && karakter != EOF) { }
    } else {
        teks[strcspn(teks, "\n")] = '\0';
    }
}

int bacaBilangan(char pesan[]) {
    char baris[TEKS], tambahan;
    int nilai;
    printf("%s", pesan);
    bacaBaris(baris, TEKS);
    if (sscanf(baris, "%d %c", &nilai, &tambahan) != 1) return -9999;
    return nilai;
}

double bacaDesimal(char pesan[]) {
    char baris[TEKS], tambahan;
    double nilai;
    printf("%s", pesan);
    bacaBaris(baris, TEKS);
    if (sscanf(baris, "%lf %c", &nilai, &tambahan) != 1) return -1.0;
    return nilai;
}

int kosong(char teks[]) {
    int i;
    for (i = 0; teks[i] != '\0'; i++) if (teks[i] != ' ' && teks[i] != '\t') return 0;
    return 1;
}

int cariPengguna(char id[]) {
    int i;
    for (i = 0; i < jumlahPengguna; i++) if (strcmp(idPengguna[i], id) == 0) return i;
    return -1;
}

int cariPenerbangan(char id[]) {
    int i;
    for (i = 0; i < jumlahPenerbangan; i++) if (strcmp(idPenerbangan[i], id) == 0) return i;
    return -1;
}

int kursiTersedia(int penerbangan) {
    int i, jumlah = 0;
    for (i = 0; i < kapasitasPenerbangan[penerbangan]; i++) if (!kursiTerpesan[penerbangan][i]) jumlah++;
    return jumlah;
}

void daftarPengguna(void) {
    char nama[TEKS], id[TEKS_PENDEK], kataSandi[TEKS_PENDEK], kontak[TEKS];
    int i;
    if (jumlahPengguna >= MAKS_PENGGUNA) { printf("Kapasitas pengguna sudah penuh.\n"); return; }
    printf("Nama lengkap: "); bacaBaris(nama, TEKS);
    printf("Nama pengguna: "); bacaBaris(id, TEKS_PENDEK);
    printf("Kata sandi: "); bacaBaris(kataSandi, TEKS_PENDEK);
    printf("Informasi kontak: "); bacaBaris(kontak, TEKS);
    if (kosong(nama) || kosong(id) || kosong(kataSandi) || kosong(kontak)) {
        printf("Semua kolom wajib diisi.\n"); return;
    }
    if (strcmp(id, namaAdmin) == 0 || cariPengguna(id) >= 0) {
        printf("Nama pengguna tersebut sudah digunakan.\n"); return;
    }
    i = jumlahPengguna++;
    strcpy(namaPengguna[i], nama); strcpy(idPengguna[i], id);
    strcpy(kataSandiPengguna[i], kataSandi); strcpy(kontakPengguna[i], kontak);
    percobaanMasukGagal[i] = 0; penggunaDiblokir[i] = 0;
    printf("Pendaftaran berhasil. Anda dapat masuk sekarang.\n");
}

/* Mengembalikan 1 untuk admin, 0 untuk pengguna, dan -1 jika proses masuk gagal. */
int masuk(int *indeksPenggunaMasuk) {
    char id[TEKS_PENDEK], kataSandi[TEKS_PENDEK];
    int indeks;
    *indeksPenggunaMasuk = -1;
    printf("Nama pengguna: "); bacaBaris(id, TEKS_PENDEK);
    printf("Kata sandi: "); bacaBaris(kataSandi, TEKS_PENDEK);
    if (strcmp(id, namaAdmin) == 0) {
        if (adminDiblokir) { printf("Akun admin ini diblokir selama sesi ini.\n"); return -1; }
        if (strcmp(kataSandi, kataSandiAdmin) == 0) { percobaanAdminGagal = 0; return 1; }
        percobaanAdminGagal++;
        printf("Kata sandi salah (%d dari 3).\n", percobaanAdminGagal);
        if (percobaanAdminGagal >= 3) { adminDiblokir = 1; printf("Akun admin diblokir selama sesi ini.\n"); }
        return -1;
    }
    indeks = cariPengguna(id);
    if (indeks < 0) { printf("Nama pengguna tidak ditemukan.\n"); return -1; }
    if (penggunaDiblokir[indeks]) { printf("Akun ini diblokir selama sesi ini.\n"); return -1; }
    if (strcmp(kataSandi, kataSandiPengguna[indeks]) == 0) {
        percobaanMasukGagal[indeks] = 0; *indeksPenggunaMasuk = indeks; return 0;
    }
    percobaanMasukGagal[indeks]++;
    printf("Kata sandi salah (%d dari 3).\n", percobaanMasukGagal[indeks]);
    if (percobaanMasukGagal[indeks] >= 3) { penggunaDiblokir[indeks] = 1; printf("Akun diblokir selama sesi ini.\n"); }
    return -1;
}

void tampilkanPenerbangan(int hanyaTersedia) {
    int i;
    printf("\n%-12s %-22s %-12s %-8s %-12s %s\n", "ID Penerbangan", "Tujuan", "Tanggal", "Waktu", "Harga", "Kursi");
    for (i = 0; i < jumlahPenerbangan; i++) {
        int tersedia = kursiTersedia(i);
        if (!hanyaTersedia || tersedia > 0)
            printf("%-12s %-22s %-12s %-8s %.2f       %d/%d\n", idPenerbangan[i],
                   daftarTujuan[indeksTujuan[i]], tanggalPenerbangan[i], waktuPenerbangan[i], hargaPenerbangan[i], tersedia, kapasitasPenerbangan[i]);
    }
    if (jumlahPenerbangan == 0) printf("Belum ada penerbangan yang ditambahkan.\n");
}

void tampilkanTujuan(void) {
    int i;
    if (jumlahTujuan == 0) { printf("Belum ada tujuan yang ditambahkan.\n"); return; }
    for (i = 0; i < jumlahTujuan; i++) printf("%d. %s\n", i + 1, daftarTujuan[i]);
}

void kelolaTujuan(void) {
    int pilihan, i, digunakan, tujuan;
    char nilai[TEKS];
    do {
        printf("\nKELOLA TUJUAN: 1 Tampilkan  2 Tambah  3 Ubah  4 Hapus  5 Kembali\n");
        pilihan = bacaBilangan("Pilihan: ");
        if (pilihan == 1) tampilkanTujuan();
        else if (pilihan == 2) {
            if (jumlahTujuan >= MAKS_TUJUAN) { printf("Kapasitas tujuan sudah penuh.\n"); continue; }
            printf("Nama tujuan: "); bacaBaris(nilai, TEKS);
            if (kosong(nilai)) printf("Nama tidak boleh kosong.\n");
            else { strcpy(daftarTujuan[jumlahTujuan++], nilai); printf("Tujuan berhasil ditambahkan.\n"); }
        } else if (pilihan == 3 || pilihan == 4) {
            tampilkanTujuan();
            tujuan = bacaBilangan("Nomor tujuan: ") - 1;
            if (tujuan < 0 || tujuan >= jumlahTujuan) { printf("Tujuan tidak valid.\n"); continue; }
            if (pilihan == 3) {
                printf("Nama tujuan baru: "); bacaBaris(nilai, TEKS);
                if (kosong(nilai)) printf("Nama tidak boleh kosong.\n");
                else { strcpy(daftarTujuan[tujuan], nilai); printf("Tujuan berhasil diubah.\n"); }
            } else {
                digunakan = 0;
                for (i = 0; i < jumlahPenerbangan; i++) if (indeksTujuan[i] == tujuan) digunakan = 1;
                if (digunakan) printf("Tidak dapat menghapus: tujuan ini masih digunakan oleh penerbangan.\n");
                else {
                    for (i = tujuan; i < jumlahTujuan - 1; i++) strcpy(daftarTujuan[i], daftarTujuan[i + 1]);
                    jumlahTujuan--;
                    for (i = 0; i < jumlahPenerbangan; i++) if (indeksTujuan[i] > tujuan) indeksTujuan[i]--;
                    printf("Tujuan berhasil dihapus.\n");
                }
            }
        } else if (pilihan != 5) printf("Pilihan tidak valid.\n");
    } while (pilihan != 5 && !masukanBerakhir);
}

void tambahPenerbangan(void) {
    char id[TEKS_PENDEK], tanggal[TEKS_PENDEK], waktu[TEKS_PENDEK];
    int tujuan, kapasitas, i;
    double harga;
    if (jumlahPenerbangan >= MAKS_PENERBANGAN) { printf("Kapasitas penerbangan sudah penuh.\n"); return; }
    if (jumlahTujuan == 0) { printf("Tambahkan tujuan sebelum membuat penerbangan.\n"); return; }
    printf("ID penerbangan: "); bacaBaris(id, TEKS_PENDEK);
    if (kosong(id) || cariPenerbangan(id) >= 0) { printf("ID penerbangan kosong atau sudah digunakan.\n"); return; }
    tampilkanTujuan(); tujuan = bacaBilangan("Nomor tujuan: ") - 1;
    if (tujuan < 0 || tujuan >= jumlahTujuan) { printf("Tujuan tidak valid.\n"); return; }
    printf("Tanggal keberangkatan (contoh 2026-12-01): "); bacaBaris(tanggal, TEKS_PENDEK);
    printf("Waktu keberangkatan (contoh 14:30): "); bacaBaris(waktu, TEKS_PENDEK);
    harga = bacaDesimal("Harga tiket: ");
    kapasitas = bacaBilangan("Kapasitas kursi (1-40): ");
    if (kosong(tanggal) || kosong(waktu) || harga < 0 || kapasitas < 1 || kapasitas > MAKS_KURSI) {
        printf("Tanggal, waktu, harga, atau kapasitas tidak valid.\n"); return;
    }
    i = jumlahPenerbangan++;
    strcpy(idPenerbangan[i], id); strcpy(tanggalPenerbangan[i], tanggal); strcpy(waktuPenerbangan[i], waktu);
    indeksTujuan[i] = tujuan; hargaPenerbangan[i] = harga; kapasitasPenerbangan[i] = kapasitas;
    printf("Penerbangan berhasil ditambahkan.\n");
}

void kelolaJadwal(void) {
    int pilihan, penerbangan, tujuan, i, j, adaTiket;
    char id[TEKS_PENDEK], nilai[TEKS_PENDEK];
    do {
        printf("\nKELOLA JADWAL: 1 Tampilkan  2 Tambah  3 Ubah  4 Hapus  5 Kembali\n");
        pilihan = bacaBilangan("Pilihan: ");
        if (pilihan == 1) tampilkanPenerbangan(0);
        else if (pilihan == 2) tambahPenerbangan();
        else if (pilihan == 3 || pilihan == 4) {
            tampilkanPenerbangan(0); printf("ID penerbangan: "); bacaBaris(id, TEKS_PENDEK); penerbangan = cariPenerbangan(id);
            if (penerbangan < 0) { printf("ID penerbangan tidak ditemukan.\n"); continue; }
            if (pilihan == 3) {
                printf("Ubah jadwal: 1 Tujuan  2 Tanggal  3 Waktu  4 Kapasitas kursi\n");
                j = bacaBilangan("Pilihan: ");
                if (j == 1) {
                    tampilkanTujuan(); tujuan = bacaBilangan("Nomor tujuan: ") - 1;
                    if (tujuan < 0 || tujuan >= jumlahTujuan) printf("Tujuan tidak valid.\n");
                    else indeksTujuan[penerbangan] = tujuan;
                } else if (j == 2 || j == 3) {
                    printf(j == 2 ? "Tanggal baru: " : "Waktu baru: "); bacaBaris(nilai, TEKS_PENDEK);
                    if (kosong(nilai)) printf("Nilai tidak boleh kosong.\n");
                    else if (j == 2) strcpy(tanggalPenerbangan[penerbangan], nilai); else strcpy(waktuPenerbangan[penerbangan], nilai);
                } else if (j == 4) {
                    i = bacaBilangan("Kapasitas baru: ");
                    if (i < 1 || i > MAKS_KURSI || i < kapasitasPenerbangan[penerbangan] - kursiTersedia(penerbangan)) printf("Kapasitas harus mencakup kursi terpesan dan bernilai 1-40.\n");
                    else kapasitasPenerbangan[penerbangan] = i;
                } else printf("Operasi tidak valid.\n");
            } else {
                adaTiket = 0;
                for (i = 0; i < jumlahPenumpang; i++) if (penerbanganPenumpang[i] == penerbangan) adaTiket = 1;
                if (adaTiket) { printf("Tidak dapat menghapus: penerbangan ini sudah memiliki pemesanan.\n"); continue; }
                for (i = penerbangan; i < jumlahPenerbangan - 1; i++) {
                    strcpy(idPenerbangan[i], idPenerbangan[i + 1]); strcpy(tanggalPenerbangan[i], tanggalPenerbangan[i + 1]);
                    strcpy(waktuPenerbangan[i], waktuPenerbangan[i + 1]); indeksTujuan[i] = indeksTujuan[i + 1];
                    kapasitasPenerbangan[i] = kapasitasPenerbangan[i + 1]; hargaPenerbangan[i] = hargaPenerbangan[i + 1];
                    for (j = 0; j < MAKS_KURSI; j++) kursiTerpesan[i][j] = kursiTerpesan[i + 1][j];
                }
                jumlahPenerbangan--;
                for (i = 0; i < jumlahPenumpang; i++) if (penerbanganPenumpang[i] > penerbangan) penerbanganPenumpang[i]--;
                for (i = 0; i < jumlahTransaksi; i++) if (penerbanganTransaksi[i] > penerbangan) penerbanganTransaksi[i]--;
                else if (penerbanganTransaksi[i] == penerbangan) penerbanganTransaksi[i] = -1;
                printf("Penerbangan berhasil dihapus. Data tiket yang sudah ada tetap disimpan.\n");
            }
        } else if (pilihan != 5) printf("Pilihan tidak valid.\n");
    } while (pilihan != 5 && !masukanBerakhir);
}

void kelolaHarga(void) {
    char id[TEKS_PENDEK];
    int penerbangan;
    double harga;
    tampilkanPenerbangan(0);
    printf("Masukkan ID penerbangan untuk mengubah harga (kosongkan untuk kembali): "); bacaBaris(id, TEKS_PENDEK);
    if (kosong(id)) return;
    penerbangan = cariPenerbangan(id);
    if (penerbangan < 0) { printf("ID penerbangan tidak ditemukan.\n"); return; }
    harga = bacaDesimal("Harga tiket baru: ");
    if (harga < 0) printf("Harga harus nol atau lebih.\n");
    else { hargaPenerbangan[penerbangan] = harga; printf("Harga tiket berhasil diubah.\n"); }
}

void tampilkanPetaKursi(int penerbangan) {
    int i;
    printf("Kursi (O tersedia, X terpesan):\n");
    for (i = 0; i < kapasitasPenerbangan[penerbangan]; i++) {
        printf("%2d:%c  ", i + 1, kursiTerpesan[penerbangan][i] ? 'X' : 'O');
        if ((i + 1) % 5 == 0) printf("\n");
    }
    printf("\n");
}

void cetakTiket(int penumpang) {
    int penerbangan = penerbanganPenumpang[penumpang], transaksi = transaksiPenumpang[penumpang];
    printf("\n=== Sistem Pemesanan Tiket Pesawat ===\nTransaksi: %03d\nPenumpang: %s\n", transaksi + 1, namaPenumpang[penumpang]);
    printf("Penerbangan: %s\n", idPenerbangan[penerbangan]);
    printf("Tujuan: %s\nTanggal: %s  Waktu: %s\nKursi: %d\nHarga: %.2f\n",
           daftarTujuan[indeksTujuan[penerbangan]], tanggalPenerbangan[penerbangan], waktuPenerbangan[penerbangan],
           kursiPenumpang[penumpang], hargaPenumpang[penumpang]);
}

void pesanTiket(int pengguna) {
    char id[TEKS_PENDEK], namaPenumpangSementara[MAKS_TIKET_PER_PEMESANAN][TEKS];
    int penerbangan, jumlah, terpilih[MAKS_TIKET_PER_PEMESANAN], i, j, valid, konfirmasi, awal, transaksi;
    double total;
    if (jumlahPenerbangan == 0) { printf("Tidak ada penerbangan yang tersedia.\n"); return; }
    tampilkanPenerbangan(1);
    printf("ID penerbangan: "); bacaBaris(id, TEKS_PENDEK); penerbangan = cariPenerbangan(id);
    if (penerbangan < 0 || kursiTersedia(penerbangan) == 0) { printf("Penerbangan tidak valid atau kursi sudah habis.\n"); return; }
    jumlah = bacaBilangan("Jumlah tiket (1-10): ");
    if (jumlah < 1 || jumlah > MAKS_TIKET_PER_PEMESANAN || jumlah > kursiTersedia(penerbangan)) {
        printf("Jumlah tiket tidak valid atau kursi tersedia tidak mencukupi.\n"); return;
    }
    if (jumlahTransaksi >= MAKS_TRANSAKSI || jumlahPenumpang + jumlah > MAKS_PENUMPANG) {
        printf("Kapasitas transaksi atau penumpang sudah penuh.\n"); return;
    }
    tampilkanPetaKursi(penerbangan);
    do {
        valid = 1;
        for (i = 0; i < jumlah; i++) {
            terpilih[i] = bacaBilangan("Pilih nomor kursi: ");
            if (terpilih[i] < 1 || terpilih[i] > kapasitasPenerbangan[penerbangan] || kursiTerpesan[penerbangan][terpilih[i] - 1]) valid = 0;
            for (j = 0; j < i; j++) if (terpilih[j] == terpilih[i]) valid = 0;
        }
        if (!valid) { printf("Ada kursi yang tidak valid, sudah dipesan, atau dipilih berulang. Pilih ulang semua kursi.\n"); tampilkanPetaKursi(penerbangan); }
    } while (!valid && !masukanBerakhir);
    if (masukanBerakhir) return;
    for (i = 0; i < jumlah; i++) {
        printf("Nama penumpang %d: ", i + 1); bacaBaris(namaPenumpangSementara[i], TEKS);
        if (kosong(namaPenumpangSementara[i])) { printf("Nama penumpang tidak boleh kosong. Pemesanan dibatalkan.\n"); return; }
    }
    total = hargaPenerbangan[penerbangan] * jumlah;
    printf("\nRingkasan pemesanan\nTujuan: %s\nPenerbangan: %s\nKeberangkatan: %s %s\nJumlah tiket: %d\n",
           daftarTujuan[indeksTujuan[penerbangan]], idPenerbangan[penerbangan], tanggalPenerbangan[penerbangan], waktuPenerbangan[penerbangan], jumlah);
    printf("Kursi: "); for (i = 0; i < jumlah; i++) printf("%d%s", terpilih[i], i + 1 == jumlah ? "\n" : ", ");
    printf("Harga per penumpang: %.2f\nTotal biaya: %.2f\n", hargaPenerbangan[penerbangan], total);
    konfirmasi = bacaBilangan("Konfirmasi pemesanan? (1 ya, 0 batal): ");
    if (konfirmasi != 1) { printf("Pemesanan dibatalkan; tidak ada kursi yang dipesan.\n"); return; }
    transaksi = jumlahTransaksi++;
    penggunaTransaksi[transaksi] = pengguna; penerbanganTransaksi[transaksi] = penerbangan;
    penumpangAwalTransaksi[transaksi] = jumlahPenumpang; jumlahTiketTransaksi[transaksi] = jumlah; totalTransaksi[transaksi] = total;
    awal = jumlahPenumpang;
    for (i = 0; i < jumlah; i++) {
        int p = jumlahPenumpang++;
        kursiTerpesan[penerbangan][terpilih[i] - 1] = 1;
        penggunaPenumpang[p] = pengguna; penerbanganPenumpang[p] = penerbangan; kursiPenumpang[p] = terpilih[i];
        transaksiPenumpang[p] = transaksi; hargaPenumpang[p] = hargaPenerbangan[penerbangan]; strcpy(namaPenumpang[p], namaPenumpangSementara[i]);
    }
    printf("Pemesanan berhasil. Transaksi %03d selesai.\n", transaksi + 1);
    for (i = awal; i < jumlahPenumpang; i++) cetakTiket(i);
}

void menuAdmin(void) {
    int pilihan;
    do {
        printf("\nMENU ADMIN\n1 Jumlah penumpang\n2 Kelola tujuan\n3 Kelola jadwal\n4 Kelola harga tiket\n5 Tampilkan penerbangan\n6 Keluar\n");
        pilihan = bacaBilangan("Pilihan: ");
        if (pilihan == 1) printf("Jumlah penumpang yang berhasil memesan: %d\n", jumlahPenumpang);
        else if (pilihan == 2) kelolaTujuan();
        else if (pilihan == 3) kelolaJadwal();
        else if (pilihan == 4) kelolaHarga();
        else if (pilihan == 5) tampilkanPenerbangan(0);
        else if (pilihan != 6) printf("Pilihan tidak valid.\n");
    } while (pilihan != 6 && !masukanBerakhir);
}

void menuPengguna(int pengguna) {
    int pilihan;
    do {
        printf("\nMENU PENGGUNA\n1 Pesan tiket\n2 Tampilkan penerbangan tersedia\n3 Keluar\n");
        pilihan = bacaBilangan("Pilihan: ");
        if (pilihan == 1) pesanTiket(pengguna);
        else if (pilihan == 2) tampilkanPenerbangan(1);
        else if (pilihan != 3) printf("Pilihan tidak valid.\n");
    } while (pilihan != 3 && !masukanBerakhir);
}

int main(void) {
    int pilihan, peran, pengguna;
    printf("========================================\n SISTEM PEMESANAN TIKET PESAWAT\n========================================\n");
    do {
        printf("\nMENU UTAMA\n1 Masuk\n2 Daftar\n3 Keluar\n");
        pilihan = bacaBilangan("Pilihan: ");
        if (pilihan == 1) {
            peran = masuk(&pengguna);
            if (peran == 1) menuAdmin();
            else if (peran == 0) menuPengguna(pengguna);
        } else if (pilihan == 2) daftarPengguna();
        else if (pilihan != 3) printf("Pilihan tidak valid.\n");
    } while (pilihan != 3 && !masukanBerakhir);
    printf("Sampai jumpa. Data sesi telah dihapus.\n");
    return 0;
}
