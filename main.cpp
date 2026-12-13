#include <iostream>
#include <cstdlib>
#include <limits>
#include "backpack.h"
#include "splicing_mll.h"
#include "farm_queue.h"

using namespace std;

void tampilkanHeaderStatus(PlayerState player, ListBackpack BP, FarmQueue FQ) {
    cout << "\n=======================================================================\n";
    cout << "  GROWTOPIA SIMULATOR | GrowID: " << player.growID
         << " | Slot: " << BP.currentSlot << "/" << BP.maxSlot
         << " | Farm Plot: " << FQ.count << "/" << FQ.maxPlot << "\n";
    cout << "=======================================================================\n";
}

void initGrowtopiaData(PlayerState &player, ListBackpack &BP, FarmQueue &FQ, ListRecipe &LR) {
    player.growID = "Farmer";
    player.nextTanamId = 1;
    player.nextRecipeId = 1;

    createListBackpack(BP, 16);
    createFarmQueue(FQ, 6);
    createListRecipe(LR);

    // Pre-populate Seed Dasar ke Backpack (Doubly Linked List)
    addOrStackItemToBackpack(BP, 101, "Dirt Seed", "Seed", 1, 10);
    addOrStackItemToBackpack(BP, 102, "Rock Seed", "Seed", 2, 8);
    addOrStackItemToBackpack(BP, 103, "Lava Seed", "Seed", 3, 6);
    addOrStackItemToBackpack(BP, 104, "Cave Background Seed", "Seed", 2, 5);

    // Pre-populate Resep Splicing ke Multi-Linked List
    NodeRecipe* r1 = allocateRecipe(player.nextRecipeId++, 105, 205, "Grass Seed", "Grass Block", 3);
    insertIngredientToRecipe(r1, allocateIngredient(101, "Dirt Seed"));
    insertIngredientToRecipe(r1, allocateIngredient(102, "Rock Seed"));
    insertLastRecipe(LR, r1);

    NodeRecipe* r2 = allocateRecipe(player.nextRecipeId++, 106, 206, "Obsidian Seed", "Obsidian Block", 5);
    insertIngredientToRecipe(r2, allocateIngredient(102, "Rock Seed"));
    insertIngredientToRecipe(r2, allocateIngredient(103, "Lava Seed"));
    insertLastRecipe(LR, r2);

    NodeRecipe* r3 = allocateRecipe(player.nextRecipeId++, 107, 207, "Wood Block Seed", "Wood Block", 4);
    insertIngredientToRecipe(r3, allocateIngredient(101, "Dirt Seed"));
    insertIngredientToRecipe(r3, allocateIngredient(103, "Lava Seed"));
    insertLastRecipe(LR, r3);

    NodeRecipe* r4 = allocateRecipe(player.nextRecipeId++, 108, 208, "Brick Seed", "Brick Block", 5);
    insertIngredientToRecipe(r4, allocateIngredient(105, "Grass Seed"));
    insertIngredientToRecipe(r4, allocateIngredient(102, "Rock Seed"));
    insertLastRecipe(LR, r4);

    NodeRecipe* r5 = allocateRecipe(player.nextRecipeId++, 109, 209, "Door Seed", "Main Door", 3);
    insertIngredientToRecipe(r5, allocateIngredient(101, "Dirt Seed"));
    insertIngredientToRecipe(r5, allocateIngredient(104, "Cave Background Seed"));
    insertLastRecipe(LR, r5);

    NodeRecipe* r6 = allocateRecipe(player.nextRecipeId++, 110, 210, "Sign Seed", "Wooden Sign", 6);
    insertIngredientToRecipe(r6, allocateIngredient(107, "Wood Block Seed"));
    insertIngredientToRecipe(r6, allocateIngredient(104, "Cave Background Seed"));
    insertLastRecipe(LR, r6);
}

void freeAllMemory(ListBackpack &BP, FarmQueue &FQ, ListRecipe &LR) {
    while (!isEmptyBackpack(BP)) {
        deleteNodeBackpack(BP, BP.first);
    }

    while (!isEmptyFarm(FQ)) {
        NodeTree* temp = nullptr;
        dequeueTree(FQ, temp);
        delete temp;
    }

    while (LR.first != nullptr) {
        deleteRecipeById(LR, LR.first->idRecipe);
    }
}

