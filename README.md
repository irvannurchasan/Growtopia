# 🌱 Growtopia Simulator: Seed Splicing & Farming Cycle

Aplikasi simulasi berbasis console (*Command-Line Interface*) dalam bahasa **C++** yang mereplikasi mekanik inti dari permainan **Growtopia**, meliputi pengelolaan inventaris kantong (*Backpack*) dengan navigasi kursor dua arah, kombinasi bibit (*Seed Splicing*), serta siklus penanaman dan pemanenan pohon (*Farming & Harvesting Cycle*).

Seluruh struktur data linier dan nonlinier pada proyek ini diimplementasikan secara mandiri (*from scratch*) menggunakan alokasi memori dinamis (`new` dan `delete`) serta manipulasi pointer tanpa pustaka container siap pakai (`std::list`, `std::queue`, maupun `std::vector`).

---

## 👥 Daftar Anggota Kelompok

| No | Nama Lengkap | NIM | Kelas | Peran / Tanggung Jawab |
| :---: | :--- | :---: | :---: | :--- |
| 1 | Fathiya Alya Ruasnadita | 103052500023 | `DS-49-01` | Perancangan ADT Doubly Linked List (`backpack`) & Manajemen Item |
| 2 | Naufal Fathin Prabowo | 103052500021 | `DS-49-01` | Perancangan ADT Multi-Linked List (`splicing_mll`), Sistem Resep Splicing, ADT Queue (`farm_queue`) & Integrasi Menu (`main.cpp`) |
| 3 | Muhammad Irvan Nurchasan | 103052500003 | `DS-49-01` | Perancangan ADT Queue (`farm_queue`), Integrasi Menu (`main.cpp`), ADT Multi-Linked List (`splicing_mll`) & Sistem Resep Splicing |

---

## 🧱 Arsitektur Struktur Data & Pemetaan File

Program memadukan **dua struktur data linier** dan **satu struktur data nonlinier** yang diorganisasikan secara modular ke dalam 7 file sumber dan header:

| Struktur Data | Kategori | File Header & Implementasi | Definisi `struct` Utama | Peran dalam Simulasi Growtopia |
| :--- | :---: | :--- | :--- | :--- |
| **Doubly Linked List** (`ListBackpack`) | Linier | `backpack.h`<br>`backpack.cpp` | `ItemBackpack`<br>`NodeBackpack`<br>`ListBackpack` | Menyimpan slot item (*Seed* & *Block*) secara dinamis (maks. 200 unit/slot) dengan pointer `cursor` dua arah (`prev` & `next`). |
| **Queue** (`FarmQueue`) | Linier | `farm_queue.h`<br>`farm_queue.cpp` | `PlayerState`<br>`PlantedTree`<br>`NodeTree`<br>`FarmQueue` | Mengantrekan pohon hasil *splicing* berdasarkan prinsip **FIFO** (*First-In, First-Out*) melalui pointer `head` dan `tail`. |
| **Multi-Linked List** (`ListRecipe`) | Nonlinier | `splicing_mll.h`<br>`splicing_mll.cpp` | `NodeIngredient`<br>`NodeRecipe`<br>`ListRecipe` | Memodelkan relasi komposisi **Parent–Child** antara hasil *splicing* (`NodeRecipe`) dengan komponen *Seed* penyusunnya (`NodeIngredient`). |
| **Program Utama** | Main Entry | `main.cpp` | — | Menjalankan inisialisasi data awal, menampilkan header status, mengelola 12 menu interaktif, dan membersihkan memori akhir. |

---

## 🗺️ Pemetaan Fitur Menu & Fungsi Program

Aplikasi menyediakan **12 menu interaktif** yang terhubung langsung ke fungsi pada masing-masing modul ADT:

