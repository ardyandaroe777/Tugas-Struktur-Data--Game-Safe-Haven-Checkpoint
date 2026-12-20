#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_HP = 3;

/* =====================================================
   GRAPH (nonlinier) : peta area yang saling terhubung
   ===================================================== */
typedef struct elmArea  *adrArea;
typedef struct elmJalur *adrJalur;

struct Area {
    int    id;
    string nama;
    bool   safeHaven;   // true = area bercahaya (tempat aman + checkpoint)
    int    bahaya;      // damage yang diterima jika masuk area gelap
};

struct elmArea {
    Area     info;
    adrJalur firstJalur;  // daftar jalur (adjacency list)
    adrArea  next;
};

struct elmJalur {
    adrArea  tujuan;
    adrJalur next;
};

struct Graph {
    adrArea first;
};

/* =====================================================
   STACK (linier) : riwayat checkpoint yang dikunjungi
   Top = checkpoint terakhir -> tempat respawn
   ===================================================== */
typedef struct elmCP *adrCP;

struct elmCP {
    adrArea area;
    adrCP   next;
};

struct Stack {
    adrCP top;
};

/* ===================== PLAYER ====================== */
struct Player {
    adrArea posisi;
    int     hp;
    int     jumlahGameOver;
};

/* ---------- Primitif Graph ---------- */
void    createGraph(Graph &G);
adrArea createArea(int id, string nama, bool safeHaven, int bahaya);
void    insertArea(Graph &G, adrArea A);
adrArea findArea(Graph G, int id);
void    addJalur(Graph &G, int id1, int id2);
bool    isTerhubung(adrArea A, adrArea B);
void    showPeta(Graph G);

/* ---------- Primitif Stack ---------- */
void    createStack(Stack &S);
bool    isEmpty(Stack S);
void    push(Stack &S, adrArea A);
adrArea pop(Stack &S);
adrArea peek(Stack S);
void    showCheckpoint(Stack S);

/* ---------- Subprogram mekanik ---------- */
void initPlayer(Player &P, Stack &S, adrArea start);
void showStatus(Player P, Stack S);
void pindahArea(Graph G, Stack &S, Player &P, int idTujuan);
void nyalakanLampu(Stack &S, Player &P);
void respawn(Stack S, Player &P);

#endif
