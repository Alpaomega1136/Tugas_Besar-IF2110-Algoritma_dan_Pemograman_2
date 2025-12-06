# GRODDIT – Tugas Besar IF2110 Algoritma dan Pemrograman II 2025/2026

Groddit adalah aplikasi forum berbasis teks yang meniru mekanisme dasar Reddit:
pengguna bisa membuat akun, membuat komunitas (*Subgroddit*), membuat post,
berkomentar, memberi upvote/downvote, melihat feed, sampai analisis kata
yang sedang tren.

Seluruh program ditulis dalam bahasa C dengan memanfaatkan berbagai ADT
(list dinamis, graph, tree, heap, dll) sesuai spesifikasi Tugas Besar IF2110.

---

## Anggota Kelompok

- 13524057 - Benedict Darrel Setiawan
- 13524059 - Raymond Jonathan Dwi Putra Julianto
- 13524088 - Syaqina Octavia Rizha
- 13524091 - Vara Azzara Ramli Pulukadang
- 13524104 -  Valentino Daniel Kusumo


**Kode Kelompok:** K02-F-1

---

## Fitur Utama

### 1. Manajemen Pengguna

- `REGISTER;`  
  Membuat akun baru (username unik, password minimal 8 karakter).
- `LOGIN;` / `LOGOUT;`  
  Masuk dan keluar dari akun.
- `PROFILE <USERNAME>;`  
  Melihat profil pengguna (tanggal bergabung, statistik sederhana, dll).

### 2. Jejaring Sosial (Graph)

- `FOLLOW <USERNAME>;`  
  Mengikuti pengguna lain.
- `UNFOLLOW <USERNAME>;`  
  Berhenti mengikuti pengguna lain.
- `FOLLOWERS <USERNAME>;`  
  Menampilkan daftar pengikut.
- `FOLLOWING <USERNAME>;`  
  Menampilkan daftar pengguna yang diikuti.

Relasi follow disimpan dalam struktur `GraphSocial` berbasis adjacency matrix
dengan batas maksimum `MAX_USERS = 999`.

### 3. Subgroddit (Komunitas)

- `CREATE_SUBGRODDIT r/nama;`  
  Membuat komunitas baru. Nama harus diawali `r/` dan minimal `r/x`.
- `SHOW_SUBGRODDITS;`  
  Menampilkan semua subgroddit yang ada.
- `VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>;`  
  Melihat daftar post pada satu subgroddit, dengan:
  - `MODE`: `HOT` atau `NEW`
  - `ORDER`: `INCR` atau `DECR`

### 4. Post dan Komentar

**Post:**

- `POST;`  
  Membuat post baru (dipandu interaktif: pilih subgroddit, judul, konten).
- `VIEW_POST <POST_ID>;`  
  Menampilkan detail satu post beserta pohon komentar.
- `DELETE_POST <POST_ID>;`  
  Menghapus post milik sendiri (dengan konfirmasi).

**Komentar:**

- `COMMENT <POST_ID> <PARENT_ID>;`  
  Menambah komentar pada post atau reply ke komentar lain.
- `DELETE_COMMENT <POST_ID> <COMMENT_ID>;`  
  Menghapus komentar milik sendiri.

Struktur komentar disimpan sebagai tree (`CommentTree`) sehingga reply dapat
bertingkat (nested).

### 5. Voting System

**Untuk post:**

- `UPVOTE_POST <POST_ID>;`
- `DOWNVOTE_POST <POST_ID>;`
- `UNDO_VOTE_POST <POST_ID>;`

**Untuk komentar:**

- `UPVOTE_COMMENT <POST_ID> <COMMENT_ID>;`
- `DOWNVOTE_COMMENT <POST_ID> <COMMENT_ID>;`
- `UNDO_VOTE_COMMENT <POST_ID> <COMMENT_ID>;`

Voting disimpan dalam ADT `ListVote`. Setiap kombinasi `(user, target)` unik:
vote baru akan mengganti vote lama, dan dapat di-`UNDO`.

### 6. Feed & Trending

- `SHOW_FEED <LATEST/NEWEST> <LIMIT>;`  
  Menampilkan feed berisi post dari pengguna yang di-follow, disusun dengan
  struktur heap:
  - `LATEST`  → berdasarkan waktu terkini (paling baru di atas)
  - `NEWEST`  → berdasarkan urutan pembuatan

- `TRENDING <SUBGRODDIT> <JUMLAH_WAKTU> <HOUR/MINUTE/SECOND>;`  
  Melakukan analisis kata yang paling sering muncul dalam konten post
  di subgroddit tertentu dalam rentang waktu terakhir. Contoh:

  - `TRENDING r/tech 1 HOUR;`
  - `TRENDING r/tech 5 MINUTE;`
  - `TRENDING r/tech 30 SECOND;`

Program akan menampilkan maksimal 5 kata dengan jumlah kemunculan terbanyak
beserta jumlah *mentions*-nya.

