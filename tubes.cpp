#include "tubes.h"

void createList(ListPlaylist& L)
{
    L.first = nullptr;
}

adrPlaylist createPlaylist(Playlist info)
{
    adrPlaylist p = new ElmPlaylist;
    p->info = info;
    p->next = nullptr;
    p->firstLagu = nullptr;
    return p;
}

bool insertPlaylist(ListPlaylist& L, Playlist info)
{
    if(findPlaylist(L, info.id) != nullptr){
        cout << "Id playlist sudah ada, data ditolak." << endl;
        return false;
    }
    adrPlaylist p = createPlaylist(info);
    if(L.first == nullptr){
        L.first = p;
    }else{
        adrPlaylist Q = L.first;
        while(Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = p;
    }
    return true;
}

adrPlaylist findPlaylist(ListPlaylist L, int id)
{
    adrPlaylist p = L.first;
    while(p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

adrPlaylist findPlaylistByNama(ListPlaylist L, string nama)
{
    adrPlaylist p = L.first;
    while(p != nullptr && p->info.nama != nama){
        p = p->next;
    }
    return p;
}

bool deletePlaylist(ListPlaylist& L, int id)
{
    if(L.first == nullptr){
        cout << "Belum ada playlist" << endl;
        return false;
    }
    adrPlaylist p = L.first;
    adrPlaylist prev = nullptr;
    while(p != nullptr && p->info.id != id){
        prev = p;
        p = p->next;
    }
    if(p == nullptr){
        cout << "Playlist tidak ditemukan" << endl;
        return false;
    }

    //hapus lagu dlu yaw
    p->firstLagu = nullptr;
    if(p == L.first){
        L.first = p->next;
    }else{
        prev->next = p->next;
    }
    p->next = nullptr;
    return true;
}

void printPlaylist(ListPlaylist L)
{
    if(L.first == nullptr){
        cout << "Belum ada Playlist." << endl;
        return;
    }

    int i = 1;
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        cout << i << ". [" << p->info.id << "] " << p->info.nama
             << " | pembuat: " << p->info.pembuat
             << " | dibuat: " << p->info.tanggalDibuat
             << " | " << hitungLagu(p) << " lagu" << endl;
        i++;
    }
}

adrLagu createLagu(Lagu info)
{
    adrLagu c = new ElmLagu;
    c->info = info;
    c->next = nullptr;

    return c;
}

bool insertLagu(ListPlaylist& L, int idPlaylist, Lagu info)
{
    adrPlaylist p = findPlaylist(L, idPlaylist);
    if(p == nullptr){
        cout << "Playlist tidak ditemukan" << endl;
        return false;
    }
    if(findLagu(p, info.id) != nullptr){
        cout << "Id lagu sudah ada di Playlist ini." << endl;
        return false;
    }
    adrLagu c = createLagu(info);
    if(p->firstLagu == nullptr){
        p->firstLagu = c;
    }else{
        adrLagu Q = p->firstLagu;
        while(Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = c;
    }
    return true;
}

adrLagu findLagu(adrPlaylist p, int IdLagu)
{
    if(p== nullptr){
        return nullptr;
    }
    adrLagu Q = p->firstLagu;
    while(Q != nullptr && Q->info.id != IdLagu){
        Q = Q->next;
    }
    return Q;
}

bool deleteLagu(ListPlaylist& L, int idPlaylist, int idLagu)
{
    adrPlaylist p = findPlaylist(L, idPlaylist);
    if(p == nullptr){
        cout << "Playlist tidak ditemukan." << endl;
        return false;
    }
    if(p->firstLagu == nullptr){
        cout << "Playlist belum memiliki lagu" << endl;
        return false;
    }
    if(p->firstLagu->info.id == idLagu){ // ini kalau yg dihapus tu yg pertama
        adrLagu D = p->firstLagu;
        p->firstLagu = D->next;
        D->next = nullptr;
        return true;
    }
    adrLagu Q = p->firstLagu;
    while(Q->next != nullptr && Q->next->info.id != idLagu){ // ni kalau cari dlu
        Q = Q->next;
    }
    if(Q->next == nullptr){
        cout << "Lagu tidak dtemukan." << endl;
        return false;
    }
    adrLagu D = Q->next;
    Q->next = D->next;
    D->next = nullptr;
    return true;
}

void printLagu(adrPlaylist p)
{
    if(p == nullptr){
        return;
    }
    if(p->firstLagu == nullptr){
        cout << "[Belum ada lagu]." << endl;
        return;
    }
    for(adrLagu Q = p->firstLagu; Q != nullptr; Q = Q->next){
        cout << "   [" << Q->info.id << "] " << Q->info.judul
             << " - " << Q->info.artis
             << " | " << Q->info.gendre
             << " | " << Q->info.durasi
             << " | diputar " << Q->info.jumlahDiputar << "x" << endl;
    }
}

int hitungLagu(adrPlaylist p)
{
  int n = 0;
  if(p== nullptr){
    return 0;
  }
  for(adrLagu Q = p->firstLagu; Q != nullptr; Q= Q->next){
    n++;
  }
  return n;
}

void findByGendre(ListPlaylist L, string gendre)
{
    bool ketemu = false;
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        for(adrLagu Q = p->firstLagu; Q != nullptr; Q = Q->next){
            if(Q->info.gendre == gendre){
                cout << "Playlist \"" << p->info.nama << "\":" << endl;
                cout << "   [" << Q->info.id << "] " << Q->info.judul
                     << " - " << Q->info.artis
                     << " | " << Q->info.gendre
                     << " | " << Q->info.durasi << " detik"
                     << " | diputar " << Q->info.jumlahDiputar << "x" << endl;
                ketemu = true;
            }
        }
    }
    if(!ketemu){
        cout << "Lagu tidak ketemu." << endl;
    }
}

void findBYArtis(ListPlaylist L, string artis)
{
    bool ketemu = false;
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        for(adrLagu Q = p->firstLagu; Q != nullptr; Q = Q->next){
            if(Q->info.artis == artis){
                cout << "Playlist \"" << p->info.nama << "\":" << endl;
                cout << "   [" << Q->info.id << "] " << Q->info.judul
                     << " - " << Q->info.artis
                     << " | " << Q->info.gendre
                     << " | " << Q->info.durasi << " detik"
                     << " | diputar " << Q->info.jumlahDiputar << "x" << endl;
                ketemu = true;
            }
        }
    }
    if(!ketemu){
        cout << "Artis tidak ditemukan" << endl;
    }
}

void MostPlaySong(ListPlaylist L, int idPlaylist)
{
    adrPlaylist p = findPlaylist(L, idPlaylist);
    if(p == nullptr){
        cout << "Playlist tidak ditemukan" << endl;
        return;
    }
    if(p->firstLagu == nullptr){
        cout << "Playlist belum memiliki lagu." << endl;
        return;
    }
    int maks = p->firstLagu->info.jumlahDiputar;
    for(adrLagu Q = p->firstLagu; Q != nullptr; Q = Q->next){
        if(Q->info.jumlahDiputar > maks){
            maks = Q->info.jumlahDiputar;
        }
    }
    cout << "Lagu yang paling sering diputar di " << p->info.nama << " (" << maks << "x)" << endl;
    for(adrLagu Q = p->firstLagu; Q != nullptr; Q = Q->next){
        if(Q->info.jumlahDiputar == maks){
            cout << "   [" << Q->info.id << "] " << Q->info.judul
                 << " - " << Q->info.artis
                 << " | " << Q->info.gendre
                 << " | " << Q->info.durasi << " detik" << endl;
        }
    }
}

bool putarLagu(ListPlaylist& L, int idPlaylist, int idLagu)
{
    adrPlaylist p = findPlaylist(L, idPlaylist);
    if(p == nullptr){
        cout << "Playlist tidak ditemukan" << endl;
        return false;
    }
    adrLagu Q = findLagu(p, idLagu);
    if(Q == nullptr){
        cout << "Lagu tidak ditemukan." << endl;
        return false;
    }
    Q->info.jumlahDiputar++;
    cout << "Memutar: " << Q->info.judul << " - " << Q->info.artis
         << " (total diputar " << Q->info.jumlahDiputar << "x)" << endl;
    return true;
}

void printAll(ListPlaylist L)
{
    if(L.first == nullptr){
        cout << "Belum ada  playlist" << endl;
        return;
    }
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        cout << "\nPlaylist [" << p->info.id << "] " << p->info.nama
             << " (" << p->info.pembuat << ", " << p->info.tanggalDibuat
             << ") - " << hitungLagu(p) << " lagu" << endl;
        printLagu(p);
    }
}

