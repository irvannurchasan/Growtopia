#include <limits>
#include "backpack.h"

void createListBackpack(ListBackpack &BP, int maxSlot) {
    BP.first = nullptr;
    BP.last = nullptr;
    BP.cursor = nullptr;
    BP.currentSlot = 0;
    BP.maxSlot = maxSlot;
}

bool isEmptyBackpack(ListBackpack BP) {
    return (BP.first == nullptr);
}

bool isFullBackpack(ListBackpack BP) {
    return (BP.currentSlot >= BP.maxSlot);
}

NodeBackpack* allocateBackpack(ItemBackpack data) {
    NodeBackpack* P = new NodeBackpack;
    P->info = data;
    P->prev = nullptr;
    P->next = nullptr;
    return P;
}

void insertLastBackpack(ListBackpack &BP, NodeBackpack* P) {
    if (isFullBackpack(BP)) return;

    if (isEmptyBackpack(BP)) {
        BP.first = P;
        BP.last = P;
        BP.cursor = P;
    } else {
        BP.last->next = P;
        P->prev = BP.last;
        BP.last = P;
    }
    BP.currentSlot++;
}

void deleteNodeBackpack(ListBackpack &BP, NodeBackpack* P) {
    if (isEmptyBackpack(BP) || P == nullptr) return;

    if (BP.cursor == P) {
        if (P->next != nullptr) {
            BP.cursor = P->next;
        } else if (P->prev != nullptr) {
            BP.cursor = P->prev;
        } else {
            BP.cursor = nullptr;
        }
    }

    if (P == BP.first && P == BP.last) {
        BP.first = nullptr;
        BP.last = nullptr;
    } else if (P == BP.first) {
        BP.first = P->next;
        BP.first->prev = nullptr;
    } else if (P == BP.last) {
        BP.last = P->prev;
        BP.last->next = nullptr;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
    BP.currentSlot--;
}

NodeBackpack* findItemById(ListBackpack BP, int idItem) {
    NodeBackpack* P = BP.first;
    while (P != nullptr) {
        if (P->info.idItem == idItem) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void printBackpack(ListBackpack BP) {
    cout << "\n==================== GROWTOPIA BACKPACK ("
         << BP.currentSlot << "/" << BP.maxSlot << " Slot) ====================\n";
    if (isEmptyBackpack(BP)) {
        cout << "[Backpack kosong]\n";
        cout << "=======================================================================\n";
        return;
    }

    NodeBackpack* P = BP.first;
    int nomor = 1;
    while (P != nullptr) {
        cout << nomor << ". [ID: " << P->info.idItem << "] "
             << P->info.namaItem << " (" << P->info.kategori << ")"
             << " | Rarity: " << P->info.rarity
             << " | Qty: " << P->info.jumlah << "/200";
        if (P == BP.cursor) {
            cout << " <-- [ACTIVE SLOT]";
        }
        cout << "\n";
        P = P->next;
        nomor++;
    }
    cout << "=======================================================================\n";
}

bool addOrStackItemToBackpack(ListBackpack &BP, int idItem, string namaItem, string kategori, int rarity, int qty) {
    NodeBackpack* existing = findItemById(BP, idItem);
    if (existing != nullptr) {
        if (existing->info.jumlah + qty > 200) {
            existing->info.jumlah = 200;
            cout << "[INFO] " << namaItem << " mencapai batas maksimum stack (200/200)!\n";
        } else {
            existing->info.jumlah += qty;
        }
        return true;
    }

    if (isFullBackpack(BP)) {
        cout << "[GAGAL] Slot Backpack penuh! Tidak dapat menambah " << namaItem << ".\n";
        return false;
    }

    ItemBackpack baru = {idItem, namaItem, kategori, rarity, qty};
    NodeBackpack* P = allocateBackpack(baru);
    insertLastBackpack(BP, P);
    return true;
}

bool consumeItemFromBackpack(ListBackpack &BP, int idItem, int qty) {
    NodeBackpack* P = findItemById(BP, idItem);
    if (P == nullptr || P->info.jumlah < qty) {
        return false;
    }

    P->info.jumlah -= qty;
    if (P->info.jumlah == 0) {
        deleteNodeBackpack(BP, P);
    }
    return true;
}

void moveBackpackCursor(ListBackpack &BP, int arah) {
    if (isEmptyBackpack(BP) || BP.cursor == nullptr) {
        cout << "[INFO] Backpack kosong, tidak ada slot yang dapat dipilih.\n";
        return;
    }

    if (arah < 0) {
        if (BP.cursor->prev != nullptr) {
            BP.cursor = BP.cursor->prev;
            cout << "[CURSOR PREV] Slot aktif berpindah ke: " << BP.cursor->info.namaItem
                 << " (Qty: " << BP.cursor->info.jumlah << ")\n";
        } else {
            cout << "[INFO] Cursor sudah berada di slot paling awal (kiri).\n";
        }
    } else {
        if (BP.cursor->next != nullptr) {
            BP.cursor = BP.cursor->next;
            cout << "[CURSOR NEXT] Slot aktif berpindah ke: " << BP.cursor->info.namaItem
                 << " (Qty: " << BP.cursor->info.jumlah << ")\n";
        } else {
            cout << "[INFO] Cursor sudah berada di slot paling akhir (kanan).\n";
        }
    }
}

void trashCurrentCursorItem(ListBackpack &BP) {
    if (isEmptyBackpack(BP) || BP.cursor == nullptr) {
        cout << "[INFO] Tidak ada item di slot aktif untuk dibuang.\n";
        return;
    }

    string namaDihapus = BP.cursor->info.namaItem;
    deleteNodeBackpack(BP, BP.cursor);
    cout << "[TRASH] Seluruh stack '" << namaDihapus << "' berhasil dibuang dari Backpack.\n";
}

void addCustomItemToBackpackMechanic(ListBackpack &BP) {
    int idItem, pilihanKategori, rarity, qty;
    string namaItem, kategori;

    cout << "\n--- Tambah Item / Seed ke Backpack (DLL) ---\n";
    cout << "Masukkan ID Item   : ";
    if (!(cin >> idItem) || idItem <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] ID Item harus berupa angka positif!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Jika ID sudah ada di Backpack, langsung lakukan stacking jumlah item
    NodeBackpack* existing = findItemById(BP, idItem);
    if (existing != nullptr) {
        cout << "[INFO] Item '" << existing->info.namaItem << "' sudah ada di Backpack (Qty saat ini: "
             << existing->info.jumlah << "/200).\n";
        cout << "Masukkan jumlah yang ingin ditambahkan (Stacking): ";
        if (!(cin >> qty) || qty <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Jumlah harus berupa angka positif!\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        addOrStackItemToBackpack(BP, existing->info.idItem, existing->info.namaItem, existing->info.kategori, existing->info.rarity, qty);
        cout << "[BERHASIL (STACKING)] Jumlah '" << existing->info.namaItem << "' diperbarui menjadi "
             << existing->info.jumlah << "/200!\n";
        return;
    }

    // Jika ID belum ada, cek apakah slot DLL sudah penuh sebelum input detail item baru
    if (isFullBackpack(BP)) {
        cout << "[GAGAL] Slot Backpack penuh (" << BP.currentSlot << "/" << BP.maxSlot << ")! Buang item terlebih dahulu.\n";
        return;
    }

    cout << "Nama Item          : ";
    getline(cin, namaItem);
    if (namaItem.empty()) {
        cout << "[ERROR] Nama Item tidak boleh kosong!\n";
        return;
    }

    cout << "Kategori (1 = Seed, 2 = Block): ";
    if (!(cin >> pilihanKategori) || (pilihanKategori != 1 && pilihanKategori != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Pilihan kategori tidak valid! Pilih 1 untuk Seed atau 2 untuk Block.\n";
        return;
    }
    kategori = (pilihanKategori == 1) ? "Seed" : "Block";

    cout << "Rarity Item (1-10) : ";
    if (!(cin >> rarity) || rarity <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Rarity harus berupa angka positif!\n";
        return;
    }

    cout << "Jumlah / Qty       : ";
    if (!(cin >> qty) || qty <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Jumlah harus berupa angka positif!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (addOrStackItemToBackpack(BP, idItem, namaItem, kategori, rarity, qty)) {
        cout << "[BERHASIL (INSERT LAST DLL)] " << qty << "x " << namaItem
             << " (" << kategori << ") berhasil dimasukkan ke slot baru Backpack!\n";
    }
}
