// ==========================================================
// mll.h - TUBES STRUKTUR DATA - MLL TIPE B (100%)
// Pengelolaan Data Keanggotaan Klub Ekstrakurikuler
// Parent = Klub | Child = Anggota | Relasi = Keanggotaan
// ==========================================================
#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <string>
using namespace std;

// ---------------- Tipe data ----------------
struct Klub {
    string kode, nama, ketua;
    int jumlahAnggota;
};
struct Anggota {
    string nim, nama, jurusan;
    int angkatan;
};
struct Relasi {
    string jabatan;
    int tahunBergabung;
    string status;        // "Aktif" / "Tidak Aktif"
};

typedef struct ElmKlub *adrKlub;
typedef struct ElmAnggota *adrAnggota;
typedef struct ElmRelasi *adrRelasi;

struct ElmKlub    { Klub info;    adrKlub next; };
struct ElmAnggota { Anggota info; adrAnggota next; };
struct ElmRelasi  {
    Relasi info;
    adrKlub klub;         // pointer ke parent
    adrAnggota anggota;   // pointer ke child
    adrRelasi next;
};

struct ListKlub    { adrKlub first; };
struct ListAnggota { adrAnggota first; };
struct ListRelasi  { adrRelasi first; };

// ---------------- Umum ----------------
void createListRelasi(ListRelasi &L);

// ---------------- Bagian Shofwa (Klub + Relasi) ----------------
void createListKlub(ListKlub &L);
adrKlub alokasiKlub(Klub x);
void insertKlub(ListKlub &L, adrKlub p);                         // (a)
bool insertRelasi(ListRelasi &R, adrKlub k, adrAnggota a, Relasi info); // (c)
bool deleteKlub(ListKlub &LK, ListRelasi &R, string kode);       // (d)
bool deleteRelasi(ListRelasi &R, adrKlub k, adrAnggota a);       // (f)
adrKlub findKlub(ListKlub L, string kode);                       // (g)
adrRelasi findRelasi(ListRelasi R, adrKlub k, adrAnggota a);     // (i)
void showAllKlub(ListKlub L);                                    // (j)
void showAllKlubBesertaAnggota(ListKlub LK, ListRelasi R);       // (n)
int hitungAnggotaDariKlub(ListRelasi R, adrKlub k);              // (p)
int hitungKlubTanpaAnggota(ListKlub LK, ListRelasi R);           // (s)

// ---------------- Bagian Sasi (Anggota + Show/Edit) ----------------
void createListAnggota(ListAnggota &L);
adrAnggota alokasiAnggota(Anggota x);
void insertAnggota(ListAnggota &L, adrAnggota p);                // (b)
bool deleteAnggota(ListAnggota &LA, ListRelasi &R, string nim);  // (e)
adrAnggota findAnggota(ListAnggota L, string nim);               // (h)
void showAllAnggota(ListAnggota L);                              // (k)
void showAnggotaDariKlub(ListRelasi R, adrKlub k);               // (l)
void showKlubDariAnggota(ListRelasi R, adrAnggota a);            // (m)
void showAllAnggotaBesertaKlub(ListAnggota LA, ListRelasi R);    // (o)
int hitungKlubDariAnggota(ListRelasi R, adrAnggota a);           // (q)
int hitungAnggotaTanpaKlub(ListAnggota LA, ListRelasi R);        // (r)
// (t) Edit relasi. Return: 0 = berhasil, 1 = relasi asal tidak ada,
//     2 = relasi tujuan sudah ada (tidak boleh ganda)
int gantiAnggotaDariKlub(ListRelasi &R, adrKlub k, adrAnggota lama, adrAnggota baru);
int gantiKlubDariAnggota(ListRelasi &R, adrAnggota a, adrKlub lama, adrKlub baru);

#endif // MLL_H_INCLUDED