| Menu | Nama Fitur Console | Modul / File | Fungsi yang Dipanggil | Deskripsi Cara Kerja |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **Lihat Isi Backpack** | `backpack.cpp` | `printBackpack(backpack)` | Menelusuri node dari `first` ke `last` dan menandai posisi `cursor` dengan label `<-- [ACTIVE SLOT]`. |
| **2** | **Geser Active Slot ke Kiri** | `backpack.cpp` | `moveBackpackCursor(backpack, -1)` | Memindahkan pointer `cursor` ke node sebelumnya (`cursor->prev`) jika belum di ujung awal. |
| **3** | **Geser Active Slot ke Kanan** | `backpack.cpp` | `moveBackpackCursor(backpack, 1)` | Memindahkan pointer `cursor` ke node berikutnya (`cursor->next`) jika belum di ujung akhir. |
| **4** | **Tambah Item / Seed ke Backpack** | `backpack.cpp` | `addCustomItemToBackpackMechanic(backpack)` | Menambahkan item baru di akhir list (`insertLastBackpack`) atau menumpuk jumlah (*stacking* hingga 200) jika ID item sudah ada. |
| **5** | **Buang / Trash Item Active Slot** | `backpack.cpp` | `trashCurrentCursorItem(backpack)` | Menghapus node yang sedang ditunjuk `cursor` melalui `deleteNodeBackpack` dan menggeser `cursor` secara aman. |
| **6** | **Lihat Semua Resep Splicing** | `splicing_mll.cpp` | `printAllRecipes(recipeBook)` | Melakukan *nested traversal* pada *Parent* (`NodeRecipe`) dan *Child* (`NodeIngredient`) untuk menampilkan seluruh buku resep. |
| **7** | **Cari Resep Berdasarkan ID Seed** | `splicing_mll.cpp` | `searchRecipesBySeed(recipeBook, idSeed)` | Melakukan pencarian balik (*reverse lookup*) untuk menampilkan semua resep yang menggunakan ID *Seed* tertentu. |
| **8** | **Cek Rekomendasi Seed Siap Splice** | `splicing_mll.cpp` | `recommendAvailableSplices(backpack, recipeBook)` | Mencocokkan stok *Seed* di *Backpack* (`findItemById`) dengan syarat bahan pada MLL untuk menampilkan resep yang siap dibuat. |
| **9** | **Splice & Tanam 2 Seed ke Farm Plot** | `farm_queue.cpp` | `spliceAndPlantMechanic(...)` | Memvalidasi resep 2 *Seed* berbeda pada MLL, mengurangi stok pada DLL (`consumeItemFromBackpack`), lalu menanam pohon ke belakang antrean (`enqueueTree`). |
| **10** | **Lihat Status Lahan Tanam** | `farm_queue.cpp` | `printFarmQueue(farmPlot)` | Menampilkan antrean pohon yang tertanam di lahan dari `head` hingga `tail`. |
| **11** | **Panen Pohon Terdepan (Harvest)** | `farm_queue.cpp` | `harvestTreeMechanic(backpack, farmPlot)` | Mengeluarkan pohon terdepan dari antrean (`dequeueTree`) dan menambahkan hasil panen berupa *Block* serta *Seed* baru ke *Backpack*. |
| **12** | **Tambah Resep Splicing Custom** | `splicing_mll.cpp` | `addCustomRecipeMechanic(...)` | Membuat node *Parent* (`NodeRecipe`) beserta dua node *Child* (`NodeIngredient`) baru dan menyisipkannya ke MLL. |
| **0** | **Keluar Program** | `main.cpp` | `freeAllMemory(...)` | Melakukan dealokasi seluruh node yang tersisa pada DLL, Queue, dan MLL sebelum aplikasi ditutup. |

---

## 📂 Struktur Direktori Proyek

