#ifndef BACKPACK_H
#define BACKPACK_H

#include <iostream>
#include <string>
using namespace std;

struct ItemBackpack {
    int idItem;
    string namaItem;
    string kategori;
    int rarity;
    int jumlah;
};

struct NodeBackpack {
    ItemBackpack info;
    NodeBackpack* prev;
    NodeBackpack* next;
};

struct ListBackpack {
    NodeBackpack* first;
    NodeBackpack* last;
    NodeBackpack* cursor;
    int currentSlot;
    int maxSlot;
};

// Operasi Primitif Doubly Linked List
void createListBackpack(ListBackpack &BP, int maxSlot);
bool isEmptyBackpack(ListBackpack BP);
bool isFullBackpack(ListBackpack BP);
NodeBackpack* allocateBackpack(ItemBackpack data);
void insertLastBackpack(ListBackpack &BP, NodeBackpack* P);
void deleteNodeBackpack(ListBackpack &BP, NodeBackpack* P);
NodeBackpack* findItemById(ListBackpack BP, int idItem);
void printBackpack(ListBackpack BP);

// Operasi Fitur Backpack
bool addOrStackItemToBackpack(ListBackpack &BP, int idItem, string namaItem, string kategori, int rarity, int qty);
bool consumeItemFromBackpack(ListBackpack &BP, int idItem, int qty);
void moveBackpackCursor(ListBackpack &BP, int arah);
void trashCurrentCursorItem(ListBackpack &BP);
void addCustomItemToBackpackMechanic(ListBackpack &BP);

#endif
