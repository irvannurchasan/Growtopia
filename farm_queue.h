#ifndef FARM_QUEUE_H
#define FARM_QUEUE_H

#include <iostream>
#include <string>
#include "backpack.h"
#include "splicing_mll.h"
using namespace std;

struct PlayerState {
    string growID;
    int nextTanamId;
    int nextRecipeId;
};

struct PlantedTree {
    int idTanam;
    int idHasilSeed;
    int idHasilBlock;
    string namaPohon;
    string namaHasilSeed;
    string namaHasilBlock;
    int rarity;
};

struct NodeTree {
    PlantedTree info;
    NodeTree* next;
};

struct FarmQueue {
    NodeTree* head;
    NodeTree* tail;
    int count;
    int maxPlot;
};

// Operasi Primitif Queue
void createFarmQueue(FarmQueue &Q, int maxPlot);
bool isEmptyFarm(FarmQueue Q);
bool isFullFarm(FarmQueue Q);
NodeTree* allocateTree(PlantedTree data);
void enqueueTree(FarmQueue &Q, NodeTree* P);
void dequeueTree(FarmQueue &Q, NodeTree* &P);
void printFarmQueue(FarmQueue Q);

// Operasi Fitur Tanam (Enqueue) & Panen (Dequeue)
void spliceAndPlantMechanic(PlayerState &player, ListBackpack &BP, FarmQueue &FQ, ListRecipe LR, int idSeed1, int idSeed2);
void harvestTreeMechanic(ListBackpack &BP, FarmQueue &FQ);

#endif