---

### 7. Keamanan (Security)

Perintah:

- `SECURITY HASH ON;`  
  Mengaktifkan hashing untuk password yang tersimpan (satu arah, tidak dapat
  dimatikan lagi setelah ON).
- `SECURITY FILE ON;` / `SECURITY FILE OFF;`  
  Mengaktifkan / mematikan enkripsi file konfigurasi (`*.csv`) dengan skema
  XOR sederhana.

Status keamanan ikut disimpan saat `SAVE;` dan dibaca kembali saat `LOAD;`.

---

### 8. Penyimpanan & Pemulihan (SAVE / LOAD)

- `SAVE;`  
  Menyimpan seluruh state aplikasi ke sebuah folder di bawah direktori `Data/`
  dalam bentuk beberapa file CSV:
  - `user.csv`
  - `social.csv`
  - `subgroddit.csv`
  - `post.csv`
  - `comment.csv`
  - `voting.csv`
  - `blacklist.csv`
  - dan file pendukung lain sesuai spesifikasi.

- `LOAD;`  
  Memuat kembali state dari folder yang dipilih di dalam direktori `Data/`.

Program akan meminta nama folder penyimpanan/pemuatan, misalnya:

- `Masukkan nama folder penyimpanan: FolderBaru;`
- `Masukkan nama folder yang hendak dimuat: DataUji;`

Nama yang dimasukkan akan dikombinasikan dengan base path `Data/`.

---

### 9. Moderasi Konten (Blacklist)

- Kata-kata terlarang disimpan pada `blacklist.csv` di masing-masing folder
  konfigurasi.
- Saat pengguna membuat post / komentar, teks akan dicek terhadap blacklist
  dan dimoderasi (misalnya diganti tanda `*` atau diblokir).

File blacklist bisa diubah secara manual untuk menambah atau mengurangi kata.

---

### 10. Bantuan & Keluar

- `HELP;`  
  Menampilkan menu bantuan berwarna (kategori perintah, contoh format).
- `QUIT;`  
  Keluar dari program.

Terdapat juga *easter egg* bonus yang dapat dijalankan dengan perintah khusus
(lihat kode terkait Bad Apple di folder `src/`).

---

## Struktur Direktori Proyek

Secara garis besar struktur proyek:

if2110-tubes-2025-k02-f-1/  
├── Makefile  
├── README.md              ← (file ini)  
├── Data/  
│   ├── DataUji/           ← contoh dataset konfigurasi  
│   ├── YAMETE/            ← dataset lain  
│   ├── badapple_frames/   ← frame ASCII untuk bonus Bad Apple  
│   └── ascii-art.txt      ← ASCII art untuk tampilan awal  
├── src/  
│   ├── main.c, main.h            ← entry point program  
│   ├── adt/  
│   │   ├── boolean.h  
│   │   ├── mesin/                ← mesin karakter & kata, mesin file  
│   │   └── data/  
│   │       ├── user/             ← user, list user  
│   │       ├── graph.*           ← graf sosial (follow)  
│   │       ├── post.*            ← ADT post  
│   │       ├── commenting.*      ← ADT tree komentar  
│   │       ├── subgroddit.*      ← list komunitas  
│   │       └── voting.*          ← suara upvote/downvote  
│   ├── core/  
│   │   ├── commandhandler.*      ← dispatcher utama perintah  
│   │   ├── database.*            ← SAVE/LOAD semua konfigurasi  
│   │   ├── pengguna/             ← register, login, logout, quit  
│   │   ├── profil/               ← tampilan profil  
│   │   ├── social/               ← follow/unfollow, followers/following  
│   │   ├── post/                 ← POST, VIEW_POST, DELETE_POST  
│   │   ├── comment/              ← COMMENT, DELETE_COMMENT  
│   │   └── vote/                 ← operasi voting tingkat tinggi  
│   ├── utils/  
│   │   ├── TextUserInterface.*   ← warna, slowPrint, ASCII art  
│   │   ├── string.*              ← fungsi utilitas string  
│   │   ├── security.*            ← hashing, enkripsi file  
│   │   ├── content-mod.*         ← moderasi konten (blacklist)  
│   │   └── trending-analysis.*   ← analisis kata trending  
│   ├── badapple.*                ← bonus video ASCII "Bad Apple"  
│   └── core/commandhandler.*     ← pemrosesan perintah tingkat tinggi  
├── bin/                          ← executable hasil kompilasi (main)  
└── build/                        ← file .o hasil kompilasi  

---

## Cara Kompilasi

### Prasyarat

- Compiler C (disarankan `gcc`)
- `make`
- Sistem operasi:
  - Linux / macOS, atau
  - Windows dengan WSL / environment yang mendukung `make` dan `gcc`.

### Langkah Kompilasi

Di root folder proyek (`if2110-tubes-2025-k02-f-1/`):

- `make`  
  Mengompilasi semua sumber ke `bin/main`.

