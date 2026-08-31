```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[20];
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} ItemManager;

ItemManager* itemManager = NULL;

ItemManager* getItemManager() {
    if (itemManager == NULL) {
        itemManager = (ItemManager*)malloc(sizeof(ItemManager));
        itemManager->count = 0;
    }
    return itemManager;
}

void addItem(int id, char* name) {
    ItemManager* manager = getItemManager();
    if (manager->count < MAX_ITEMS) {
        manager->items[manager->count].id = id;
        strcpy(manager->items[manager->count].name, name);
        manager->count++;
    }
}

void printItems() {
    ItemManager* manager = getItemManager();
    for (int i = 0; i < manager->count; i++) {
        printf("ID: %d, Name: %s\n", manager->items[i].id, manager->items[i].name);
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        addItem(rand() % 100, "Item");
    }
    printItems();
    return 0;
}
```