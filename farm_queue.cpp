#include "farm_queue.h"

void createFarmQueue(FarmQueue &Q, int maxPlot) {
    Q.head = nullptr;
    Q.tail = nullptr;
    Q.count = 0;
    Q.maxPlot = maxPlot;
}

bool isEmptyFarm(FarmQueue Q) {
    return (Q.head == nullptr && Q.tail == nullptr);
}

bool isFullFarm(FarmQueue Q) {
    return (Q.count >= Q.maxPlot);
}

NodeTree* allocateTree(PlantedTree data) {
    NodeTree* P = new NodeTree;
    P->info = data;
    P->next = nullptr;
    return P;
}

void enqueueTree(FarmQueue &Q, NodeTree* P) {
    if (isFullFarm(Q)) return;

    if (isEmptyFarm(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
    Q.count++;
}

void dequeueTree(FarmQueue &Q, NodeTree* &P) {
    if (isEmptyFarm(Q)) {
        P = nullptr;
        return;
    }

    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = nullptr;
        Q.tail = nullptr;
    } else {
        Q.head = Q.head->next;
    }
    P->next = nullptr;
    Q.count--;
}

void printFarmQueue(FarmQueue Q) {
    cout << "\n==================== FARM PLOT QUEUE ("
         << Q.count << "/" << Q.maxPlot << " Plot) ====================\n";
    if (isEmptyFarm(Q)) {
        cout << "[Belum ada pohon yang ditanam di World ini]\n";
        cout << "=====================================================================\n";
        return;
    }

    NodeTree* P = Q.head;
    int urutan = 1;
    while (P != nullptr) {
        string status = (urutan == 1)
                        ? "SIAP PANEN (Antrean Terdepan / Head)"
                        : "SIAP PANEN (Menunggu Giliran)";
        cout << "Plot #" << urutan << " [ID Tanam: " << P->info.idTanam << "] "
             << P->info.namaPohon
             << " | Rarity: " << P->info.rarity
             << " | Status: " << status << "\n";
        P = P->next;
        urutan++;
    }
    cout << "=====================================================================\n";
}

void spliceAndPlantMechanic(PlayerState &player, ListBackpack &BP, FarmQueue &FQ, ListRecipe LR, int idSeed1, int idSeed2) {
    if (idSeed1 == idSeed2) {
        cout << "[GAGAL] Splicing membutuhkan dua jenis Seed yang BERBEDA!\n";
        return;
    }

    if (isFullFarm(FQ)) {
        cout << "[GAGAL] Lahan Farm Plot penuh (" << FQ.count << "/" << FQ.maxPlot << ")! Panen pohon terlebih dahulu.\n";
        return;
    }

    NodeBackpack* slot1 = findItemById(BP, idSeed1);
    NodeBackpack* slot2 = findItemById(BP, idSeed2);

    if (slot1 == nullptr || slot2 == nullptr) {
        cout << "[GAGAL] Salah satu atau kedua ID Seed tidak ditemukan di Backpack!\n";
        return;
    }

    if (slot1->info.kategori != "Seed" || slot2->info.kategori != "Seed") {
        cout << "[GAGAL] Hanya item bertipe 'Seed' yang dapat di-splice!\n";
        return;
    }

    NodeRecipe* resep = findRecipeByTwoSeeds(LR, idSeed1, idSeed2);
    if (resep == nullptr) {
        cout << "[GAGAL] Tidak ada kombinasi Splicing antara "
             << slot1->info.namaItem << " + " << slot2->info.namaItem << "!\n";
        return;
    }

    string nama1 = slot1->info.namaItem;
    string nama2 = slot2->info.namaItem;
    consumeItemFromBackpack(BP, idSeed1, 1);
    consumeItemFromBackpack(BP, idSeed2, 1);

    PlantedTree pohonBaru;
    pohonBaru.idTanam = player.nextTanamId++;
    pohonBaru.idHasilSeed = resep->idHasilSeed;
    pohonBaru.idHasilBlock = resep->idHasilBlock;
    pohonBaru.namaPohon = resep->namaHasilSeed + " Tree";
    pohonBaru.namaHasilSeed = resep->namaHasilSeed;
    pohonBaru.namaHasilBlock = resep->namaHasilBlock;
    pohonBaru.rarity = resep->rarityHasil;

    NodeTree* nodePohon = allocateTree(pohonBaru);
    enqueueTree(FQ, nodePohon);

    cout << "\n[SPLICING BERHASIL (ENQUEUE)!] " << nama1 << " + " << nama2
         << " -> " << pohonBaru.namaPohon << " ditanam di Plot #" << FQ.count
         << " (Masuk antrean panen).\n";
}

void harvestTreeMechanic(ListBackpack &BP, FarmQueue &FQ) {
    if (isEmptyFarm(FQ)) {
        cout << "[INFO] Tidak ada pohon di Farm Plot untuk dipanen.\n";
        return;
    }

    NodeTree* siapPanen = nullptr;
    dequeueTree(FQ, siapPanen);

    if (siapPanen != nullptr) {
        int jumlahBlock = 3 + (siapPanen->info.rarity % 3);
        int jumlahSeed = 2;

        addOrStackItemToBackpack(BP, siapPanen->info.idHasilBlock, siapPanen->info.namaHasilBlock, "Block", siapPanen->info.rarity, jumlahBlock);
        addOrStackItemToBackpack(BP, siapPanen->info.idHasilSeed, siapPanen->info.namaHasilSeed, "Seed", siapPanen->info.rarity, jumlahSeed);

        cout << "\n[HARVEST BERHASIL (DEQUEUE)!] " << siapPanen->info.namaPohon
             << " [ID Tanam: " << siapPanen->info.idTanam << "] dipanen dari antrean terdepan!\n"
             << " -> Hasil Panen: " << jumlahBlock << "x " << siapPanen->info.namaHasilBlock
             << ", " << jumlahSeed << "x " << siapPanen->info.namaHasilSeed << "!\n";

        delete siapPanen;
    }
}
