// ==========================================================
// main.cpp - Menu program Manajemen Klub Ekstrakurikuler
// ==========================================================
#include <iostream>
#include "mll.h"
using namespace std;

int main() {
    ListKlub LK; ListAnggota LA; ListRelasi LR;
    createListKlub(LK);
    createListAnggota(LA);
    createListRelasi(LR);

    int pilih;
    do {
        cout << "\n===== MENU MANAJEMEN KLUB EKSTRAKURIKULER =====\n"
             << " 1. Insert klub (parent)\n"
             << " 2. Find klub\n"
             << " 3. Show all klub\n"
             << " 4. Insert anggota (child)\n"
             << " 5. Find anggota\n"
             << " 6. Show all anggota\n"
             << " 7. Insert relasi (anggota masuk klub)\n"
             << " 8. Show anggota dari klub tertentu\n"
             << " 9. Find relasi (klub & anggota tertentu)\n"
             << "10. Delete klub\n"
             << "11. Delete anggota\n"
             << "12. Delete relasi\n"
             << "13. Show klub dari anggota tertentu\n"
             << "14. Show setiap klub beserta anggotanya\n"
             << "15. Show setiap anggota beserta klubnya\n"
             << "16. Count anggota dari klub tertentu\n"
             << "17. Count klub dari anggota tertentu\n"
             << "18. Count anggota yang tidak memiliki klub\n"
             << "19. Count klub yang tidak memiliki anggota\n"
             << "20. Edit relasi\n"
             << " 0. Keluar\n"
             << "Pilih: ";
        cin >> pilih;
        cin.ignore();

        if (pilih == 1) {
            Klub k;
            cout << "Kode klub: "; getline(cin, k.kode);
            if (findKlub(LK, k.kode) != NULL) {
                cout << "Kode klub sudah terdaftar!\n";
                continue;
            }
            cout << "Nama klub: "; getline(cin, k.nama);
            cout << "Ketua: ";     getline(cin, k.ketua);
            k.jumlahAnggota = 0;
            insertKlub(LK, alokasiKlub(k));
            cout << "Klub berhasil ditambahkan.\n";

        } else if (pilih == 2) {
            string kode;
            cout << "Kode klub yang dicari: "; getline(cin, kode);
            adrKlub p = findKlub(LK, kode);
            if (p == NULL) cout << "Klub tidak ditemukan.\n";
            else cout << "Ditemukan: " << p->info.nama << " | Ketua: "
                      << p->info.ketua << " | Jml Anggota: "
                      << p->info.jumlahAnggota << endl;

        } else if (pilih == 3) {
            showAllKlub(LK);

        } else if (pilih == 4) {
            Anggota x;
            cout << "NIM: "; getline(cin, x.nim);
            if (findAnggota(LA, x.nim) != NULL) {
                cout << "NIM sudah terdaftar!\n";
                continue;
            }
            cout << "Nama: ";     getline(cin, x.nama);
            cout << "Jurusan: ";  getline(cin, x.jurusan);
            cout << "Angkatan: "; cin >> x.angkatan; cin.ignore();
            insertAnggota(LA, alokasiAnggota(x));
            cout << "Anggota berhasil ditambahkan.\n";

        } else if (pilih == 5) {
            string nim;
            cout << "NIM yang dicari: "; getline(cin, nim);
            adrAnggota p = findAnggota(LA, nim);
            if (p == NULL) cout << "Anggota tidak ditemukan.\n";
            else cout << "Ditemukan: " << p->info.nama << " | "
                      << p->info.jurusan << " | " << p->info.angkatan << endl;

        } else if (pilih == 6) {
            showAllAnggota(LA);

        } else if (pilih == 7) {
            string kode, nim;
            Relasi r;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            cout << "Jabatan: ";         getline(cin, r.jabatan);
            cout << "Tahun bergabung: "; cin >> r.tahunBergabung; cin.ignore();
            cout << "Status (Aktif/Tidak Aktif): "; getline(cin, r.status);
            if (insertRelasi(LR, k, a, r))
                cout << "Relasi berhasil dibuat.\n";
            else
                cout << "Gagal: relasi sudah ada.\n";

        } else if (pilih == 8) {
            string kode;
            cout << "Kode klub: "; getline(cin, kode);
            adrKlub k = findKlub(LK, kode);
            if (k == NULL) cout << "Klub tidak ditemukan.\n";
            else showAnggotaDariKlub(LR, k);

        } else if (pilih == 9) {
            string kode, nim;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            adrRelasi r = findRelasi(LR, k, a);
            if (r == NULL) cout << "Klub dan anggota ini TIDAK memiliki relasi.\n";
            else cout << "Relasi ditemukan: " << a->info.nama << " di " << k->info.nama
                      << " | Jabatan: " << r->info.jabatan
                      << " | Tahun: " << r->info.tahunBergabung
                      << " | Status: " << r->info.status << endl;

        } else if (pilih == 10) {
            string kode;
            cout << "Kode klub yang dihapus: "; getline(cin, kode);
            if (deleteKlub(LK, LR, kode))
                cout << "Klub (beserta relasinya) berhasil dihapus.\n";
            else
                cout << "Klub tidak ditemukan.\n";

        } else if (pilih == 11) {
            string nim;
            cout << "NIM anggota yang dihapus: "; getline(cin, nim);
            if (deleteAnggota(LA, LR, nim))
                cout << "Anggota (beserta relasinya) berhasil dihapus.\n";
            else
                cout << "Anggota tidak ditemukan.\n";

        } else if (pilih == 12) {
            string kode, nim;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            if (deleteRelasi(LR, k, a)) cout << "Relasi berhasil dihapus.\n";
            else cout << "Relasi tidak ditemukan.\n";

        } else if (pilih == 13) {
            string nim;
            cout << "NIM anggota: "; getline(cin, nim);
            adrAnggota a = findAnggota(LA, nim);
            if (a == NULL) cout << "Anggota tidak ditemukan.\n";
            else showKlubDariAnggota(LR, a);

        } else if (pilih == 14) {
            showAllKlubBesertaAnggota(LK, LR);

        } else if (pilih == 15) {
            showAllAnggotaBesertaKlub(LA, LR);

        } else if (pilih == 16) {
            string kode;
            cout << "Kode klub: "; getline(cin, kode);
            adrKlub k = findKlub(LK, kode);
            if (k == NULL) cout << "Klub tidak ditemukan.\n";
            else cout << k->info.nama << " memiliki "
                      << hitungAnggotaDariKlub(LR, k) << " anggota.\n";

        } else if (pilih == 17) {
            string nim;
            cout << "NIM anggota: "; getline(cin, nim);
            adrAnggota a = findAnggota(LA, nim);
            if (a == NULL) cout << "Anggota tidak ditemukan.\n";
            else cout << a->info.nama << " tergabung di "
                      << hitungKlubDariAnggota(LR, a) << " klub.\n";

        } else if (pilih == 18) {
            cout << "Anggota yang belum punya klub: "
                 << hitungAnggotaTanpaKlub(LA, LR) << endl;

        } else if (pilih == 19) {
            cout << "Klub yang belum punya anggota: "
                 << hitungKlubTanpaAnggota(LK, LR) << endl;

        } else if (pilih == 20) {
            int sub;
            cout << "1. Ganti anggota dari klub tertentu\n"
                 << "2. Ganti klub dari anggota tertentu\n"
                 << "Pilih: ";
            cin >> sub; cin.ignore();
            int hasil = -1;

            if (sub == 1) {
                string kode, nimLama, nimBaru;
                cout << "Kode klub: ";        getline(cin, kode);
                cout << "NIM anggota lama: "; getline(cin, nimLama);
                cout << "NIM anggota baru: "; getline(cin, nimBaru);
                adrKlub k = findKlub(LK, kode);
                adrAnggota lama = findAnggota(LA, nimLama);
                adrAnggota baru = findAnggota(LA, nimBaru);
                if (k == NULL || lama == NULL || baru == NULL) {
                    cout << "Klub atau anggota tidak ditemukan.\n";
                    continue;
                }
                hasil = gantiAnggotaDariKlub(LR, k, lama, baru);
            } else if (sub == 2) {
                string nim, kodeLama, kodeBaru;
                cout << "NIM anggota: "; getline(cin, nim);
                cout << "Kode klub lama: "; getline(cin, kodeLama);
                cout << "Kode klub baru: "; getline(cin, kodeBaru);
                adrAnggota a = findAnggota(LA, nim);
                adrKlub lama = findKlub(LK, kodeLama);
                adrKlub baru = findKlub(LK, kodeBaru);
                if (a == NULL || lama == NULL || baru == NULL) {
                    cout << "Klub atau anggota tidak ditemukan.\n";
                    continue;
                }
                hasil = gantiKlubDariAnggota(LR, a, lama, baru);
            } else {
                cout << "Pilihan tidak valid.\n";
                continue;
            }

            if (hasil == 0)      cout << "Relasi berhasil diubah.\n";
            else if (hasil == 1) cout << "Gagal: relasi asal tidak ditemukan.\n";
            else if (hasil == 2) cout << "Gagal: relasi tujuan sudah ada.\n";
        }
    } while (pilih != 0);

    cout << "Program selesai.\n";
    return 0;
}
