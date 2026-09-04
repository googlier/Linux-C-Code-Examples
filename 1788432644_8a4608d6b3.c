#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
} Inventory;

Inventory* inventoryInstance = NULL;

Inventory* getInventoryInstance() {
    if (inventoryInstance == NULL) {
        inventoryInstance = (Inventory*)malloc(sizeof(Inventory));
        inventoryInstance->count = 0;
    }
    return inventoryInstance;
}

void addItem(int item) {
    Inventory* inventory = getInventoryInstance();
    if (inventory->count < MAX_ITEMS) {
        inventory->items[inventory->count++] = item;
    } else {
        printf("Inventory is full\n");
    }
}

int removeItem() {
    Inventory* inventory = getInventoryInstance();
    if (inventory->count > 0) {
        return inventory->items[--inventory->count];
    } else {
        printf("Inventory is empty\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addItem(rand() % 100);
    }
    printf("Removed item: %d\n", removeItem());
    return 0;
}