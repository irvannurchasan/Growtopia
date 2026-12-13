#include <limits>
#include "splicing_mll.h"

void createListRecipe(ListRecipe &LR) {
    LR.first = nullptr;
    LR.last = nullptr;
}

NodeRecipe* allocateRecipe(int idRecipe, int idHasilSeed, int idHasilBlock, string namaHasilSeed, string namaHasilBlock, int rarityHasil) {
    NodeRecipe* R = new NodeRecipe;
    R->idRecipe = idRecipe;
    R->idHasilSeed = idHasilSeed;
    R->idHasilBlock = idHasilBlock;
    R->namaHasilSeed = namaHasilSeed;
    R->namaHasilBlock = namaHasilBlock;
    R->rarityHasil = rarityHasil;
    R->firstIngredient = nullptr;
    R->next = nullptr;
    return R;
}

NodeIngredient* allocateIngredient(int idSeed, string namaSeed) {
    NodeIngredient* I = new NodeIngredient;
    I->idSeedBahan = idSeed;
    I->namaSeedBahan = namaSeed;
    I->next = nullptr;
    return I;
}

void insertIngredientToRecipe(NodeRecipe* R, NodeIngredient* I) {
    if (R == nullptr || I == nullptr) return;

    if (R->firstIngredient == nullptr) {
        R->firstIngredient = I;
    } else {
        NodeIngredient* curr = R->firstIngredient;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = I;
    }
}

void insertLastRecipe(ListRecipe &LR, NodeRecipe* R) {
    if (R == nullptr) return;

    if (LR.first == nullptr) {
        LR.first = R;
        LR.last = R;
    } else {
        LR.last->next = R;
        LR.last = R;
    }
}

NodeRecipe* findRecipeByTwoSeeds(ListRecipe LR, int id1, int id2) {
    NodeRecipe* P = LR.first;
    while (P != nullptr) {
        NodeIngredient* c1 = P->firstIngredient;
        if (c1 != nullptr && c1->next != nullptr) {
            int bahanA = c1->idSeedBahan;
            int bahanB = c1->next->idSeedBahan;
            if ((bahanA == id1 && bahanB == id2) || (bahanA == id2 && bahanB == id1)) {
                return P;
            }
        }
        P = P->next;
    }
    return nullptr;
}

void deleteRecipeById(ListRecipe &LR, int idRecipe) {
    NodeRecipe* P = LR.first;
    NodeRecipe* prev = nullptr;

    while (P != nullptr && P->idRecipe != idRecipe) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) return;

    NodeIngredient* C = P->firstIngredient;
    while (C != nullptr) {
        NodeIngredient* tempC = C;
        C = C->next;
        delete tempC;
    }

    if (P == LR.first && P == LR.last) {
        LR.first = nullptr;
        LR.last = nullptr;
    } else if (P == LR.first) {
        LR.first = P->next;
    } else if (P == LR.last) {
        LR.last = prev;
        LR.last->next = nullptr;
    } else {
        prev->next = P->next;
    }

    delete P;
}

void printAllRecipes(ListRecipe LR) {
    cout << "\n==================== GROWTOPIA SPLICING RECIPE BOOK ====================\n";
    if (LR.first == nullptr) {
        cout << "[Belum ada resep splicing yang terdaftar]\n";
        return;
    }

    NodeRecipe* P = LR.first;
    while (P != nullptr) {
        cout << "[Resep #" << P->idRecipe << "] " << P->namaHasilSeed
             << " (Menghasilkan: " << P->namaHasilBlock << ") | Rarity: " << P->rarityHasil << "\n";
        cout << "  Kombinasi Bahan: ";
        NodeIngredient* C = P->firstIngredient;
        while (C != nullptr) {
            cout << C->namaSeedBahan << " [ID:" << C->idSeedBahan << "]";
            if (C->next != nullptr) cout << "  +  ";
            C = C->next;
        }
        cout << "\n------------------------------------------------------------------------\n";
        P = P->next;
    }
}

