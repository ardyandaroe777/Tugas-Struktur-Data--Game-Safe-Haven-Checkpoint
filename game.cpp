#include "game.h"

/* ================== PRIMITIF GRAPH ================== */
void createGraph(Graph &G) {
    G.first = nullptr;
}

adrArea createArea(int id, string nama, bool safeHaven, int bahaya) {
    adrArea A = new elmArea;
    A->info.id        = id;
    A->info.nama      = nama;
    A->info.safeHaven = safeHaven;
    A->info.bahaya    = safeHaven ? 0 : bahaya;
    A->firstJalur     = nullptr;
    A->next           = nullptr;
    return A;
}

void insertArea(Graph &G, adrArea A) {
    // insert last
    if (G.first == nullptr) {
        G.first = A;
    } else {
        adrArea p = G.first;
        while (p->next != nullptr) p = p->next;
        p->next = A;
    }
}

adrArea findArea(Graph G, int id) {
    adrArea p = G.first;
    while (p != nullptr) {
        if (p->info.id == id) return p;
        p = p->next;
    }
    return nullptr;
}

static void tambahJalurSatuArah(adrArea dari, adrArea ke) {
    adrJalur J = new elmJalur;
    J->tujuan = ke;
    J->next   = dari->firstJalur;   // insert first
    dari->firstJalur = J;
}

void addJalur(Graph &G, int id1, int id2) {
    adrArea A = findArea(G, id1);
    adrArea B = findArea(G, id2);
    if (A == nullptr || B == nullptr) {
        cout << "Area tidak ditemukan.\n";
    } else if (A == B) {
        cout << "Tidak bisa menghubungkan area ke dirinya sendiri.\n";
    } else if (isTerhubung(A, B)) {
        cout << "Jalur sudah ada.\n";
    } else {
        // graph tidak berarah: jalur dua arah
        tambahJalurSatuArah(A, B);
        tambahJalurSatuArah(B, A);
    }
}

bool isTerhubung(adrArea A, adrArea B) {
    adrJalur J = A->firstJalur;
    while (J != nullptr) {
        if (J->tujuan == B) return true;
        J = J->next;
    }
    return false;
}

void showPeta(Graph G) {
    cout << "\n=== Peta Area ===\n";
    adrArea p = G.first;
    while (p != nullptr) {
        cout << "[" << p->info.id << "] " << p->info.nama;
        if (p->info.safeHaven) cout << " (SAFE HAVEN - terang)";
        else                   cout << " (gelap, bahaya " << p->info.bahaya << ")";
        cout << "\n    terhubung ke: ";
        adrJalur J = p->firstJalur;
        if (J == nullptr) cout << "-";
        while (J != nullptr) {
            cout << J->tujuan->info.nama << "(" << J->tujuan->info.id << ")";
            if (J->next != nullptr) cout << ", ";
            J = J->next;
        }
        cout << "\n";
        p = p->next;
    }
}

/* ================== PRIMITIF STACK ================== */
void createStack(Stack &S) {
    S.top = nullptr;
}

bool isEmpty(Stack S) {
    return S.top == nullptr;
}

void push(Stack &S, adrArea A) {
    adrCP C = new elmCP;
    C->area = A;
    C->next = S.top;
    S.top   = C;
}

adrArea pop(Stack &S) {
    if (isEmpty(S)) return nullptr;
    adrCP C = S.top;
    adrArea A = C->area;
    S.top = C->next;
    delete C;
    return A;
}

adrArea peek(Stack S) {
    if (isEmpty(S)) return nullptr;
    return S.top->area;
}

void showCheckpoint(Stack S) {
    cout << "\n=== Riwayat Checkpoint (terbaru di atas) ===\n";
    if (isEmpty(S)) {
        cout << "(kosong)\n";
        return;
    }
    adrCP C = S.top;
    int i = 1;
    while (C != nullptr) {
        cout << i << ". " << C->area->info.nama;
        if (i == 1) cout << "  <- titik respawn";
        cout << "\n";
        C = C->next;
        i++;
    }
}

/* ================ SUBPROGRAM MEKANIK ================ */
void initPlayer(Player &P, Stack &S, adrArea start) {
    P.posisi = start;
    P.hp = MAX_HP;
    P.jumlahGameOver = 0;
    push(S, start);   // area awal = checkpoint pertama
}

void showStatus(Player P, Stack S) {
    cout << "\n=== Status ===\n";
    cout << "Posisi     : " << P.posisi->info.nama
         << (P.posisi->info.safeHaven ? " (aman)" : " (gelap)") << "\n";
    cout << "HP         : " << P.hp << "/" << MAX_HP << "\n";
    cout << "Checkpoint : " << peek(S)->info.nama << "\n";
    cout << "Game Over  : " << P.jumlahGameOver << " kali\n";
}

// Game over -> kembali ke checkpoint terakhir (top stack)
void respawn(Stack S, Player &P) {
    P.jumlahGameOver++;
    P.posisi = peek(S);
    P.hp = MAX_HP;
    cout << ">> GAME OVER! Kegelapan menelanmu...\n";
    cout << ">> Respawn di checkpoint terakhir: " << P.posisi->info.nama << "\n";
}

// Pindah ke area tetangga; safe haven = checkpoint, area gelap = kena damage
void pindahArea(Graph G, Stack &S, Player &P, int idTujuan) {
    adrArea tujuan = findArea(G, idTujuan);
    if (tujuan == nullptr) {
        cout << "Area dengan ID " << idTujuan << " tidak ada.\n";
        return;
    }
    if (!isTerhubung(P.posisi, tujuan)) {
        cout << "Tidak ada jalur dari " << P.posisi->info.nama
             << " ke " << tujuan->info.nama << ".\n";
        return;
    }

    P.posisi = tujuan;
    cout << "Kamu berjalan ke " << tujuan->info.nama << ".\n";

    if (tujuan->info.safeHaven) {
        P.hp = MAX_HP;
        cout << "Area ini terang. HP pulih penuh.\n";
        if (peek(S) != tujuan) {
            push(S, tujuan);
            cout << "Checkpoint tersimpan: " << tujuan->info.nama << "\n";
        }
    } else {
        P.hp -= tujuan->info.bahaya;
        cout << "Area gelap! Diserang Taken, HP -" << tujuan->info.bahaya
             << " (sisa " << (P.hp < 0 ? 0 : P.hp) << ")\n";
        if (P.hp <= 0) respawn(S, P);
    }
}

// Menyalakan lampu di area gelap -> area berubah jadi safe haven + checkpoint
void nyalakanLampu(Stack &S, Player &P) {
    adrArea A = P.posisi;
    if (A->info.safeHaven) {
        cout << "Area ini sudah terang.\n";
        return;
    }
    A->info.safeHaven = true;
    A->info.bahaya = 0;
    P.hp = MAX_HP;
    push(S, A);
    cout << "Lampu menyala! " << A->info.nama
         << " sekarang menjadi safe haven dan checkpoint.\n";
}
