// ==========================================================
// mll.cpp - Implementasi fungsi MLL Tipe B
// ==========================================================
#include <iostream>
#include "mll.h"
using namespace std;

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

// ==========================================================
// BAGIAN SHOFWA (List Parent: Klub + Relasi)
// ==========================================================
void createListKlub(ListKlub &L) {
    L.first = NULL;
}

adrKlub alokasiKlub(Klub x) {
    adrKlub p = new ElmKlub;
    p->info = x;
    p->next = NULL;
    return p;
}

// (a) Insert parent: masuk sebagai elemen terakhir
void insertKlub(ListKlub &L, adrKlub p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrKlub q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

// (g) Find parent berdasarkan kode klub
adrKlub findKlub(ListKlub L, string kode) {
    adrKlub p = L.first;
    while (p != NULL) {
        if (p->info.kode == kode) return p;
        p = p->next;
    }
    return NULL;
}

// (j) Show all parent
void showAllKlub(ListKlub L) {
    if (L.first == NULL) { cout << "List klub kosong.\n"; return; }
    adrKlub p = L.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". Kode: " << p->info.kode
             << " | Nama: " << p->info.nama
             << " | Ketua: " << p->info.ketua
             << " | Jml Anggota: " << p->info.jumlahAnggota << endl;
        p = p->next;
    }
}

// (i) Find relasi: cek apakah klub k dan anggota a sudah berelasi
// (mengembalikan NULL jika belum berelasi)
adrRelasi findRelasi(ListRelasi R, adrKlub k, adrAnggota a) {
    adrRelasi r = R.first;
    while (r != NULL) {
        if (r->klub == k && r->anggota == a) return r;
        r = r->next;
    }
    return NULL;
}

// (c) Insert relasi: tidak boleh ganda, jumlah anggota klub +1
bool insertRelasi(ListRelasi &R, adrKlub k, adrAnggota a, Relasi info) {
    if (k == NULL || a == NULL) return false;
    if (findRelasi(R, k, a) != NULL) return false;

    adrRelasi p = new ElmRelasi;
    p->info = info;
    p->klub = k;
    p->anggota = a;
    p->next = NULL;

    if (R.first == NULL) {
        R.first = p;
    } else {
        adrRelasi q = R.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    k->info.jumlahAnggota++;
    return true;
}

// (d) Delete parent beserta semua relasinya
// (klub ikut terhapus, jadi jumlah anggotanya tidak perlu diubah)
static void hapusRelasiKlub(ListRelasi &R, adrKlub k) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->klub == k) {
            if (prev == NULL) R.first = nxt;
            else prev->next = nxt;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

bool deleteKlub(ListKlub &LK, ListRelasi &R, string kode) {
    adrKlub p = LK.first, prev = NULL;
    while (p != NULL && p->info.kode != kode) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;

    hapusRelasiKlub(R, p);
    if (prev == NULL) LK.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

// (f) Delete relasi antara klub k dan anggota a, jumlah anggota klub -1
bool deleteRelasi(ListRelasi &R, adrKlub k, adrAnggota a) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL && !(r->klub == k && r->anggota == a)) {
        prev = r;
        r = r->next;
    }
    if (r == NULL) return false;

    if (prev == NULL) R.first = r->next;
    else prev->next = r->next;
    k->info.jumlahAnggota--;
    delete r;
    return true;
}

// (n) Show setiap parent beserta child-nya (termasuk info relasi)
void showAllKlubBesertaAnggota(ListKlub LK, ListRelasi R) {
    if (LK.first == NULL) { cout << "List klub kosong.\n"; return; }
    adrKlub p = LK.first;
    while (p != NULL) {
        cout << "\n[" << p->info.kode << "] " << p->info.nama
             << " | Ketua: " << p->info.ketua
             << " | Jml Anggota: " << p->info.jumlahAnggota << endl;
        showAnggotaDariKlub(R, p);
        p = p->next;
    }
}

// (p) Hitung jumlah child dari parent tertentu (anggota dari klub)
int hitungAnggotaDariKlub(ListRelasi R, adrKlub k) {
    int n = 0;
    adrRelasi r = R.first;
    while (r != NULL) {
        if (r->klub == k) n++;
        r = r->next;
    }
    return n;
}

// (s) Hitung parent yang belum punya relasi (klub tanpa anggota)
int hitungKlubTanpaAnggota(ListKlub LK, ListRelasi R) {
    int n = 0;
    adrKlub p = LK.first;
    while (p != NULL) {
        if (hitungAnggotaDariKlub(R, p) == 0) n++;
        p = p->next;
    }
    return n;
}

// ==========================================================
// BAGIAN SASI (List Child: Anggota + Show/Edit)
// ==========================================================
void createListAnggota(ListAnggota &L) {
    L.first = NULL;
}

adrAnggota alokasiAnggota(Anggota x) {
    adrAnggota p = new ElmAnggota;
    p->info = x;
    p->next = NULL;
    return p;
}

