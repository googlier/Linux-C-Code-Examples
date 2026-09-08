#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_ITEMS 10

typedef struct {
    int items[MAX_ITEMS];
    int count;
} Inventory;

Inventory* getInventory() {
    static Inventory inventory;
    static int initialized = 0;

    if (!initialized) {
        inventory.count = 0;
        for (int i = 0; i < MAX_ITEMS; i++) {
            inventory.items[i] = 0;
        }
        initialized = 1;
    }

    return &inventory;
}

void addItem(int item) {
    Inventory* inventory = getInventory();
    if (inventory->count < MAX_ITEMS) {
        inventory->items[inventory->count++] = item;
        printf("Item %d added\n", item);
    } else {
        printf("Inventory is full\n");
    }
}

void removeItem(int item) {
    Inventory* inventory = getInventory();
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->items[i] == item) {
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->count--;
            printf("Item %d removed\n", item);
            return;
        }
    }
    printf("Item %d not found\n", item);
}

int main() {
    srand(time(0));

    int items[] = {1, 2, 3, 4, 5};
    int n = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < n; i++) {
        addItem(items[i]);
    }

    for (int i = 0; i < n; i++) {
        removeItem(items[i]);
    }

    return 0;
}