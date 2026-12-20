#include "game.h"

void isiDataAwal(Graph &G) {
    insertArea(G, createArea(1, "Diner",          true,  0));
    insertArea(G, createArea(2, "Hutan Gelap",    false, 1));
    insertArea(G, createArea(3, "Jembatan Tua",   false, 2));
    insertArea(G, createArea(4, "Pondok Ranger",  true,  0));
    insertArea(G, createArea(5, "Tepi Danau",     false, 3));
    insertArea(G, createArea(6, "Mercusuar",      false, 2));

    addJalur(G, 1, 2);
    addJalur(G, 2, 3);
    addJalur(G, 2, 4);
    addJalur(G, 3, 5);
    addJalur(G, 4, 5);
    addJalur(G, 5, 6);
}

int main() {
    Graph G;
    Stack S;
    Player P;

    createGraph(G);
    createStack(S);
    isiDataAwal(G);
    initPlayer(P, S, findArea(G, 1));

    int pilih;
    do {
        cout << "\n=== Alan Wake: Safe Haven & Checkpoint ===\n";
        cout << "Posisi: " << P.posisi->info.nama << " | HP: " << P.hp << "/" << MAX_HP << "\n";
        cout << "1. Lihat Peta\n";
        cout << "2. Lihat Status\n";
        cout << "3. Pindah Area\n";
        cout << "4. Nyalakan Lampu di Area Ini\n";
        cout << "5. Lihat Riwayat Checkpoint\n";
        cout << "6. Tambah Area Baru\n";
        cout << "7. Tambah Jalur Antar Area\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        if (!(cin >> pilih)) break;

        if (pilih == 1) {
            showPeta(G);
        } else if (pilih == 2) {
            showStatus(P, S);
        } else if (pilih == 3) {
            int id;
            cout << "ID area tujuan: ";
            cin >> id;
            pindahArea(G, S, P, id);
        } else if (pilih == 4) {
            nyalakanLampu(S, P);
        } else if (pilih == 5) {
            showCheckpoint(S);
        } else if (pilih == 6) {
            int id, bahaya;
            char aman;
            string nama;
            cout << "ID Area: ";          cin >> id;
            if (findArea(G, id) != nullptr) {
                cout << "ID sudah dipakai.\n";
                continue;
            }
            cin.ignore();
            cout << "Nama Area: ";        getline(cin, nama);
            cout << "Safe haven? (y/n): "; cin >> aman;
            bahaya = 0;
            if (aman != 'y' && aman != 'Y') {
                cout << "Tingkat bahaya: "; cin >> bahaya;
            }
            insertArea(G, createArea(id, nama, aman == 'y' || aman == 'Y', bahaya));
            cout << "Area berhasil ditambahkan.\n";
        } else if (pilih == 7) {
            int a, b;
            cout << "ID area 1: "; cin >> a;
            cout << "ID area 2: "; cin >> b;
            if (findArea(G, a) && findArea(G, b) && !isTerhubung(findArea(G, a), findArea(G, b)) && a != b) {
                addJalur(G, a, b);
                cout << "Jalur berhasil ditambahkan.\n";
            } else {
                addJalur(G, a, b);   // tampilkan pesan kesalahan
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    cout << "Sampai jumpa, Alan.\n";
    return 0;
}