void isiplaylistTerbanyak(ListPlaylist L)
{
    if(L.first == nullptr){
    cout << "Belum ada playlist." << endl;
    return;
    }
    int maks = 0;
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        if(hitungLagu(p) > maks){
        maks = hitungLagu(p);
        }
    }
    if(maks == 0){
        cout << "Belum ada lagu diplaylist manapun." << endl;
        return;
    }
    cout << "Playlist dengan lagu terbanyak (" << maks << " lagu): " << endl;
    for(adrPlaylist p = L.first; p != nullptr; p = p->next){
        if(hitungLagu(p) == maks){
            cout << " - [" << p->info.id << "] " << p->info.nama << endl;
        }
    }
}

void isiDataAwal(ListPlaylist& L)
{
    Playlist p;
    Lagu g;

    p.id = 1;
    p.nama = "Belajar";
    p.pembuat = "Allysa";
    p.tanggalDibuat = "26-11-2026";
    insertPlaylist(L, p);

    g.id = 1;
    g.judul = "Adu_rayu";
    g.artis = "Tulus";
    g.gendre = "Pop";
    g.durasi = 210;
    g.jumlahDiputar = 3;
    insertLagu(L, 1, g);

    g.id = 2;
    g.judul = "2001x";
    g.artis = "Adrian";
    g.gendre = "Jazz";
    g.durasi = 195;
    g.jumlahDiputar = 1;
    insertLagu(L, 1, g);

    p.id = 2;
    p.nama = "Olahraga";
    p.pembuat = "Nabila";
    p.tanggalDibuat = "27-11-2026";
    insertPlaylist(L, p);

    g.id = 1;
    g.judul = "Agora_hils";
    g.artis = "Doja_Cat";
    g.gendre = "Rock";
    g.durasi = 230;
    g.jumlahDiputar = 5;
    insertLagu(L, 2, g);

    g.id = 2;
    g.judul = "ayo_pergi_makan";
    g.artis = "sal";
    g.gendre = "Pop";
    g.durasi = 180;
    g.jumlahDiputar = 5;
    insertLagu(L, 2, g);

    g.id = 3;
    g.judul = "Negoro_Angin";
    g.artis = "Deny";
    g.gendre = "Rock";
    g.durasi = 240;
    g.jumlahDiputar = 2;
    insertLagu(L, 2, g);

    //ini conoth yg kosng
    p.id = 3;
    p.nama = "Santai";
    p.pembuat = "Allysa";
    p.tanggalDibuat = "28-11-2026";
    insertPlaylist(L, p);
}