```text
Growtopia/
├── main.cpp              # Program utama, inisialisasi data awal, menu interaktif & dealokasi memori
├── backpack.h            # Deklarasi ADT Doubly Linked List & fitur manajemen Backpack
├── backpack.cpp          # Implementasi Doubly Linked List (cursor, stacking 200, trash, insert)
├── farm_queue.h          # Deklarasi ADT Queue, PlayerState, serta fungsi tanam & panen
├── farm_queue.cpp        # Implementasi Queue FIFO (enqueueTree, dequeueTree, harvest)
├── splicing_mll.h        # Deklarasi ADT Multi-Linked List Parent-Child
├── splicing_mll.cpp      # Implementasi Multi-Linked List (splicing guide, search, rekomendasi)
├── growtopia.cbp         # File proyek IDE Code::Blocks
└── README.md             # Dokumentasi teknis proyek
```

---

## 🛠️ Kendala dan Evaluasi Implementasi

### Kendala yang Ditangani dalam Kode

* **Manajemen Kursor Backpack (`deleteNodeBackpack`)**
  Penghapusan slot aktif berisiko meninggalkan *dangling pointer*. Kursor otomatis dipindahkan ke simpul berikutnya (`next`), lalu ke simpul sebelumnya (`prev`) jika tidak tersedia, atau diatur menjadi `nullptr` saat *Backpack* kosong.
* **Validasi Resep Komutatif (`findRecipeByTwoSeeds`)**
  Dua urutan bahan yang dibalik tetap merujuk pada resep yang sama. Fungsi ini mencocokkan pasangan ID *seed* secara langsung maupun terbalik, serta dipanggil dalam `addCustomRecipeMechanic` untuk menolak resep ganda sebelum alokasi memori dilakukan.
* **Validasi & Konsumsi Stok Splicing (`spliceAndPlantMechanic`)**
  Memeriksa perbedaan ID *seed*, ketersediaan ruang lahan, keberadaan item, kategori `Seed`, dan kecocokan resep sebelum mengurangi stok. Nama kedua bahan disalin ke variabel lokal terlebih dahulu agar pesan keberhasilan tetap dapat dicetak ketika slot terakhir terhapus.
* **Pencegahan Duplikasi Slot & Kebocoran Memori**
  Fungsi `addOrStackItemToBackpack` menumpuk item ber-ID sama hingga maksimal `200` per slot dan menolak simpul baru saat tas penuh, sementara `harvestTreeMechanic` (yang difokuskan pada hasil *Block* dan *Seed* tanpa fitur *Gems*) serta `freeAllMemory` memastikan seluruh simpul dinamis didealokasi dengan aman.

### Evaluasi Implementasi

Pemisahan modul dan penyederhanaan mekanik membuat simulasi terfokus pada operasi inti **Doubly Linked List**, **Multi-Linked List**, dan **Queue** tanpa kebocoran memori. Beberapa keterbatasan yang dapat dikembangkan lebih lanjut:

* **Penyimpanan Sementara (*In-Memory*):** Seluruh data hanya tersimpan di RAM dan kembali ke kondisi awal saat program ditutup.
* **Batas Dua Bahan:** Pencocokan dan penambahan resep saat ini masih dibatasi pada kombinasi dua jenis *seed*.
* **Ketergantungan Sistem Operasi:** Penggunaan `system("cls")` dan `system("pause")` membuat antarmuka konsol spesifik untuk lingkungan Windows.

---

## 🚀 Cara Kompilasi & Menjalankan Program

### 1. Menggunakan Terminal (GCC / MinGW)

Pastikan compiler `g++` sudah terpasang, lalu jalankan perintah berikut di dalam direktori proyek:

```bash
g++ -std=c++17 main.cpp backpack.cpp farm_queue.cpp splicing_mll.cpp -o growtopia.exe
./growtopia.exe
```

### 2. Menggunakan IDE Code::Blocks

1. Buka file proyek **`growtopia.cbp`**.
2. Pastikan seluruh file `.cpp` (`main.cpp`, `backpack.cpp`, `farm_queue.cpp`, `splicing_mll.cpp`) tercentang pada target build.
3. Tekan **F9** (*Build and Run*) untuk menjalankan simulasi.
