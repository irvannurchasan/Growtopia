#ifndef SPLICING_MLL_H
#define SPLICING_MLL_H

#include <iostream>
#include <string>
#include "backpack.h"
using namespace std;

struct NodeIngredient {
    int idSeedBahan;
    string namaSeedBahan;
    NodeIngredient* next;
};

struct NodeRecipe {
    int idRecipe;
    int idHasilSeed;
    int idHasilBlock;
    string namaHasilSeed;
    string namaHasilBlock;
    int rarityHasil;
    NodeIngredient* firstIngredient;
    NodeRecipe* next;
};

struct ListRecipe {
    NodeRecipe* first;
    NodeRecipe* last;
};

// Operasi Primitif Multi-Linked List
void createListRecipe(ListRecipe &LR);
NodeRecipe* allocateRecipe(int idRecipe, int idHasilSeed, int idHasilBlock, string namaHasilSeed, string namaHasilBlock, int rarityHasil);
NodeIngredient* allocateIngredient(int idSeed, string namaSeed);
void insertIngredientToRecipe(NodeRecipe* R, NodeIngredient* I);
void insertLastRecipe(ListRecipe &LR, NodeRecipe* R);
NodeRecipe* findRecipeByTwoSeeds(ListRecipe LR, int id1, int id2);
void deleteRecipeById(ListRecipe &LR, int idRecipe);
void printAllRecipes(ListRecipe LR);

// Operasi Fitur Splicing Guide
void searchRecipesBySeed(ListRecipe LR, int idSeed);
void recommendAvailableSplices(ListBackpack BP, ListRecipe LR);
void addCustomRecipeMechanic(int &nextRecipeId, ListRecipe &LR);

#endif