// (b) Insert child: masuk sebagai elemen terakhir
void insertAnggota(ListAnggota &L, adrAnggota p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrAnggota q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

// (h) Find child berdasarkan NIM
adrAnggota findAnggota(ListAnggota L, string nim) {
    adrAnggota p = L.first;
    while (p != NULL) {
        if (p->info.nim == nim) return p;
        p = p->next;
    }
    return NULL;
}

// (k) Show all child
void showAllAnggota(ListAnggota L) {
    if (L.first == NULL) { cout << "List anggota kosong.\n"; return; }
    adrAnggota p = L.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". NIM: " << p->info.nim
             << " | Nama: " << p->info.nama
             << " | Jurusan: " << p->info.jurusan
             << " | Angkatan: " << p->info.angkatan << endl;
        p = p->next;
    }
}

// (l) Show child dari parent tertentu (lewat list relasi)
void showAnggotaDariKlub(ListRelasi R, adrKlub k) {
    adrRelasi r = R.first;
    int no = 0;
    while (r != NULL) {
        if (r->klub == k) {
            no++;
            cout << no << ". NIM: " << r->anggota->info.nim
                 << " | Nama: " << r->anggota->info.nama
                 << " | Jurusan: " << r->anggota->info.jurusan
                 << " | Jabatan: " << r->info.jabatan
                 << " | Tahun: " << r->info.tahunBergabung
                 << " | Status: " << r->info.status << endl;
        }
        r = r->next;
    }
    if (no == 0) cout << "Klub ini belum punya anggota.\n";
}

// (m) Show parent dari child tertentu (klub yang diikuti anggota)
void showKlubDariAnggota(ListRelasi R, adrAnggota a) {
    adrRelasi r = R.first;
    int no = 0;
    while (r != NULL) {
        if (r->anggota == a) {
            no++;
            cout << no << ". Kode: " << r->klub->info.kode
                 << " | Nama: " << r->klub->info.nama
                 << " | Ketua: " << r->klub->info.ketua
                 << " | Jabatan: " << r->info.jabatan
                 << " | Tahun: " << r->info.tahunBergabung
                 << " | Status: " << r->info.status << endl;
        }
        r = r->next;
    }
    if (no == 0) cout << "Anggota ini belum bergabung di klub manapun.\n";
}

// (o) Show setiap child beserta parent-nya (termasuk info relasi)
void showAllAnggotaBesertaKlub(ListAnggota LA, ListRelasi R) {
    if (LA.first == NULL) { cout << "List anggota kosong.\n"; return; }
    adrAnggota p = LA.first;
    while (p != NULL) {
        cout << "\n[" << p->info.nim << "] " << p->info.nama
             << " | " << p->info.jurusan
             << " | Angkatan " << p->info.angkatan << endl;
        showKlubDariAnggota(R, p);
        p = p->next;
    }
}

// (e) Delete child beserta semua relasinya, jumlah anggota klub terkait -1
static void hapusRelasiAnggota(ListRelasi &R, adrAnggota a) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->anggota == a) {
            if (prev == NULL) R.first = nxt;
            else prev->next = nxt;
            r->klub->info.jumlahAnggota--;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

bool deleteAnggota(ListAnggota &LA, ListRelasi &R, string nim) {
    adrAnggota p = LA.first, prev = NULL;
    while (p != NULL && p->info.nim != nim) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;

    hapusRelasiAnggota(R, p);
    if (prev == NULL) LA.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

// (q) Hitung jumlah parent dari child tertentu (klub yang diikuti anggota)
int hitungKlubDariAnggota(ListRelasi R, adrAnggota a) {
    int n = 0;
    adrRelasi r = R.first;
    while (r != NULL) {
        if (r->anggota == a) n++;
        r = r->next;
    }
    return n;
}

// (r) Hitung child yang belum punya relasi (anggota tanpa klub)
int hitungAnggotaTanpaKlub(ListAnggota LA, ListRelasi R) {
    int n = 0;
    adrAnggota p = LA.first;
    while (p != NULL) {
        if (hitungKlubDariAnggota(R, p) == 0) n++;
        p = p->next;
    }
    return n;
}

// (t) Edit relasi 1: ganti anggota dari klub tertentu
// relasi (k, lama) menjadi (k, baru); jumlah anggota klub tetap
int gantiAnggotaDariKlub(ListRelasi &R, adrKlub k, adrAnggota lama, adrAnggota baru) {
    adrRelasi r = findRelasi(R, k, lama);
    if (r == NULL) return 1;
    if (findRelasi(R, k, baru) != NULL) return 2;
    r->anggota = baru;
    return 0;
}

// (t) Edit relasi 2: ganti klub dari anggota tertentu
// relasi (lama, a) menjadi (baru, a); jumlah anggota kedua klub disesuaikan
int gantiKlubDariAnggota(ListRelasi &R, adrAnggota a, adrKlub lama, adrKlub baru) {
    adrRelasi r = findRelasi(R, lama, a);
    if (r == NULL) return 1;
    if (findRelasi(R, baru, a) != NULL) return 2;
    r->klub = baru;
    lama->info.jumlahAnggota--;
    baru->info.jumlahAnggota++;
    return 0;
}
