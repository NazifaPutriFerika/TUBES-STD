#include "kurir.h"

void bacaTeks(string label, string &s) {
    // I.S. label terdefinisi, s sembarang
    // F.S. s berisi teks tidak kosong, atau kosong jika input berakhir
    s = "";
    while (s == "" && !cin.eof()) {
        cout << label << ": ";
        getline(cin, s);
    }
}

void bacaAngka(string label, double &x) {
    // I.S. label terdefinisi, x sembarang
    // F.S. x berisi angka >= 0, atau 0 jika input berakhir
    bool valid = false;
    x = 0;
    while (!valid && !cin.eof()) {
        cout << label << ": ";
        if (cin >> x && x >= 0) {
            valid = true;
        } else {
            x = 0;
            if (!cin.eof()) {
                cout << "Masukkan angka yang valid.\n";
                cin.clear();
            }
        }
        if (!cin.eof()) {
            cin.ignore(10000, '\n');
        }
    }
}

void menu(double &pilih) {
    // I.S. pilih sembarang
    // F.S. menu tercetak, pilih berisi pilihan pengguna
    cout << "\n========== DISTRIBUSI PAKET KURIR ==========\n"
         << " 1. Tambah kurir            2. Tambah paket\n"
         << " 3. Hapus kurir             4. Hapus paket\n"
         << " 5. Hapus relasi            6. Cari kurir\n"
         << " 7. Cek relasi              8. Kurir & paketnya\n"
         << " 9. Paket & kurirnya       10. Hitung paket/kurir\n"
         << "11. Lacak paket (cari)     12. Ubah status\n"
         << "13. Bersihkan diterima     14. Alihkan paket\n"
         << "15. Kurir terberat         16. Traversal BST\n"
         << "17. Statistik BST           0. Keluar\n";
    bacaAngka("Pilih", pilih);
}

void dataContoh(ListKurir &L, adrNode &root) {
    // I.S. L dan BST kosong
    // F.S. L dan BST terisi data contoh
    tambahKurir(L, {"K1", "Andi", "Bogor", 0});
    tambahKurir(L, {"K2", "Budi", "Bogor", 0});
    tambahKurir(L, {"K3", "Citra", "Depok", 0});
    tambahPaket(L, root, "K1", {"RS005", "Dina", "Jl. Melati 1", "diproses", 2.5});
    tambahPaket(L, root, "K1", {"RS002", "Eko", "Jl. Mawar 7", "diproses", 1});
    tambahPaket(L, root, "K2", {"RS008", "Fani", "Jl. Kenanga 3", "diproses", 4});
    tambahPaket(L, root, "K3", {"RS001", "Gilang", "Jl. Anggrek 9", "diproses", 3});
    tambahPaket(L, root, "K3", {"RS007", "Hana", "Jl. Dahlia 2", "diproses", 0.5});
}

void proses(int pilih, ListKurir &L, adrNode &root) {
    // I.S. pilih, L, BST terdefinisi
    // F.S. operasi sesuai pilih dijalankan
    string id, id2, resi;
    if (pilih == 1) {
        Kurir k;
        bacaTeks("ID kurir", k.id);
        bacaTeks("Nama", k.nama);
        bacaTeks("Wilayah", k.wilayah);
        k.jumlahDiterima = 0;
        tambahKurir(L, k);
    } else if (pilih == 2) {
        Paket p;
        bacaTeks("ID kurir", id);
        bacaTeks("Nomor resi (mis. RS010)", p.resi);
        bacaTeks("Penerima", p.penerima);
        bacaTeks("Alamat", p.alamat);
        bacaAngka("Berat (kg)", p.berat);
        p.status = "diproses";
        tambahPaket(L, root, id, p);
    } else if (pilih == 3) {
        bacaTeks("ID kurir", id);
        hapusKurir(L, root, id);
    } else if (pilih == 4) {
        bacaTeks("Nomor resi", resi);
        hapusPaket(root, resi);
    } else if (pilih == 5) {
        bacaTeks("ID kurir", id);
        bacaTeks("Nomor resi", resi);
        hapusRelasi(L, root, id, resi);
    } else if (pilih == 6) {
        bacaTeks("ID kurir", id);
        adrKurir k = findKurir(L, id);
        if (k != NULL) {
            tampilKurir(k);
        } else {
            cout << "Kurir tidak ditemukan.\n";
        }
    } else if (pilih == 7) {
        bacaTeks("ID kurir", id);
        bacaTeks("Nomor resi", resi);
        if (berelasi(L, id, resi)) {
            cout << "Ya, berelasi.\n";
        } else {
            cout << "Tidak berelasi.\n";
        }
    } else if (pilih == 8) {
        tampilKurirDanPaket(L);
    } else if (pilih == 9) {
        tampilPaketDanKurir(L);
    } else if (pilih == 10) {
        bacaTeks("ID kurir", id);
        adrKurir k = findKurir(L, id);
        if (k != NULL) {
            cout << "Jumlah paket: " << jumlahPaket(k) << "\n";
        } else {
            cout << "Kurir tidak ditemukan.\n";
        }
        bacaTeks("Nomor resi", resi);
        cout << "Jumlah kurir paket: " << jumlahKurirPaket(root, resi) << "\n";
    } else if (pilih == 11) {
        bacaTeks("Nomor resi", resi);
        lacakPaket(root, resi);
    } else if (pilih == 12) {
        bacaTeks("Nomor resi", resi);
        ubahStatus(root, resi);
    } else if (pilih == 13) {
        hapusPaketDiterima(L, root);
    } else if (pilih == 14) {
        bacaTeks("ID kurir berhalangan", id);
        bacaTeks("ID kurir pengganti", id2);
        alihkanPaket(L, root, id, id2);
    } else if (pilih == 15) {
        tampilKurirTerberat(L);
    } else if (pilih == 16) {
        cout << "In-order  : ";
        inOrder(root);
        cout << "\nPre-order : ";
        preOrder(root);
        cout << "\nPost-order: ";
        postOrder(root);
        cout << "\n";
    } else if (pilih == 17) {
        if (root == NULL) {
            cout << "BST kosong.\n";
        } else {
            cout << "Minimum    : " << minNode(root)->resi << "\n"
                 << "Maksimum   : " << maxNode(root)->resi << "\n"
                 << "Tinggi     : " << tinggi(root) << "\n"
                 << "Jumlah node: " << jumlahNode(root) << "\n";
        }
    } else if (pilih != 0) {
        cout << "Pilihan tidak tersedia.\n";
    }
}

int main() {
    ListKurir L;
    adrNode root;
    double pilih;

    createListKurir(L);
    createTree(root);
    dataContoh(L, root);

    menu(pilih);
    while (pilih != 0) {
        if (pilih >= 1 && pilih <= 17 && pilih == (int) pilih) {
            proses((int) pilih, L, root);
        } else {
            cout << "Pilihan tidak tersedia.\n";
        }
        menu(pilih);
    }
    cout << "Selesai.\n";
    return 0;
}
