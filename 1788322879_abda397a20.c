#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
} Inventory;

Inventory* getInventory() {
    static Inventory* instance = NULL;
    if (instance == NULL) {
        instance = (Inventory*)malloc(sizeof(Inventory));
        instance->count = 0;
    }
    return instance;
}

void addItem(int item) {
    Inventory* inv = getInventory();
    if (inv->count < MAX_ITEMS) {
        inv->items[inv->count++] = item;
    } else {
        printf("Inventory is full!\n");
    }
}

void listItems() {
    Inventory* inv = getInventory();
    printf("Inventory:\n");
    for (int i = 0; i < inv->count; i++) {
        printf("%d ", inv->items[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 150; i++) {
        addItem(rand() % 1000);
    }
    listItems();
    return 0;
}