#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a singleton pattern to ensure only one instance of a class is created.

#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
} Inventory;

typedef struct {
    Inventory *instance;
} InventoryManager;

Inventory* Inventory_Create() {
    Inventory *inventory = (Inventory *)malloc(sizeof(Inventory));
    inventory->count = 0;
    return inventory;
}

Inventory* InventoryManager_GetInstance() {
    static InventoryManager manager;
    if (manager.instance == NULL) {
        manager.instance = Inventory_Create();
    }
    return manager.instance;
}

void Inventory_AddItem(Inventory *inventory, int item) {
    if (inventory->count < MAX_ITEMS) {
        inventory->items[inventory->count++] = item;
    }
}

int Inventory_GetItemCount(Inventory *inventory) {
    return inventory->count;
}

int main() {
    srand(time(NULL));
    Inventory *inventory = InventoryManager_GetInstance();
    for (int i = 0; i < 15; i++) {
        Inventory_AddItem(inventory, rand() % 100);
    }
    printf("Item Count: %d\n", Inventory_GetItemCount(inventory));
    return 0;
}