int main() {
    PlayerState player;
    ListBackpack backpack;
    FarmQueue farmPlot;
    ListRecipe recipeBook;

    initGrowtopiaData(player, backpack, farmPlot, recipeBook);

    int pilihan = -1;
    while (pilihan != 0) {
        system("cls");
        tampilkanHeaderStatus(player, backpack, farmPlot);
        cout << "MENU UTAMA MEKANIK GROWTOPIA:\n";
        cout << "1. Lihat Isi Backpack (Doubly Linked List)\n";
        cout << "2. Geser Active Slot Backpack ke Kiri (Prev Cursor)\n";
        cout << "3. Geser Active Slot Backpack ke Kanan (Next Cursor)\n";
        cout << "4. Tambah Item / Seed ke Backpack (Insert / Stack DLL)\n";
        cout << "5. Buang / Trash Item pada Active Slot Backpack\n";
        cout << "6. Lihat Semua Resep Splicing (Multi-Linked List)\n";
        cout << "7. Cari Resep Berdasarkan ID Seed (Splicing Guide)\n";
        cout << "8. Cek Rekomendasi Seed yang Siap Di-Splice dari Backpack\n";
        cout << "9. Splice & Tanam 2 Seed ke Farm Plot (MLL + DLL -> Queue)\n";
        cout << "10. Lihat Status Lahan Tanam / Farm Plot (Queue)\n";
        cout << "11. Panen Pohon Terdepan / Harvest (Dequeue Farm Plot)\n";
        cout << "12. Tambah Resep Splicing Custom ke Recipe Book (MLL)\n";
        cout << "0. Keluar Program\n";
        cout << "Pilihan Anda: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilihan = -1;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (pilihan != 0) {
            system("cls");
        }

        if (pilihan == 1) {
            printBackpack(backpack);
        } else if (pilihan == 2) {
            moveBackpackCursor(backpack, -1);
            printBackpack(backpack);
        } else if (pilihan == 3) {
            moveBackpackCursor(backpack, 1);
            printBackpack(backpack);
        } else if (pilihan == 4) {
            printBackpack(backpack);
            addCustomItemToBackpackMechanic(backpack);
            printBackpack(backpack);
        } else if (pilihan == 5) {
            trashCurrentCursorItem(backpack);
            printBackpack(backpack);
        } else if (pilihan == 6) {
            printAllRecipes(recipeBook);
        } else if (pilihan == 7) {
            printBackpack(backpack);
            int idSeed;
            cout << "Masukkan ID Seed yang ingin dicari resepnya: ";
            if (cin >> idSeed) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                searchRecipesBySeed(recipeBook, idSeed);
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "[ERROR] ID Seed harus berupa angka!\n";
            }
        } else if (pilihan == 8) {
            recommendAvailableSplices(backpack, recipeBook);
        } else if (pilihan == 9) {
            printBackpack(backpack);
            int id1, id2;
            cout << "Masukkan ID Seed Pertama : ";
            if (!(cin >> id1)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "[ERROR] ID Seed harus berupa angka!\n";
            } else {
                cout << "Masukkan ID Seed Kedua   : ";
                if (!(cin >> id2)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[ERROR] ID Seed harus berupa angka!\n";
                } else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    spliceAndPlantMechanic(player, backpack, farmPlot, recipeBook, id1, id2);
                }
            }
        } else if (pilihan == 10) {
            printFarmQueue(farmPlot);
        } else if (pilihan == 11) {
            harvestTreeMechanic(backpack, farmPlot);
        } else if (pilihan == 12) {
            printBackpack(backpack);
            addCustomRecipeMechanic(player.nextRecipeId, recipeBook);
        } else if (pilihan == 0) {
            cout << "Menyimpan state terakhir dan keluar dari Growtopia Simulator...\n";
        } else {
            cout << "[ERROR] Pilihan menu tidak valid!\n";
        }

        if (pilihan != 0) {
            cout << "\n";
            system("pause");
        }
    }

    freeAllMemory(backpack, farmPlot, recipeBook);
    return 0;
}
