
#include "tubes.h"


int main() {
    ListPlaylist L;
    createList(L);
    isiDataAwal(L);
    int pilih;

    do {
        cout << "\n==========================================" << endl;
        cout << "      APLIKASI MANAJEMEN PLAYLIST MUSIK" << endl;
        cout << "==========================================" << endl;
        cout << " --- Playlist ---" << endl;
        cout << "  1. Tambah playlist" << endl;
        cout << "  2. Tampilkan daftar playlist" << endl;
        cout << "  3. Cari playlist" << endl;
        cout << "  4. Hapus playlist beserta lagunya" << endl;
        cout << " --- Lagu ---" << endl;
        cout << "  5. Tambah lagu ke playlist" << endl;
        cout << "  6. Cari lagu dalam playlist" << endl;
        cout << "  7. Tampilkan lagu satu playlist" << endl;
        cout << "  8. Hapus lagu dari playlist" << endl;
        cout << "  9. Hitung jumlah lagu dalam playlist" << endl;
        cout << " --- Lainnya ---" << endl;
        cout << " 10. Tampilkan seluruh playlist beserta lagunya" << endl;
        cout << " 11. Cari lagu berdasarkan genre" << endl;
        cout << " 12. Cari lagu berdasarkan artis" << endl;
        cout << " 13. Tampilkan lagu paling sering diputar" << endl;
        cout << " 14. Tampilkan playlist dengan lagu terbanyak" << endl;
        cout << " 15. Putar lagu (menambah jumlah diputar)" << endl;
        cout << "  0. Keluar" << endl;
        cout << "------------------------------------------" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;
        cout << endl;

        if (pilih == 1) {
            Playlist p;
            cout << "ID playlist    : ";
            cin >> p.id;
            cout << "Nama playlist  : ";
            cin >> p.nama;
            cout << "Pembuat        : ";
            cin >> p.pembuat;
            cout << "Tanggal dibuat : ";
            cin >> p.tanggalDibuat;
            if (insertPlaylist(L, p)) {
                cout << "Playlist berhasil ditambahkan." << endl;
            }

        } else if (pilih == 2) {
            printPlaylist(L);

        } else if (pilih == 3) {
            string nama;
            cout << "Nama playlist: ";
            cin >> nama;
            adrPlaylist P = findPlaylistByNama(L, nama);
            if (P == NULL) {
                cout << "Playlist tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: [" << P->info.id << "] " << P->info.nama
                     << " | pembuat: " << P->info.pembuat
                     << " | dibuat: " << P->info.tanggalDibuat
                     << " | " << hitungLagu(P) << " lagu" << endl;
            }

        } else if (pilih == 4) {
            int id;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist yang dihapus: ";
                cin >> id;
                if (deletePlaylist(L, id)) {
                    cout << "Playlist beserta seluruh lagunya berhasil dihapus." << endl;
                }
            }

        } else if (pilih == 5) {
            int idP;
            Lagu g;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist    : ";
                cin >> idP;
                if (findPlaylist(L, idP) == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    cout << "ID lagu        : ";
                    cin >> g.id;
                    cout << "Judul          : ";
                    cin >> g.judul;
                    cout << "Artis          : ";
                    cin >> g.artis;
                    cout << "Genre          : ";
                    cin >> g.gendre;
                    cout << "Durasi (detik) : ";
                    cin >> g.durasi;
                    g.jumlahDiputar = 0;
                    if (insertLagu(L, idP, g)) {
                        cout << "Lagu berhasil ditambahkan." << endl;
                    }
                }
            }

        } else if (pilih == 6) {
            int idP, idL;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                adrPlaylist P = findPlaylist(L, idP);
                if (P == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    cout << "ID lagu    : ";
                    cin >> idL;
                    adrLagu Q = findLagu(P, idL);
                    if (Q == NULL) {
                        cout << "Lagu tidak ditemukan." << endl;
                    } else {
                        cout << "Lagu ditemukan di playlist \"" << P->info.nama << "\":" << endl;
                        cout << "   [" << Q->info.id << "] " << Q->info.judul
                             << " - " << Q->info.artis
                             << " | " << Q->info.gendre
                             << " | " << Q->info.durasi << " detik"
                             << " | diputar " << Q->info.jumlahDiputar << "x" << endl;
                    }
                }
            }

        } else if (pilih == 7) {
            int idP;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                adrPlaylist P = findPlaylist(L, idP);
                if (P == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    cout << "\nLagu di playlist \"" << P->info.nama << "\":" << endl;
                    printLagu(P);
                }
            }

        } else if (pilih == 8) {
            int idP, idL;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                adrPlaylist P = findPlaylist(L, idP);
                if (P == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    printLagu(P);
                    cout << "ID lagu yang dihapus: ";
                    cin >> idL;
                    if (deleteLagu(L, idP, idL)) {
                        cout << "Lagu berhasil dihapus." << endl;
                    }
                }
            }

        } else if (pilih == 9) {
            int idP;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                adrPlaylist P = findPlaylist(L, idP);
                if (P == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    cout << "Jumlah lagu di \"" << P->info.nama << "\": " << hitungLagu(P) << endl;
                }
            }

        } else if (pilih == 10) {
            printAll(L);

        } else if (pilih == 11) {
            string gendre;
            cout << "Genre: ";
            cin >> gendre;
            findByGendre(L, gendre);

        } else if (pilih == 12) {
            string artis;
            cout << "Artis: ";
            cin >> artis;
            findBYArtis(L, artis);

        } else if (pilih == 13) {
            int idP;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                MostPlaySong(L, idP);
            }

        } else if (pilih == 14) {
            isiplaylistTerbanyak(L);

        } else if (pilih == 15) {
            int idP, idL;
            printPlaylist(L);
            if (L.first != NULL) {
                cout << "ID playlist: ";
                cin >> idP;
                adrPlaylist P = findPlaylist(L, idP);
                if (P == NULL) {
                    cout << "Playlist tidak ditemukan." << endl;
                } else {
                    printLagu(P);
                    cout << "ID lagu yang diputar: ";
                    cin >> idL;
                    putarLagu(L, idP, idL);
                }
            }
        }

    } while (pilih != 0);

    return 0;
}
