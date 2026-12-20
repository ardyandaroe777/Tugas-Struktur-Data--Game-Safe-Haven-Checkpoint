# Alan Wake – Safe Haven & Checkpoint

Tugas Besar Struktur Data – Telkom University, Semester Ganjil 2026/2027

Program console C++ yang mereplikasi mekanik **Safe Haven & Checkpoint** dari game *Alan Wake* (Remedy Entertainment, 2010).

## Identitas
| | |
|---|---|
| Nama | [Nama] |
| NIM | [NIM] |
| Kelas | [Kelas] |
| Pengerjaan | Mandiri |

## Deskripsi
Di Alan Wake, area yang bercahaya menjadi tempat aman sekaligus checkpoint. Jika pemain mati, ia muncul kembali di checkpoint terakhir.

Aturan di program ini:
- Peta terdiri dari beberapa area yang saling terhubung. Ada area **terang (safe haven)** dan area **gelap**.
- Masuk area gelap → diserang Taken, HP berkurang sesuai tingkat bahaya area.
- Masuk safe haven → HP pulih penuh dan area disimpan sebagai checkpoint.
- HP habis → **game over**, lalu pemain respawn di checkpoint terakhir.
- Pemain bisa **menyalakan lampu** di area gelap supaya area itu menjadi safe haven baru.

## Struktur Data
| Struktur Data | Jenis | Dipakai untuk | Alasan |
|---|---|---|---|
| Graph tidak berarah (adjacency list) | Nonlinier | Peta area dan jalur | Satu area bisa terhubung ke banyak area dan jalurnya bisa dilalui bolak-balik |
| Stack (single linked list) | Linier | Riwayat checkpoint | Checkpoint **terakhir** dipakai **pertama** untuk respawn (LIFO) |

Semua struktur data ditulis sendiri dengan pointer, tanpa container STL.

## Fitur
1. Lihat peta (traversal graph)
2. Lihat status pemain
3. Pindah area (hanya ke area yang terhubung)
4. Nyalakan lampu di area saat ini
5. Lihat riwayat checkpoint (traversal stack)
6. Tambah area baru (insert vertex)
7. Tambah jalur antar area (insert edge)

## Struktur File
| File | Isi |
|---|---|
| `game.h` | Tipe data bentukan dan deklarasi subprogram |
| `game.cpp` | Implementasi primitif Graph, primitif Stack, dan subprogram mekanik |
| `main.cpp` | Data awal peta dan menu console |

## Cara Menjalankan
**Dengan g++ (Windows MinGW / Linux / macOS):**
```
g++ -o game main.cpp game.cpp
./game        # Linux/macOS
game.exe      # Windows
```

**Dengan Code::Blocks / Dev-C++:** buat project console C++ baru, tambahkan ketiga file, lalu Build & Run.

## Contoh Penggunaan
```
Pilihan: 3
ID area tujuan: 2
Kamu berjalan ke Hutan Gelap.
Area gelap! Diserang Taken, HP -1 (sisa 2)

Pilihan: 3
ID area tujuan: 4
Kamu berjalan ke Pondok Ranger.
Area ini terang. HP pulih penuh.
Checkpoint tersimpan: Pondok Ranger

Pilihan: 3
ID area tujuan: 5
Kamu berjalan ke Tepi Danau.
Area gelap! Diserang Taken, HP -3 (sisa 0)
>> GAME OVER! Kegelapan menelanmu...
>> Respawn di checkpoint terakhir: Pondok Ranger
```

## Referensi
- Alan Wake Wiki – Safe Haven: https://alanwake.fandom.com/wiki/Safe_Haven
- Wikipedia – Alan Wake: https://en.wikipedia.org/wiki/Alan_Wake
