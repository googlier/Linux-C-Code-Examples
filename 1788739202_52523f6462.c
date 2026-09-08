#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 100

typedef struct {
    int items[MAX_ITEMS];
    int count;
} ItemManager;

ItemManager *itemManagerInstance = NULL;

ItemManager* getItemManager() {
    if (itemManagerInstance == NULL) {
        itemManagerInstance = (ItemManager*)malloc(sizeof(ItemManager));
        itemManagerInstance->count = 0;
    }
    return itemManagerInstance;
}

void addItem(int item) {
    if (getItemManager()->count < MAX_ITEMS) {
        getItemManager()->items[getItemManager()->count] = item;
        getItemManager()->count++;
    }
}

int getItem(int index) {
    if (index >= 0 && index < getItemManager()->count) {
        return getItemManager()->items[index];
    }
    return -1;
}

void freeItemManager() {
    if (itemManagerInstance != NULL) {
        free(itemManagerInstance);
        itemManagerInstance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and add it to a singleton item manager. Retrieve and print the added item.

int main() {
    srand(time(NULL));
    int randomItem = rand() % 100 + 1;
    addItem(randomItem);
    printf("Added item: %d\n", getItem(0));
    freeItemManager();
    return 0;
}