void searchRecipesBySeed(ListRecipe LR, int idSeed) {
    cout << "\n==================== HASIL PENCARIAN SPLICING (ID SEED: " << idSeed << ") ====================\n";
    NodeRecipe* P = LR.first;
    int ditemukan = 0;

    while (P != nullptr) {
        bool terlibat = false;
        NodeIngredient* C = P->firstIngredient;
        while (C != nullptr) {
            if (C->idSeedBahan == idSeed) {
                terlibat = true;
                break;
            }
            C = C->next;
        }

        if (terlibat) {
            ditemukan++;
            cout << ditemukan << ". Resep #" << P->idRecipe << " -> Menghasilkan: "
                 << P->namaHasilSeed << " (" << P->namaHasilBlock << ") | Bahan: ";
            NodeIngredient* C2 = P->firstIngredient;
            while (C2 != nullptr) {
                cout << C2->namaSeedBahan << " [ID:" << C2->idSeedBahan << "]";
                if (C2->next != nullptr) cout << " + ";
                C2 = C2->next;
            }
            cout << "\n";
        }
        P = P->next;
    }

    if (ditemukan == 0) {
        cout << "[Seed dengan ID " << idSeed << " belum terdaftar pada resep splicing mana pun]\n";
    }
    cout << "===================================================================================\n";
}

void recommendAvailableSplices(ListBackpack BP, ListRecipe LR) {
    cout << "\n==================== REKOMENDASI SPLICING SAAT INI ====================\n";
    NodeRecipe* P = LR.first;
    int ditemukan = 0;

    while (P != nullptr) {
        bool semuaAda = true;
        NodeIngredient* C = P->firstIngredient;
        while (C != nullptr) {
            NodeBackpack* cek = findItemById(BP, C->idSeedBahan);
            if (cek == nullptr || cek->info.jumlah < 1) {
                semuaAda = false;
                break;
            }
            C = C->next;
        }

        if (semuaAda) {
            ditemukan++;
            cout << ditemukan << ". [SIAP SPLICE] " << P->namaHasilSeed
                 << " (Rarity " << P->rarityHasil << ") -> Gunakan: ";
            NodeIngredient* C2 = P->firstIngredient;
            while (C2 != nullptr) {
                cout << C2->namaSeedBahan << " [ID:" << C2->idSeedBahan << "]";
                if (C2->next != nullptr) cout << " + ";
                C2 = C2->next;
            }
            cout << "\n";
        }
        P = P->next;
    }

    if (ditemukan == 0) {
        cout << "[Tidak ada kombinasi seed yang mencukupi di Backpack saat ini]\n";
    }
    cout << "=======================================================================\n";
}

void addCustomRecipeMechanic(int &nextRecipeId, ListRecipe &LR) {
    int idSeed1, idSeed2, idHasilSeed, idHasilBlock, rarity;
    string namaSeed1, namaSeed2, namaHasilSeed, namaHasilBlock;

    cout << "\n--- Tambah Resep Splicing Growtopia Baru ---\n";
    cout << "ID Seed Bahan 1   : ";
    if (!(cin >> idSeed1)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] ID Seed harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nama Seed Bahan 1 : "; getline(cin, namaSeed1);

    cout << "ID Seed Bahan 2   : ";
    if (!(cin >> idSeed2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] ID Seed harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nama Seed Bahan 2 : "; getline(cin, namaSeed2);

    if (idSeed1 == idSeed2) {
        cout << "[GAGAL] Kedua ID Seed bahan harus berbeda!\n";
        return;
    }

    if (findRecipeByTwoSeeds(LR, idSeed1, idSeed2) != nullptr) {
        cout << "[GAGAL] Kombinasi kedua seed tersebut sudah memiliki resep!\n";
        return;
    }

    cout << "ID Seed Hasil     : ";
    if (!(cin >> idHasilSeed)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] ID Seed harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nama Seed Hasil   : "; getline(cin, namaHasilSeed);

    cout << "ID Block Hasil    : ";
    if (!(cin >> idHasilBlock)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] ID Block harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nama Block Hasil  : "; getline(cin, namaHasilBlock);

    cout << "Rarity Item       : ";
    if (!(cin >> rarity)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Rarity harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    NodeRecipe* rBaru = allocateRecipe(nextRecipeId++, idHasilSeed, idHasilBlock, namaHasilSeed, namaHasilBlock, rarity);
    insertIngredientToRecipe(rBaru, allocateIngredient(idSeed1, namaSeed1));
    insertIngredientToRecipe(rBaru, allocateIngredient(idSeed2, namaSeed2));
    insertLastRecipe(LR, rBaru);

    cout << "[BERHASIL] Resep splicing untuk " << namaHasilSeed << " berhasil ditambahkan!\n";
}
