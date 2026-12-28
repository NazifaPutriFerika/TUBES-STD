#ifndef KURIR_H_INCLUDED
#define KURIR_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Paket {
    string resi, penerima, alamat, status;
    double berat;
};

struct Kurir {
    string id, nama, wilayah;
    int jumlahDiterima;
};

typedef struct ElmPaket *adrPaket;
typedef struct ElmKurir *adrKurir;

struct ElmPaket {
    Paket info;
    adrPaket next;
};

struct ListPaket {
    adrPaket first;
};

struct ElmKurir {
    Kurir info;
    ListPaket paket;
    adrKurir next;
};

struct ListKurir {
    adrKurir first;
};

void createListKurir(ListKurir &L);
void alokasiKurir(Kurir x, adrKurir &p);
void insertLastKurir(ListKurir &L, adrKurir p);
void deleteFirstKurir(ListKurir &L, adrKurir &p);
void deleteAfterKurir(adrKurir prec, adrKurir &p);
adrKurir findKurir(ListKurir L, string id);

void createListPaket(ListPaket &L);
void alokasiPaket(Paket x, adrPaket &p);
void insertFirstPaket(ListPaket &L, adrPaket p);
void deleteFirstPaket(ListPaket &L, adrPaket &p);
void deleteAfterPaket(adrPaket prec, adrPaket &p);
adrPaket findPaket(ListPaket L, string resi);

typedef struct Node *adrNode;

struct Node {
    string resi;
    adrKurir kurir;   // kurir pembawa
    adrPaket paket;   // data paket di MLL
    adrNode left, right;
};

void createTree(adrNode &root);
void insertNode(adrNode &root, string resi, adrKurir k, adrPaket p);
adrNode searchNode(adrNode root, string resi);
void deleteNode(adrNode &root, string resi);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
adrNode minNode(adrNode root);
adrNode maxNode(adrNode root);
int tinggi(adrNode root);
int jumlahNode(adrNode root);
void tambahKurir(ListKurir &L, Kurir x);
void tambahPaket(ListKurir &L, adrNode &root, string idKurir, Paket x);
void hapusKurir(ListKurir &L, adrNode &root, string idKurir);
void hapusPaket(adrNode &root, string resi);
void hapusRelasi(ListKurir L, adrNode &root, string idKurir, string resi);
bool berelasi(ListKurir L, string idKurir, string resi);
int jumlahPaket(adrKurir k);
int jumlahKurirPaket(adrNode root, string resi);
void tampilKurir(adrKurir k);
void tampilKurirDanPaket(ListKurir L);
void tampilPaketDanKurir(ListKurir L);
void lacakPaket(adrNode root, string resi);
void ubahStatus(adrNode root, string resi);
void hapusPaketDiterima(ListKurir L, adrNode &root);
void alihkanPaket(ListKurir L, adrNode root, string idAsal, string idTujuan);
double totalBerat(adrKurir k);
void tampilKurirTerberat(ListKurir L);

#endif
