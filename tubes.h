#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
using namespace std;

struct Lagu{
    int id;
    string judul, artis, gendre;
    int durasi;
    int jumlahDiputar;
};

struct Playlist{
    int id;
    string nama, pembuat, tanggalDibuat;
};

typedef struct ElmLagu *adrLagu;
struct ElmLagu{
    Lagu info;
    adrLagu next;
};

typedef struct ElmPlaylist *adrPlaylist;
struct ElmPlaylist{
    Playlist info;
    adrPlaylist next;
    adrLagu firstLagu; //ini pointer unutk child
};

struct ListPlaylist{
    adrPlaylist first;
};

void createList(ListPlaylist &L);
adrPlaylist createPlaylist(Playlist info);
bool insertPlaylist(ListPlaylist &L, Playlist info);
adrPlaylist findPlaylist(ListPlaylist L, int id);
adrPlaylist findPlaylistByNama(ListPlaylist L, string nama);
bool deletePlaylist(ListPlaylist &L, int id); //ini yg delete all dan by id
void printPlaylist(ListPlaylist L);


adrLagu createLagu(Lagu info);
bool insertLagu(ListPlaylist &L, int idPlaylist, Lagu info);
adrLagu findLagu(adrPlaylist p, int IdLagu);
bool deleteLagu(ListPlaylist &L, int idPlaylist, int idLagu);
void printLagu(adrPlaylist p);
int hitungLagu(adrPlaylist p);

void findByGendre(ListPlaylist L, string gendre);
void findBYArtis(ListPlaylist L, string artis);
void MostPlaySong(ListPlaylist L, int idPlaylist);
bool putarLagu(ListPlaylist &L, int idPlaylist, int idLagu);
void printAll(ListPlaylist L);
void isiplaylistTerbanyak(ListPlaylist L);
void isiDataAwal(ListPlaylist &L);
#endif // TUBES_H_INCLUDED
