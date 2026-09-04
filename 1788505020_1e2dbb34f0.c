#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
} ItemManager;

ItemManager* instance = NULL;

ItemManager* getInstance() {
    if (instance == NULL) {
        instance = (ItemManager*)malloc(sizeof(ItemManager));
        instance->count = 0;
    }
    return instance;
}

void addItem(int item) {
    ItemManager* manager = getInstance();
    if (manager->count < MAX_ITEMS) {
        manager->items[manager->count++] = item;
    }
}

int getItem(int index) {
    ItemManager* manager = getInstance();
    if (index >= 0 && index < manager->count) {
        return manager->items[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));

    addItem(42);
    addItem(17);

    printf("Item at index 0: %d\n", getItem(0));
    printf("Item at index 1: %d\n", getItem(1));
    printf("Item at index 2: %d\n", getItem(2));

    return 0;
}