#include "kurir.h"

// ===================== ADT MLL =====================
void createListKurir(ListKurir &L) {
    // I.S. L sembarang
    // F.S. L menjadi list kurir kosong
    L.first = NULL;
}

void alokasiKurir(Kurir x, adrKurir &p) {
    // I.S. data x terdefinisi
    // F.S. p menunjuk elemen baru berisi x, list paketnya kosong
    p = new ElmKurir;
    p->info = x;
    createListPaket(p->paket);
    p->next = NULL;
}

void insertLastKurir(ListKurir &L, adrKurir p) {
    // I.S. L terdefinisi, p elemen baru
    // F.S. p menjadi elemen terakhir L
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrKurir q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

void deleteFirstKurir(ListKurir &L, adrKurir &p) {
    // I.S. L terdefinisi, mungkin kosong
    // F.S. p berisi elemen pertama yang dilepas, NULL jika L kosong
    p = L.first;
    if (p != NULL) {
        L.first = p->next;
        p->next = NULL;
    }
}

void deleteAfterKurir(adrKurir prec, adrKurir &p) {
    // I.S. prec elemen list
    // F.S. p berisi elemen setelah prec yang dilepas, NULL jika tidak ada
    p = prec->next;
    if (p != NULL) {
        prec->next = p->next;
        p->next = NULL;
    }
}

adrKurir findKurir(ListKurir L, string id) {
    // I.S. L terdefinisi, id terdefinisi
    // F.S. mengembalikan alamat kurir ber-ID id, NULL jika tidak ada
    adrKurir p = L.first;
    while (p != NULL && p->info.id != id) {
        p = p->next;
    }
    return p;
}

void createListPaket(ListPaket &L) {
    // I.S. L sembarang
    // F.S. L menjadi list paket kosong
    L.first = NULL;
}

void alokasiPaket(Paket x, adrPaket &p) {
    // I.S. data x terdefinisi
    // F.S. p menunjuk elemen baru berisi x
    p = new ElmPaket;
    p->info = x;
    p->next = NULL;
}

void insertFirstPaket(ListPaket &L, adrPaket p) {
    // I.S. L terdefinisi, p elemen baru
    // F.S. p menjadi elemen pertama L
    p->next = L.first;
    L.first = p;
}

void deleteFirstPaket(ListPaket &L, adrPaket &p) {
    // I.S. L terdefinisi, mungkin kosong
    // F.S. p berisi elemen pertama yang dilepas, NULL jika L kosong
    p = L.first;
    if (p != NULL) {
        L.first = p->next;
        p->next = NULL;
    }
}

void deleteAfterPaket(adrPaket prec, adrPaket &p) {
    // I.S. prec elemen list
    // F.S. p berisi elemen setelah prec yang dilepas, NULL jika tidak ada
    p = prec->next;
    if (p != NULL) {
        prec->next = p->next;
        p->next = NULL;
    }
}

adrPaket findPaket(ListPaket L, string resi) {
    // I.S. L dan resi terdefinisi
    // F.S. mengembalikan alamat paket ber-resi tersebut, NULL jika tidak ada
    adrPaket p = L.first;
    while (p != NULL && p->info.resi != resi) {
        p = p->next;
    }
    return p;
}

// ===================== ADT BST =====================
void createTree(adrNode &root) {
    // I.S. root sembarang
    // F.S. root = NULL (BST kosong)
    root = NULL;
}

void insertNode(adrNode &root, string resi, adrKurir k, adrPaket p) {
    // I.S. BST terdefinisi, resi, k, p terdefinisi
    // F.S. node baru ditambahkan jika resi belum ada
    if (root == NULL) {
        root = new Node;
        root->resi = resi;
        root->kurir = k;
        root->paket = p;
        root->left = NULL;
        root->right = NULL;
    } else if (resi < root->resi) {
        insertNode(root->left, resi, k, p);
    } else if (resi > root->resi) {
        insertNode(root->right, resi, k, p);
    }
}

adrNode searchNode(adrNode root, string resi) {
    // I.S. BST dan resi terdefinisi
    // F.S. mengembalikan node ber-key resi, NULL jika tidak ada
    if (root == NULL || root->resi == resi) {
        return root;
    } else if (resi < root->resi) {
        return searchNode(root->left, resi);
    }
    return searchNode(root->right, resi);
}

void deleteNode(adrNode &root, string resi) {
    // I.S. BST dan resi terdefinisi
    // F.S. node ber-key resi terhapus jika ada
    if (root != NULL) {
        if (resi < root->resi) {
            deleteNode(root->left, resi);
        } else if (resi > root->resi) {
            deleteNode(root->right, resi);
        } else if (root->left != NULL && root->right != NULL) {
            // dua anak: ganti dengan successor (minimum subtree kanan)
            adrNode s = minNode(root->right);
            root->resi = s->resi;
            root->kurir = s->kurir;
            root->paket = s->paket;
            deleteNode(root->right, s->resi);
        } else {
            // daun atau satu anak
            adrNode hapus = root;
            if (root->left != NULL) {
                root = root->left;
            } else {
                root = root->right;
            }
            delete hapus;
        }
    }
}

void inOrder(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. resi tercetak secara in-order
    if (root != NULL) {
        inOrder(root->left);
        cout << root->resi << " ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. resi tercetak secara pre-order
    if (root != NULL) {
        cout << root->resi << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. resi tercetak secara post-order
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->resi << " ";
    }
}

adrNode minNode(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. mengembalikan node dengan key terkecil, NULL jika kosong
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

adrNode maxNode(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. mengembalikan node dengan key terbesar, NULL jika kosong
    while (root != NULL && root->right != NULL) {
        root = root->right;
    }
    return root;
}

int tinggi(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. mengembalikan tinggi pohon (kosong = -1, hanya root = 0)
    if (root == NULL) {
        return -1;
    }
    int kiri = tinggi(root->left);
    int kanan = tinggi(root->right);
    if (kiri > kanan) {
        return kiri + 1;
    }
    return kanan + 1;
}

int jumlahNode(adrNode root) {
    // I.S. BST terdefinisi
    // F.S. mengembalikan banyaknya node
    if (root == NULL) {
        return 0;
    }
    return 1 + jumlahNode(root->left) + jumlahNode(root->right);
}

// ================= FUNGSI TOPIK ====================
void tambahKurir(ListKurir &L, Kurir x) {
    // I.S. L dan x terdefinisi
    // F.S. kurir ditambahkan jika ID belum dipakai
    if (findKurir(L, x.id) != NULL) {
        cout << "Gagal: ID kurir " << x.id << " sudah dipakai.\n";
    } else {
        adrKurir k;
        alokasiKurir(x, k);
        insertLastKurir(L, k);
        cout << "Kurir " << x.id << " ditambahkan.\n";
    }
}

void tambahPaket(ListKurir &L, adrNode &root, string idKurir, Paket x) {
    // I.S. L, BST, idKurir, x terdefinisi
    // F.S. paket masuk ke MLL dan BST jika kurir ada dan resi unik
    adrKurir k = findKurir(L, idKurir);
    if (k == NULL) {
        cout << "Gagal: kurir tidak ditemukan.\n";
    } else if (searchNode(root, x.resi) != NULL) {
        cout << "Gagal: resi " << x.resi << " sudah terdaftar.\n";
    } else {
        adrPaket p;
        alokasiPaket(x, p);
        insertFirstPaket(k->paket, p);
        insertNode(root, x.resi, k, p);
        cout << "Paket " << x.resi << " ditugaskan ke " << k->info.nama << ".\n";
    }
}

void hapusPaket(adrNode &root, string resi) {
    // I.S. BST sinkron dengan MLL, resi terdefinisi
    // F.S. paket terhapus dari MLL dan BST jika ada
    adrNode n = searchNode(root, resi);
    if (n == NULL) {
        cout << "Paket tidak ditemukan.\n";
    } else {
        adrKurir k = n->kurir;
        adrPaket p = n->paket;
        adrPaket hapus = NULL;
        if (k->paket.first == p) {
            deleteFirstPaket(k->paket, hapus);
        } else {
            adrPaket prec = k->paket.first;
            while (prec->next != p) {
                prec = prec->next;
            }
            deleteAfterPaket(prec, hapus);
        }
        deleteNode(root, resi);
        delete hapus;
        cout << "Paket " << resi << " dihapus.\n";
    }
}

void hapusKurir(ListKurir &L, adrNode &root, string idKurir) {
    // I.S. L, BST, idKurir terdefinisi
    // F.S. kurir beserta seluruh paketnya terhapus jika ada
    adrKurir k = findKurir(L, idKurir);
    if (k == NULL) {
        cout << "Kurir tidak ditemukan.\n";
    } else {
        while (k->paket.first != NULL) {
            hapusPaket(root, k->paket.first->info.resi);
        }
        adrKurir hapus = NULL;
        if (L.first == k) {
            deleteFirstKurir(L, hapus);
        } else {
            adrKurir prec = L.first;
            while (prec->next != k) {
                prec = prec->next;
            }
            deleteAfterKurir(prec, hapus);
        }
        delete hapus;
        cout << "Kurir " << idKurir << " dihapus.\n";
    }
}

bool berelasi(ListKurir L, string idKurir, string resi) {
    // I.S. L, idKurir, resi terdefinisi
    // F.S. mengembalikan true jika kurir membawa paket tersebut
    adrKurir k = findKurir(L, idKurir);
    return k != NULL && findPaket(k->paket, resi) != NULL;
}

void hapusRelasi(ListKurir L, adrNode &root, string idKurir, string resi) {
    // I.S. L, BST, idKurir, resi terdefinisi
    // F.S. jika berelasi, paket terhapus dari kurir dan BST
    // Pada MLL-00 child tidak bisa berdiri tanpa parent,
    // sehingga memutus relasi berarti paket ikut terhapus.
    if (berelasi(L, idKurir, resi)) {
        hapusPaket(root, resi);
    } else {
        cout << "Kurir dan paket tersebut tidak berelasi.\n";
    }
}

int jumlahPaket(adrKurir k) {
    // I.S. k menunjuk kurir yang ada
    // F.S. mengembalikan jumlah paket kurir k
    int n = 0;
    adrPaket p = k->paket.first;
    while (p != NULL) {
        n++;
        p = p->next;
    }
    return n;
}

int jumlahKurirPaket(adrNode root, string resi) {
    // I.S. BST dan resi terdefinisi
    // F.S. mengembalikan jumlah kurir pembawa (0 atau 1)
    if (searchNode(root, resi) != NULL) {
        return 1;
    }
    return 0;
}

void tampilKurir(adrKurir k) {
    // I.S. k menunjuk kurir yang ada
    // F.S. data kurir tercetak
    cout << "[" << k->info.id << "] " << k->info.nama
         << " | wilayah: " << k->info.wilayah
         << " | paket: " << jumlahPaket(k)
         << " | berhasil diterima: " << k->info.jumlahDiterima << "\n";
}

void tampilPaket(adrPaket p) {
    // I.S. p menunjuk paket yang ada
    // F.S. data paket tercetak
    cout << p->info.resi << " | " << p->info.penerima << " | " << p->info.alamat
         << " | " << p->info.berat << " kg | " << p->info.status;
}

void tampilKurirDanPaket(ListKurir L) {
    // I.S. L terdefinisi
    // F.S. seluruh kurir beserta paketnya tercetak
    adrKurir k = L.first;
    if (k == NULL) {
        cout << "Belum ada kurir.\n";
    }
    while (k != NULL) {
        tampilKurir(k);
        adrPaket p = k->paket.first;
        while (p != NULL) {
            cout << "    - ";
            tampilPaket(p);
            cout << "\n";
            p = p->next;
        }
        k = k->next;
    }
}

void tampilPaketDanKurir(ListKurir L) {
    // I.S. L terdefinisi
    // F.S. seluruh paket beserta kurirnya tercetak
    int n = 0;
    adrKurir k = L.first;
    while (k != NULL) {
        adrPaket p = k->paket.first;
        while (p != NULL) {
            tampilPaket(p);
            cout << " -> kurir: " << k->info.nama << " (" << k->info.id << ")\n";
            n++;
            p = p->next;
        }
        k = k->next;
    }
    if (n == 0) {
        cout << "Belum ada paket.\n";
    }
}

void lacakPaket(adrNode root, string resi) {
    // I.S. BST dan resi terdefinisi
    // F.S. data paket dan kurirnya tercetak jika ditemukan
    adrNode n = searchNode(root, resi);
    if (n == NULL) {
        cout << "Paket tidak ditemukan.\n";
    } else {
        tampilPaket(n->paket);
        cout << "\nDibawa oleh: ";
        tampilKurir(n->kurir);
    }
}

void ubahStatus(adrNode root, string resi) {
    // I.S. BST dan resi terdefinisi
    // F.S. status maju satu tahap (diproses, dikirim, diterima) jika bisa
    adrNode n = searchNode(root, resi);
    if (n == NULL) {
        cout << "Paket tidak ditemukan.\n";
    } else if (n->paket->info.status == "diproses") {
        n->paket->info.status = "dikirim";
        cout << "Status " << resi << ": dikirim.\n";
    } else if (n->paket->info.status == "dikirim") {
        n->paket->info.status = "diterima";
        n->kurir->info.jumlahDiterima++;
        cout << "Status " << resi << ": diterima.\n";
    } else {
        cout << "Paket sudah diterima.\n";
    }
}

void hapusPaketDiterima(ListKurir L, adrNode &root) {
    // I.S. L dan BST sinkron
    // F.S. semua paket berstatus diterima terhapus
    int n = 0;
    adrKurir k = L.first;
    while (k != NULL) {
        adrPaket p = k->paket.first;
        while (p != NULL) {
            adrPaket berikut = p->next;   // simpan sebelum p dihapus
            if (p->info.status == "diterima") {
                hapusPaket(root, p->info.resi);
                n++;
            }
            p = berikut;
        }
        k = k->next;
    }
    cout << n << " paket diterima dibersihkan.\n";
}

void alihkanPaket(ListKurir L, adrNode root, string idAsal, string idTujuan) {
    // I.S. L, BST, idAsal, idTujuan terdefinisi
    // F.S. semua paket asal pindah ke tujuan jika berbeda kurir dan sewilayah
    adrKurir asal = findKurir(L, idAsal);
    adrKurir tujuan = findKurir(L, idTujuan);
    if (asal == NULL || tujuan == NULL) {
        cout << "Kurir tidak ditemukan.\n";
    } else if (asal == tujuan) {
        cout << "Kurir asal dan tujuan tidak boleh sama.\n";
    } else if (asal->info.wilayah != tujuan->info.wilayah) {
        cout << "Gagal: wilayah kedua kurir berbeda.\n";
    } else {
        int n = 0;
        adrPaket p;
        deleteFirstPaket(asal->paket, p);
        while (p != NULL) {
            // paket yang sudah diterima ikut pindah sampai dibersihkan
            insertFirstPaket(tujuan->paket, p);
            searchNode(root, p->info.resi)->kurir = tujuan;
            n++;
            deleteFirstPaket(asal->paket, p);
        }
        cout << n << " paket dialihkan ke " << tujuan->info.nama << ".\n";
    }
}

double totalBerat(adrKurir k) {
    // I.S. k menunjuk kurir yang ada
    // F.S. mengembalikan total berat paket kurir k
    double total = 0;
    adrPaket p = k->paket.first;
    while (p != NULL) {
        total = total + p->info.berat;
        p = p->next;
    }
    return total;
}

void tampilKurirTerberat(ListKurir L) {
    // I.S. L terdefinisi
    // F.S. kurir dengan total berat terbesar tercetak
    double maks = 0;
    adrKurir k = L.first;
    while (k != NULL) {
        if (totalBerat(k) > maks) {
            maks = totalBerat(k);
        }
        k = k->next;
    }
    if (maks == 0) {
        cout << "Belum ada paket.\n";
    } else {
        cout << "Total berat terbesar: " << maks << " kg\n";
        k = L.first;
        while (k != NULL) {
            if (totalBerat(k) == maks) {
                tampilKurir(k);
            }
            k = k->next;
        }
    }
}