Jika ingin membersihkan:

- `make clean`  
  Menghapus file object & executable.
- `make clean-all`  
  Menghapus direktori `build/` dan `bin/`.

---

## Cara Menjalankan Program

Setelah kompilasi berhasil:

- Di Linux / macOS / WSL:  
  `./bin/main`

Saat pertama kali dijalankan, program akan meminta folder konfigurasi:

- `Masukkan folder konfigurasi untuk dimuat: DataUji;`

Nama yang dimasukkan adalah nama subfolder di dalam `Data/`.  
Contoh folder yang sudah tersedia:

- `DataUji`
- `YAMETE`
- (Anda dapat menambahkan folder lain sendiri)

Jika folder valid, program akan memuat semua file `.csv` yang dibutuhkan
dan masuk ke tampilan utama Groddit:

- `Selamat datang di Groddit!`  
- `>>`

---

## Format Input & Aturan Umum

1. **Setiap perintah utama harus diakhiri dengan `;`**

   Contoh:

   - `REGISTER;`
   - `LOGIN;`
   - `VIEW_POST P001;`
   - `FOLLOW kebinganteng;`
   - `SHOW_FEED LATEST 10;`
   - `TRENDING r/tech 1 HOUR;`
   - `SECURITY HASH ON;`

2. **Input interaktif dibaca sampai tanda `;`**

   Beberapa perintah akan menanyakan input tambahan, misalnya:

   - Setelah `REGISTER;` → program akan menanyakan:
     - `Masukkan username:`
     - `Masukkan password:`
   - Setelah `SAVE;` / `LOAD;` → program menanyakan:
     - `Masukkan nama folder penyimpanan:`
     - `Masukkan nama folder yang hendak dimuat:`
   - Setelah `POST;` → program menanyakan:
     - `Masukkan nama Subgroddit:`
     - `Masukkan judul post:`
     - `Masukkan konten post:`
   - Setelah `COMMENT <POST_ID> <PARENT_ID>;` → program menanyakan:
     - `Masukkan isi komentar:`

   Semua input tersebut dibaca dengan mesin kata hingga bertemu `;`, contoh:

   - `Masukkan nama folder penyimpanan: FolderBaru;`
   - `Masukkan username: kebinganteng;`
   - `Masukkan judul post: AI revolution in 2025;`
   - `Masukkan isi komentar: Wah, fitur Groddit-nya keren banget!;`

3. **Format umum beberapa perintah**

   - `PROFILE <USERNAME>;`
   - `FOLLOW <USERNAME>;`
   - `UNFOLLOW <USERNAME>;`
   - `VIEW_POST <POST_ID>;`
   - `COMMENT <POST_ID> <PARENT_ID>;`
   - `UPVOTE_COMMENT <POST_ID> <COMMENT_ID>;`
   - `SHOW_FEED <LATEST/NEWEST> <LIMIT>;`
   - `TRENDING <SUB> <WAKTU> <HOUR/MINUTE/SECOND>;`
   - `SECURITY HASH ON;`
   - `SECURITY FILE ON;`
   - `SECURITY FILE OFF;`

---

## Cara Menambah Folder Konfigurasi Baru

1. Buat folder baru di dalam `Data/`, misalnya:

   - `Data/DataRaymond/`

2. Siapkan file-file CSV minimal dengan header yang sama seperti contoh di `Data/DataUji/`:

   - `user.csv`
   - `social.csv`
   - `subgroddit.csv`
   - `post.csv`
   - `comment.csv`
   - `voting.csv`
   - `blacklist.csv`

3. Jalankan program dan, saat diminta folder konfigurasi, masukkan:

   - `DataRaymond;`

4. Gunakan perintah `SAVE;` sewaktu-waktu untuk memperbarui isi folder tersebut.

---

## Batasan & Catatan

- Maksimal jumlah user yang didukung:
  - `MAX_CAPACITY` list user = 1024
  - `MAX_USERS` graf sosial = 999
- Program berbasis terminal (TUI), belum ada antarmuka grafis (GUI).
- Waktu post disimpan dalam format string (`YYYY-MM-DD HH:MM:SS`) dan digunakan untuk:
  - Sorting berdasarkan waktu (misalnya di `SHOW_FEED`, `VIEW_SUBGRODDIT` mode `NEW`).
  - Filtering jangka waktu di perintah `TRENDING`.
- Untuk menjaga konsistensi data, disarankan:
  1. Selalu melakukan `SAVE;` sebelum keluar.
  2. Menggunakan satu folder konfigurasi yang sama selama satu sesi uji.

---

## Penutup

Groddit dirancang untuk mendemonstrasikan:

- Pemodelan data sosial sederhana dalam bentuk graf
- Penggunaan berbagai ADT (list, tree, graph, heap)
- Persistensi data berbasis file CSV
- Fitur tambahan seperti moderasi konten, keamanan password, dan analisis trending